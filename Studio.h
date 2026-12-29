#pragma once
#include "StudioData.h"
#include <future>

// The immutable, decoded PCM is shared across instances in one host process.
// Each embedded record contains family, MIDI root, dynamic, padding, LE length
// and Ogg.
struct StudioLibrary {
  struct Clip {
    int root = 0, frames = 0;
    std::vector<std::array<int16_t, 2>> pcm;
    float sample(double p, int c) const {
      int i = int(p);
      float t = float(p - i);
      return (pcm[i][c] + (pcm[i + 1][c] - pcm[i][c]) * t) / 32768.f;
    }
  };
  std::vector<Clip> group[6][4];
  int count = 0;
  StudioLibrary() {
    // Each set owns distinct family/dynamic pairs. Finish decoding before
    // publishing the shared bank, including during offline export.
    auto worker = std::async(std::launch::async, [this] { decode(1); });
    auto second = std::async(std::launch::async, [this] { decode(2); });
    decode(0);
    worker.get();
    second.get();
    for (auto &family : group)
      for (auto &dynamic : family)
        count += int(dynamic.size());
  }
  void decode(int lane) {
    OggVorbisAudioFormat format;
    for (int f = lane; f < StudioData::namedResourceListSize; f += 3) {
      int bytes = 0;
      auto data =
          StudioData::getNamedResource(StudioData::namedResourceList[f], bytes);
      while (bytes >= 8) {
        int family = data[0], root = data[1], layer = data[2],
            len = int(ByteOrder::littleEndianInt(data + 4));
        if (len <= 0 || len > bytes - 8 || unsigned(family) > 5 ||
            unsigned(layer) > 3)
          break;
        std::unique_ptr<AudioFormatReader> reader(format.createReaderFor(
            new MemoryInputStream(data + 8, len, false), true));
        if (!reader || reader->sampleRate != 44100 ||
            reader->numChannels != 2 || reader->lengthInSamples < 88200)
          break;
        Clip clip;
        clip.root = root;
        clip.frames = int(reader->lengthInSamples);
        clip.pcm.resize(clip.frames);
        AudioBuffer<float> tmp(2, 8192);
        for (int start = 0; start < clip.frames; start += 8192) {
          int n = jmin(8192, clip.frames - start);
          if (!reader->read(&tmp, 0, n, start, true, true))
            return;
          for (int i = 0; i < n; i++)
            for (int c = 0; c < 2; c++)
              clip.pcm[start + i][c] =
                  int16_t(32767 * jlimit(-1.f, 1.f, tmp.getSample(c, i)));
        }
        group[family][layer].push_back(std::move(clip));

        data += 8 + len;
        bytes -= 8 + len;
      }
    }
  }
  const Clip *nearest(int family, int layer, int key) const {
    const Clip *best = nullptr;
    for (auto &c : group[family][layer])
      if (!best || std::abs(key - c.root) < std::abs(key - best->root))
        best = &c;
    return best;
  }
};

struct StudioEngine {
  SharedResourcePointer<StudioLibrary> library;
  struct Voice {
    bool active = false, down = false, tail = false;
    int key = 0, channel = 0, reg = 0;
    float gain = 0, attack = 0, decay = 0, sustain = 0, release = 0, env = 0,
          age = 0, perc = 1;
    double position = 0, step = 0;
    const StudioLibrary::Clip *clip = nullptr;
    bool loop = false;
    uint64_t serial = 0;
  };
  std::array<Voice, 128> voices{};
  std::array<float, 4096> sine{};
  std::vector<float> rotor;
  int cursor = 0;
  float rate = 48000, angle = 0, speed = .76f, bottom = 0;
  bool pedal = false;
  uint64_t serial = 0, clock = 0;
  StudioEngine() {
    for (int i = 0; i < 4096; i++)
      sine[i] = std::sin(i * MathConstants<float>::twoPi / 4096);
  }
  void clear() {
    for (auto &v : voices)
      v.active = false;
    std::fill(rotor.begin(), rotor.end(), 0.f);
    pedal = false;
    cursor = 0;
    angle = bottom = 0;
    speed = .76f;
    clock = 0;
  }
  void prepare(float sr) {
    rate = sr;
    rotor.resize(int(.02 * sr) + 8);
    clear();
  }
  static bool supported(int p) {
    return p == 0 || (p >= 16 && p <= 19) || p == 41 || p == 42 || p == 48 ||
           p == 49;
  }
  void sustain(bool on) {
    pedal = on;
    if (!on)
      for (auto &v : voices)
        if (v.active && !v.down)
          v.tail = true;
  }
  void off(int k) {
    for (auto &v : voices)
      if (v.active && v.key == k && v.down) {
        v.down = false;
        v.tail = !pedal;
      }
  }
  Voice &take() {
    auto *best = &voices.front();
    for (auto &v : voices) {
      if (!v.active)
        return v;
      if (v.tail != best->tail ? v.tail : v.serial < best->serial)
        best = &v;
    }
    return *best;
  }
  void start(int p, int key, int channel, float vel, float a, float d, float s,
             float r) {
    auto allocate = [&](float gain) -> Voice & {
      auto &v = take();
      v = Voice{};
      v.serial = ++serial;
      v.active = v.down = true;
      v.key = key;
      v.channel = channel;
      v.attack = a;
      v.decay = d;
      v.sustain = s;
      v.release = std::exp(-7.f / (r * rate));
      v.gain = gain;
      return v;
    };
    if (p >= 16 && p <= 18) {
      // A shared timebase keeps the wheels turning between key presses.
      auto &v = allocate(.035f * (.67f + .33f * vel));
      v.reg = p - 16;
      v.step = MidiMessage::getMidiNoteInHertz(key) * .5 / rate;
      v.position = std::fmod(clock * v.step, 1.);
      return;
    }
    auto section = [&](int family, float amount) {
      if (amount < .001f)
        return;
      float x = family == 0 ? jlimit(0.f, 3.f, (vel - .15f) * 3.75f)
                            : jlimit(0.f, 1.f, (vel - .28f) * 1.6f);
      for (int level = int(x); level <= int(x) + 1; level++) {
        float weight = 1.f - std::abs(x - level);
        if (weight < .001f)
          continue;
        auto *clip = library->nearest(family, level, key);
        if (!clip)
          continue;
        auto &v =
            allocate(std::sqrt(weight) * amount *
                     (family == 0 ? .97f * std::pow(vel, 1.35f) : .79f * vel));
        v.clip = clip;
        v.step = 44100. / rate * std::exp2((key - clip->root) / 12.);
        v.loop = family != 0;
        if (p == 49)
          v.attack += .27f;
      }
    };
    if (p == 0)
      section(0, 1);
    else if (p == 19) {
      section(4, .88f);
      section(5, .62f * jlimit(0.f, 1.f, (58 - key) / 10.f));
    } else if (p == 41)
      section(2, 1);
    else if (p == 42)
      section(3, 1);
    else {
      float high = jlimit(0.f, 1.f, (key - 54) / 12.f);
      float low = jlimit(0.f, 1.f, (54 - key) / 9.f);
      section(3, std::sqrt(low));
      section(2, std::sqrt(1 - low - high));
      section(1, std::sqrt(high));
    }
  }
  float osc(double x) const { return sine[int(x * 4096) & 4095]; }
  void mix(float *out, int n, float pitch, float vib, float wheel, float gainA,
           float gainB) {
    float organ[64]{};
    float ratio = std::exp2(pitch / 12.f);
    const float reg[3][9] = {{.86, .68, 1, .21, .08, .04, 0, 0, 0},
                             {.5, .23, 1, .77, .48, .21, .08, .08, .04},
                             {.88, .8, 1, .88, .57, .53, .42, .36, .25}};
    const int partial[9] = {1, 3, 2, 4, 6, 8, 10, 12, 16};
    for (auto &v : voices)
      if (v.active) {
        double step =
            v.step *
            (v.clip ? ratio : std::exp2((pitch - .42f * wheel * vib) / 12.f));
        float level = v.gain * (v.channel ? gainB : gainA);
        for (int i = 0; i < n; i++) {
          v.age += 1.f / rate;
          if (v.tail) {
            v.env *= v.release;
            if (v.env < .00005f) {
              v.active = false;
              break;
            }
          } else
            v.env = v.age < v.attack
                        ? v.age / v.attack
                        : 1 - (1 - v.sustain) *
                                  jmin(1.f, (v.age - v.attack) / v.decay);
          float amp = level * v.env;
          if (auto *clip = v.clip) {
            double end = clip->frames - 2;
            if (v.position >= end) {
              if (!v.loop) {
                v.active = false;
                break;
              }
              v.position -= end - 88200.;
            }
            // Equal-power crossfade into the body of the sustained bow.
            float blend =
                v.loop ? jmax(0.f, float(1 - (end - v.position) / 22050.)) : 0;
            for (int c = 0; c < 2; c++) {
              float x = clip->sample(v.position, c);
              if (blend > 0)
                x = x * std::sqrt(1 - blend) +
                    std::sqrt(blend) *
                        clip->sample(v.position - end + 88200., c);
              out[c * n + i] += amp * x;
            }
          } else {
            float tone = 0;
            for (int h = 0; h < 9; h++)
              if (step * partial[h] < .46)
                tone += reg[v.reg][h] * osc(v.position * partial[h] + .083 * h);
            if (step * 6 < .46)
              tone += .46f * v.perc * osc(6 * v.position);
            v.perc *= 1 - 9 / rate;
            organ[i] += tone * amp;
            if (v.position >= 1)
              v.position -= 1;
          }
          v.position += step;
        }
      }
    // Stereo rotating horn with Doppler delay and a stationary low end.
    int length = int(rotor.size());
    for (int i = 0; i < n; i++) {
      speed += (.76f + 5.52f * wheel - speed) * 1.5f / rate;
      angle += speed / rate;
      if (angle >= 1)
        angle -= 1;
      float x = .72f * std::tanh(1.7f * organ[i]);
      bottom += (x - bottom) * (1 - std::exp(-3800.f / rate));
      rotor[cursor] = x - bottom;
      for (int c = 0; c < 2; c++) {
        float phase = angle + c * .29f;
        float delay = rate * (.003f + .00086f * osc(phase));
        int j = (cursor + length - int(delay)) % length;
        float high =
            rotor[j] + (delay - int(delay)) *
                           (rotor[(j + length - 1) % length] - rotor[j]);
        out[c * n + i] += bottom * (1 + .065f * osc(phase)) +
                          (1 + .36f * osc(phase + .25)) * high;
      }
      cursor = (cursor + 1) % length;
    }
    clock += n;
  }
};
