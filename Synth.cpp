#include "BinaryData.h"
#include <juce_audio_utils/juce_audio_utils.h>
#define TSF_IMPLEMENTATION
#define TSF_NO_STDIO
#define TSF_RENDER_EFFECTSAMPLEBLOCK 16
#include "tsf.h"
using namespace juce;
#include "Studio.h"
enum {
  Atk,
  Dec,
  Sus,
  Rel,
  Cut,
  Res,
  Warm,
  Space,
  Master,
  A,
  B,
  Echo,
  Chorus,
  Speed,
  Arp,
  EqLow,
  EqMid,
  EqHigh,
  Count
};
const char *labels[] = {
    "Attack", "Decay",    "Sustain",  "Release", "Cutoff",  "Resonance",
    "Warmth", "Reverb",   "Master",   "Layer A", "Layer B", "Delay",
    "Chorus", "Arp rate", "Arpeggio", "Low",     "Mid",     "High"};
const char *groups[] = {"All Sounds", "Favorites", "Pianos", "Electric Keys",
                        "Organs",     "Strings",   "Brass",  "Woodwinds",
                        "Synths",     "Pads",      "Bass",   "Guitars",
                        "Percussion", "World",     "Effects"};
int category(int i) {
  if (i < 4)
    return 2;
  if (i < 8)
    return 3;
  if (i < 16)
    return 12;
  if (i < 24)
    return 4;
  if (i < 32)
    return 11;
  if (i < 40)
    return 10;
  if (i < 56)
    return 5;
  if (i < 64)
    return 6;
  if (i < 80)
    return 7;
  if (i < 88)
    return 8;
  if (i < 96)
    return 9;
  if (i < 104)
    return 14;
  if (i < 112)
    return 13;
  return i <= 119 || i == 128 ? 12 : 14;
}
struct Patch {
  String name;
  int a, b;
  float attack, release, tone, wet, mix;
};
const Patch special[] = {{"Velvet Strings", 48, 42, .22, .46, .74, .34, .42},
                         {"Midnight Tines", 4, 89, .03, .35, .72, .26, .23},
                         {"Amber Drawbars", 16, 17, .01, .14, .87, .19, .56},
                         {"Glass Cathedral", 19, 52, .12, .58, .84, .48, .35},
                         {"Felt & Air", 0, 49, .015, .32, .61, .29, .26},
                         {"Afterglow", 89, 98, .39, .61, .64, .45, .51},
                         {"Coastal Nylon", 24, 11, .01, .25, .85, .21, .17},
                         {"Deep Current", 38, 33, .01, .12, .53, .06, .55},
                         {"Northern Lights", 91, 54, .36, .63, .79, .53, .45},
                         {"Stage Brass", 61, 56, .05, .22, .91, .2, .44},
                         {"Bamboo Mist", 77, 88, .08, .42, .71, .39, .28},
                         {"Silver Lead", 81, 80, .02, .21, .69, .24, .31},
                         {"Ivory Choir", 0, 52, .01, .46, .88, .36, .25},
                         {"Sunday Upright", 3, 16, .02, .22, .71, .18, .23},
                         {"Cinema Grand", 1, 48, .01, .41, .83, .3, .43},
                         {"Twin Hammers", 2, 4, .02, .17, .76, .19, .52},
                         {"Mellow Reed", 5, 26, .018, .28, .66, .23, .26},
                         {"Funk Circuit", 7, 36, .01, .11, .93, .1, .18},
                         {"Chapel Bells", 19, 14, .04, .47, .77, .39, .19},
                         {"Dusty Rotor", 17, 18, .03, .19, .61, .18, .47},
                         {"Blue Gospel", 16, 52, .065, .37, .73, .31, .31},
                         {"Reed & Pipes", 20, 19, .085, .29, .69, .27, .39},
                         {"Viola Section", 41, 49, .16, .41, .67, .32, .49},
                         {"Solo & Ensemble", 40, 48, .13, .34, .81, .34, .39},
                         {"Pizzicato Box", 45, 8, .01, .18, .84, .21, .23},
                         {"Low Tremolo", 44, 43, .18, .43, .65, .38, .42},
                         {"Angel Harp", 46, 91, .02, .36, .81, .38, .29},
                         {"Horn Summit", 60, 49, .14, .33, .74, .28, .43},
                         {"Soft Flugel", 59, 66, .05, .22, .68, .21, .31},
                         {"Forest Duo", 73, 71, .06, .25, .79, .24, .46},
                         {"Oboe Quartet", 68, 41, .12, .32, .78, .26, .29},
                         {"Electric Halo", 27, 92, .015, .4, .75, .39, .27},
                         {"Highway Steel", 25, 30, .02, .17, .73, .2, .17},
                         {"Round Bass", 32, 35, .01, .17, .57, .07, .45},
                         {"Deep Pulse", 39, 38, .012, .12, .46, .08, .51},
                         {"Skyline", 90, 81, .3, .51, .55, .31, .32},
                         {"Slow Bloom", 94, 53, .42, .53, .74, .39, .29},
                         {"Solar Dust", 95, 99, .29, .49, .59, .4, .36},
                         {"Tape Square", 80, 87, .03, .26, .63, .24, .26},
                         {"Night Glass", 8, 10, .01, .35, .76, .4, .28},
                         {"Wood & Wire", 12, 24, .015, .31, .67, .21, .32},
                         {"Silk Road", 104, 107, .02, .32, .69, .26, .38},
                         {"Distant Koto", 107, 77, .03, .33, .81, .35, .22},
                         {"Rain Choir", 96, 52, .31, .54, .73, .45, .35}};
constexpr int total = 129 + int(std::size(special));
struct Synth final : AudioProcessor {
  tsf *bank =
      tsf_load_memory(BinaryData::TimGM6mb_sf2, BinaryData::TimGM6mb_sf2Size);
  AudioParameterFloat *p[Count];
  std::atomic<int> layer[2]{48, 42}, index{129}, learn{-1}, cc[Count];
  std::atomic<bool> fav[total]{}, panic{false};
  std::atomic<float> peak{0}, bend{0}, mod{0};
  std::atomic<int> wheel{-1}, vibrato{-1};
  MidiKeyboardState keys;
  StudioEngine studio;
  std::atomic<bool> enhanced{true};
  Reverb room;
  float rate = 44100, phase = 0, slow = 0, expression = 1, vol = 1, low[2]{},
        band[2]{}, lows[2]{}, mids[2]{};
  AudioBuffer<float> delay;
  int pos = 0, arpKey = -1, last = -1, remain = 0;
  float held[128]{};
  bool running = false;
  Synth()
      : AudioProcessor(BusesProperties().withOutput(
            "Output", AudioChannelSet::stereo(), true)) {
    float init[] = {.22, .48, .84, .46, .74, .12, .18, .34, .72,
                    .83, .42, .0,  .08, .42, 0,   .5,  .5,  .5};
    for (int i = 0; i < Count; i++) {
      cc[i] = -1;
      addParameter(p[i] = new AudioParameterFloat(
                       ParameterID("v" + String(i), 1), labels[i],
                       NormalisableRange<float>(0.f, 1.f), init[i]));
    }
    for (auto &f : fav)
      f = false;
    jassert(bank);
  }
  ~Synth() override { tsf_close(bank); }
  float val(int i) const { return p[i]->get(); }
  void set(int i, float v) { p[i]->setValueNotifyingHost(jlimit(0.f, 1.f, v)); }
  int preset(int n) const {
    return tsf_get_presetindex(bank, n == 128 ? 128 : 0, n % 128);
  }
  String name(int n) const {
    if (n >= 129)
      return special[n - 129].name;
    if (n == 128)
      return "Studio Drums";
    if (n == 19)
      return "Pipe Organ";
    if (n == 0)
      return "Concert Grand";
    if (n == 42)
      return "Cello";
    if (n == 48)
      return "String Ensemble";
    return String::fromUTF8(tsf_get_presetname(bank, preset(n))).trim();
  }
  void select(int n) {
    auto t = n >= 129 ? special[n - 129]
                      : Patch{"", n, 89, .025f, .27f, .92f, .19f, 0};
    index = n;
    layer[0] = t.a;
    layer[1] = t.b;
    set(Atk, t.attack);
    set(Dec, .48);
    set(Sus, .84);
    set(Rel, t.release);
    set(Cut, t.tone);
    set(Res, .12);
    set(Warm, .18);
    set(Space, t.wet);
    set(A, .83);
    set(B, t.mix);
    set(Echo, 0);
    set(Chorus, .08);
    set(Arp, 0);
    set(EqLow, .5);
    set(EqMid, .5);
    set(EqHigh, .5);
  }
  const String getName() const override { return "Velora"; }
  bool acceptsMidi() const override { return true; }
  bool producesMidi() const override { return false; }
  double getTailLengthSeconds() const override { return 12; }
  int getNumPrograms() override { return 1; }
  int getCurrentProgram() override { return 0; }
  void setCurrentProgram(int) override {}
  const String getProgramName(int) override { return {}; }
  void changeProgramName(int, const String &) override {}
  bool hasEditor() const override { return true; }
  AudioProcessorEditor *createEditor() override;
  void getStateInformation(MemoryBlock &m) override {
    MemoryOutputStream s(m, false);
    s.writeInt(1);
    s.writeInt(index);
    for (auto &x : layer)
      s.writeInt(x);
    for (int i = 0; i < Count; i++) {
      s.writeFloat(val(i));
      s.writeInt(cc[i]);
    }
    for (auto &f : fav)
      s.writeBool(f);
    s.writeBool(enhanced);
  }
  void setStateInformation(const void *d, int len) override {
    MemoryInputStream s(d, size_t(len), false);
    if (len < 16 + Count * 8 + total || s.readInt() != 1)
      return;
    index = jlimit(0, total - 1, s.readInt());
    for (auto &x : layer)
      x = jlimit(0, 128, s.readInt());
    for (int i = 0; i < Count; i++) {
      float v = s.readFloat();
      if (std::isfinite(v))
        set(i, v);
      cc[i] = jlimit(-1, 119, s.readInt());
    }
    for (auto &f : fav)
      f = s.readBool();
    enhanced = !s.isExhausted() && s.readBool();
  }
  void prepareToPlay(double sr, int) override {
    rate = float(sr);
    studio.prepare(rate);
    tsf_reset(bank);
    tsf_set_output(bank, TSF_STEREO_UNWEAVED, int(sr), -10);
    tsf_set_max_voices(bank, 128);
    for (int c = 0; c < 2; c++)
      tsf_channel_set_presetindex(bank, c, 0);
    room.setSampleRate(sr);
    delay.setSize(2, int(sr));
    reset();
  }
  void reset() override {
    studio.clear();
    for (int c = 0; c < 2; c++) {
      tsf_channel_set_sustain(bank, c, 0);
      tsf_channel_sounds_off_all(bank, c);
      low[c] = band[c] = lows[c] = mids[c] = 0;
    }
    room.reset();
    delay.clear();
    mod = 0;
    bend = 0;
    vol = expression = 1;
    pos = remain = 0;
    arpKey = last = -1;
    std::fill_n(held, 128, 0.f);
  }
  void releaseResources() override {}
  float seconds(int i) const {
    return .002f + val(i) * val(i) * (i == Atk ? 3.f : i == Rel ? 7.f : 5.f);
  }
  void note(int k, float velocity) {
    if (velocity <= 0)
      studio.off(k);
    for (int c = 0; c < 2; c++) {
      if (velocity <= 0) {
        tsf_channel_note_off(bank, c, k);
        continue;
      }
      if (val(A + c) == 0)
        continue;
      int program = layer[c];
      if (enhanced && studio.library->count == 258 &&
          StudioEngine::supported(program)) {
        studio.start(program, k, c, velocity, seconds(Atk), seconds(Dec),
                     val(Sus), seconds(Rel));
        continue;
      }
      int id = preset(program);
      if (id < 0)
        continue;
      auto &pr = bank->presets[id];
      for (int j = 0; j < pr.regionNum; j++) {
        auto &e = pr.regions[j].ampenv;
        e.attack = seconds(Atk);
        e.decay = seconds(Dec);
        e.sustain = val(Sus);
        e.release = seconds(Rel);
      }
      tsf_channel_set_presetindex(bank, c, id);
      tsf_channel_note_on(bank, c, k, std::pow(velocity, .72f));
    }
  }
  void event(const MidiMessage &m) {
    if (m.isAllNotesOff() || m.isAllSoundOff()) {
      reset();
      return;
    }
    if (m.isNoteOnOrOff()) {
      int k = m.getNoteNumber();
      float v = m.isNoteOn() ? m.getFloatVelocity() : 0;
      held[k] = v;
      if (!running)
        note(k, v);
      else if (!v && arpKey == k) {
        note(k, 0);
        arpKey = -1;
      }
    }
    if (m.isPitchWheel())
      bend = (m.getPitchWheelValue() - 8192) / 8192.f;
    if (m.isController()) {
      int num = m.getControllerNumber();
      float v = m.getControllerValue() / 127.f;
      if (num == 64) {
        studio.sustain(v >= .5f);
        for (int c = 0; c < 2; c++)
          tsf_channel_set_sustain(bank, c, v >= .5f);
        return;
      }
      if (num == 1) {
        mod = v;
        return;
      }
      if (num == 7) {
        vol = v;
        return;
      }
      if (num == 11) {
        expression = v;
        return;
      }
      if (num >= 120)
        return;
      int dest = learn.exchange(-1);
      if (dest >= 0) {
        for (auto &x : cc)
          if (x == num)
            x = -1;
        cc[dest] = num;
      }
      for (int i = 0; i < Count; i++)
        if (cc[i] == num)
          set(i, v);
    }
  }
  void render(float *l, float *r, int n) {
    float tmp[128];
    while (n > 0) {
      if (running && remain <= 0) {
        if (arpKey >= 0)
          note(arpKey, 0);
        arpKey = -1;
        for (int i = 1; i <= 128; i++) {
          int k = (last + i) % 128;
          if (held[k] > 0) {
            arpKey = last = k;
            note(k, held[k]);
            break;
          }
        }
        remain = arpKey < 0 ? 32 : int(rate / (2 + val(Speed) * 12));
      }
      int size = jmin(n, running ? jmin(64, remain) : 64);
      if (running)
        remain -= size;
      phase = std::fmod(phase + size * 5.4f / rate, 1.f);
      for (int c = 0; c < 2; c++) {
        tsf_channel_set_tuning(
            bank, c, 2 * bend + .42f * mod * std::sin(6.283185f * phase));
        tsf_channel_set_volume(bank, c, val(A + c) * expression * vol);
      }
      tsf_render_float(bank, tmp, size, 0);
      studio.mix(tmp, size, 2 * bend + .42f * mod * std::sin(6.283185f * phase),
                 std::sin(6.283185f * phase), mod, val(A) * expression * vol,
                 val(B) * expression * vol);
      std::copy_n(tmp, size, l);
      std::copy_n(tmp + size, size, r);
      l += size;
      r += size;
      n -= size;
    }
  }
  void processBlock(AudioBuffer<float> &buf, MidiBuffer &midi) override {
    ScopedNoDenormals guard;
    int n = buf.getNumSamples();
    buf.clear();
    if (!n)
      return;
    keys.processNextMidiBuffer(midi, 0, n, true);
    if (panic.exchange(false)) {
      reset();
      keys.reset();
    }
    if (auto w = wheel.exchange(-1); w >= 0)
      bend = (w - 8192) / 8192.f;
    if (auto w = vibrato.exchange(-1); w >= 0)
      mod = w / 127.f;
    if (running != (val(Arp) >= .5f)) {
      running = !running;
      studio.clear();
      for (int c = 0; c < 2; c++)
        tsf_channel_sounds_off_all(bank, c);
      arpKey = last = -1;
      remain = 0;
      if (!running)
        for (int k = 0; k < 128; k++)
          if (held[k] > 0)
            note(k, held[k]);
    }
    auto l = buf.getWritePointer(0), r = buf.getWritePointer(1);
    int start = 0;
    for (auto e : midi) {
      int stop = jlimit(start, n, e.samplePosition);
      render(l + start, r + start, stop - start);
      event(e.getMessage());
      start = stop;
    }
    midi.clear();
    render(l + start, r + start, n - start);
    float g = std::tan(MathConstants<float>::pi *
                       jmin(.43f, 90.f * std::pow(200.f, val(Cut)) / rate));
    float q = 1.6f - 1.42f * val(Res), drive = 1 + 3 * val(Warm),
          echo = val(Echo), cho = val(Chorus);
    // Complementary one-pole crossovers at 220 Hz and 3.2 kHz.
    auto gain = [&](int i) {
      return Decibels::decibelsToGain(24.f * val(i) - 12.f) - 1.f;
    };
    float bass = gain(EqLow), mid = gain(EqMid), treble = gain(EqHigh);
    float fl = 1 - std::exp(-MathConstants<float>::twoPi * 220 / rate);
    float fh = 1 - std::exp(-MathConstants<float>::twoPi * 3200 / rate);
    int len = delay.getNumSamples();
    for (int i = 0; i < n; i++) {
      slow = std::fmod(slow + .32f / rate, 1.f);
      float wobble = .0027f * std::sin(6.283185f * slow);
      for (int c = 0; c < 2; c++) {
        auto &x = (c ? r : l)[i];
        float b = (band[c] + g * (x - low[c])) / (1 + g * (g + q)),
              a = low[c] + g * b;
        band[c] = 2 * b - band[c];
        low[c] = 2 * a - low[c];
        lows[c] += fl * (a - lows[c]);
        mids[c] += fh * (a - mids[c]);
        a +=
            bass * lows[c] + mid * (mids[c] - lows[c]) + treble * (a - mids[c]);
        float t = rate * (.014f + (c ? wobble : -wobble));
        int j = (pos + len - int(t)) % len;
        auto d = delay.getWritePointer(c);
        float ch = d[j] + (t - int(t)) * (d[(j + len - 1) % len] - d[j]);
        float tap = d[(pos + len - int(rate * (c ? .375f : .25f))) % len];
        d[pos] = a + .38f * tap * echo;
        x = a + ch * cho * .55f + tap * echo * .67f;
      }
      pos = (pos + 1) % len;
    }
    Reverb::Parameters rp;
    rp.roomSize = .64f;
    rp.wetLevel = val(Space) * .42f;
    rp.dryLevel = .5f;
    room.setParameters(rp);
    room.processStereo(l, r, n);
    float mx = 0;
    for (int i = 0; i < n; i++)
      for (auto x : {l + i, r + i}) {
        *x = .96f * std::tanh(*x * drive * val(Master) * 1.45f);
        mx = jmax(mx, std::abs(*x));
      }
    peak = jmax(mx, peak.load() * .93f);
  }
};
struct Face : Component, private Timer {
  Synth &s;
  Image art = ImageCache::getFromMemory(BinaryData::Panel_png,
                                        BinaryData::Panel_pngSize);
  MidiKeyboardComponent piano;
  TextEditor search;
  Colour gold{0xffffbb58}, ivory{0xffffefd5}, dim{0xffb3aaa1};
  int tab = 0, oct = 3, drag = -1;
  float origin = 0;
  struct Dial {
    int id, x, y, r;
  };
  std::vector<Dial> dials;
  Face(Synth &sy)
      : s(sy), piano(s.keys, MidiKeyboardComponent::horizontalKeyboard) {
    addAndMakeVisible(piano);
    piano.setBounds(217, 641, 968, 134);
    piano.setKeyWidth(968.f / 36);
    piano.setScrollButtonsVisible(false);
    range();
    piano.setColour(piano.whiteNoteColourId, ivory);
    piano.setColour(piano.blackNoteColourId, Colour(0xff171413));
    piano.setColour(piano.keyDownOverlayColourId, gold);
    piano.setColour(piano.keySeparatorLineColourId, Colour(0xff483a30));
    addAndMakeVisible(search);
    search.setBounds(18, 107, 196, 32);
    search.setTextToShowWhenEmpty("Search sounds...", dim);
    search.setColour(TextEditor::backgroundColourId, Colour(0xff121111));
    search.setColour(TextEditor::focusedOutlineColourId, gold);
    search.onReturnKey = [this] { browse(0, -1, search.getText()); };
    search.onEscapeKey = [this] {
      search.clear();
      piano.grabKeyboardFocus();
    };
    startTimerHz(20);
  }
  void range() {
    piano.setAvailableRange(oct * 12, oct * 12 + 60);
    piano.setKeyPressBaseOctave(oct + 1);
  }
  void timerCallback() override { repaint(); }
  void browse(int group, int slot = -1, String query = {}) {
    PopupMenu menu;
    for (int j = 0; j < total; j++) {
      int i = (j + 129) % total;
      if (slot >= 0 && i >= 129)
        continue;
      int cat = category(i >= 129 ? special[i - 129].a : i);
      if ((group == 0 || (group == 1 && s.fav[i]) || group == cat) &&
          s.name(i).containsIgnoreCase(query)) {
        menu.addItem(i + 1, s.name(i), true,
                     i == (slot < 0 ? s.index.load() : s.layer[slot].load()));
      }
    }
    if (!menu.getNumItems())
      menu.addItem(999, "No matches", false);
    menu.showMenuAsync(
        PopupMenu::Options().withTargetComponent(this).withTargetScreenArea(
            {Desktop::getMousePosition().x, Desktop::getMousePosition().y, 1,
             1}),
        [safe = SafePointer<Face>(this), slot](int r) {
          if (!safe || !r || r > total)
            return;
          if (slot < 0)
            safe->s.select(r - 1);
          else {
            safe->s.layer[slot] = r - 1;
            if (safe->s.val(A + slot) == 0)
              safe->s.set(A + slot, .5);
          }
        });
  }
  void paint(Graphics &g) override {
    dials.clear();
    auto box = [&](int x, int y, int w, int h, Colour c, int rad = 7) {
      g.setColour(c);
      g.fillRoundedRectangle(float(x), float(y), float(w), float(h),
                             float(rad));
    };
    auto txt = [&](String text, int x, int y, int w, int h, float size,
                   Colour colour, bool centre = false) {
      g.setColour(colour);
      g.setFont(FontOptions(size));
      g.drawFittedText(
          text, x, y, w, h,
          centre ? Justification::centred : Justification::centredLeft, 1);
    };
    auto dial = [&](int id, int x, int y, int r) {
      dials.push_back({id, x, y, r});
      float a = -2.38f + 4.76f * s.val(id);
      for (int i = 0; i <= 24; i++) {
        float t = -2.38f + 4.76f * i / 24;
        g.setColour(t <= a ? gold : Colour(0xff73665a));
        g.drawLine(x + (r + 3) * sin(t), y - (r + 3) * cos(t),
                   x + (r + 7) * sin(t), y - (r + 7) * cos(t), 1.6f);
      }
      g.setColour(Colours::black);
      g.fillEllipse(x - r - 1, y - r + 2, 2 * r + 2, 2 * r + 2);
      g.setGradientFill(ColourGradient(Colour(0xff514942), x - r, y - r,
                                       Colour(0xff121112), x + r, y + r,
                                       false));
      g.fillEllipse(x - r, y - r, 2 * r, 2 * r);
      Path path;
      path.addCentredArc(x, y, r + 2, r + 2, 0, -2.38f, a, true);
      g.setColour(gold);
      g.strokePath(path, PathStrokeType(2));
      g.setColour(ivory);
      g.drawLine(x + r * .48f * sin(a), y - r * .48f * cos(a),
                 x + (r - 3) * sin(a), y - (r - 3) * cos(a), 2.6f);
      if (id != Master) {
        txt(labels[id], x - 64, y + r + 10, 128, 22, 17, ivory, true);
        String v = (id == Atk || id == Dec || id == Rel)
                       ? String(s.seconds(id), 3) + " s"
                   : id == Speed ? String(2 + 12 * s.val(id), 1) + " Hz"
                                 : String(roundToInt(s.val(id) * 100)) + "%";
        if (id >= EqLow)
          v = String(24 * s.val(id) - 12, 1) + " dB";
        if (s.learn == id)
          v = "Move CC";
        else if (s.cc[id] >= 0)
          v += "   CC " + String(s.cc[id].load());
        txt(v, x - 63, y + r + 32, 126, 17, 14, gold, true);
      }
    };
    g.fillAll(Colour(0xff100f0f));
    g.setGradientFill(ColourGradient(Colour(0xff312e2b), 0, 0,
                                     Colour(0xff151414), 0, 620, false));
    g.fillRect(0, 0, 231, 624);
    g.drawImage(art, 0, 0, 232, 60, 0, 0, 297, 77);
    box(392, 9, 398, 41, Colour(0xff24201c));
    txt("<", 406, 8, 36, 42, 24, gold, true);
    txt(s.name(s.index), 444, 8, 260, 42, 22, ivory, true);
    txt(s.fav[s.index] ? String::charToString(0x2605)
                       : String::charToString(0x2606),
        704, 7, 42, 42, 22, gold, true);
    txt(">", 746, 8, 36, 42, 24, gold, true);
    txt("Load", 254, 10, 57, 40, 16, dim, true);
    txt("Save", 319, 10, 57, 40, 16, dim, true);
    txt("PANIC", 818, 10, 64, 40, 14, dim, true);
    for (int i = 0; i < 18; i++)
      box(904 + 7 * i, 24, 5, 12, s.peak * 18 > i ? gold : Colour(0xff393633),
          1);
    txt("MASTER", 1051, 10, 80, 40, 14, ivory, true);
    dial(Master, 1160, 30, 20);
    txt("Library", 21, 64, 180, 40, 23, ivory);
    int cat = category(s.layer[0]);
    for (int i = 0; i < 15; i++) {
      int y = 150 + 31 * i;
      if (i == cat)
        box(9, y, 211, 30, Colour(0xff67451f));
      txt(i == 1   ? String::charToString(0x2605)
          : i == 0 ? String::charToString(0x2261)
                   : String(i - 1).paddedLeft('0', 2),
          20, y, 32, 30, 14, i == cat ? gold : dim, true);
      txt(groups[i], 63, y, 153, 30, 17, i == cat ? gold : ivory);
    }
    if (cat == 5)
      g.drawImage(art, 650, 61, 550, 221, 832, 78, 704, 284);
    else {
      for (int j = 0; j < 62; j++) {
        Path w;
        for (int x = 0; x < 550; x++) {
          float y = 170 +
                    std::sin(.014 * x + j * .032 + cat) *
                        std::sin(.006 * x + cat) * 78 +
                    std::cos(.028 * x + j * .06) * 20;
          if (x == 0)
            w.startNewSubPath(650 + x, y);
          else
            w.lineTo(650 + x, y);
        }
        g.setColour(gold.withAlpha(.18f));
        g.strokePath(w, PathStrokeType(.9f));
      }
    }
    g.setGradientFill(ColourGradient(Colour(0xff161312), 655, 0,
                                     Colour(0x00161312), 884, 0, false));
    g.fillRect(231, 61, 670, 221);
    txt(String(groups[cat]).toUpperCase() + "    /    " +
            String(s.index + 1).paddedLeft('0', 3),
        264, 80, 350, 28, 15, gold);
    txt(s.name(s.index), 261, 105, 512, 71, 49, ivory);
    for (int c = 0; c < 2; c++) {
      int y = 182 + c * 40;
      box(266, y, 28, 27, Colour(0xff403329));
      txt(c ? "B" : "A", 266, y, 28, 27, 16, gold, true);
      txt(s.name(s.layer[c]) + "   >", 309, y, 167, 27, 17, ivory);
      box(489, y + 12, 177, 4, Colour(0xff625a52));
      box(489, y + 12, int(177 * s.val(A + c)), 4, gold);
      g.setColour(ivory);
      g.fillEllipse(482 + 177 * s.val(A + c), y + 7, 14, 14);
    }
    box(232, 284, 968, 41, Colour(0xff2b2928), 0);
    for (int i = 0; i < 3; i++) {
      txt(StringArray{"Sound", "Effects", "MIDI & Settings"}[i], 244 + i * 151,
          284, 151, 40, 18, i == tab ? gold : ivory, true);
      if (i == tab)
        box(264 + i * 151, 321, 110, 3, gold);
    }
    if (StudioEngine::supported(s.layer[0]) ||
        StudioEngine::supported(s.layer[1])) {
      box(700, 290, 105, 29,
          s.enhanced ? Colour(0xff66451e) : Colour(0xff171616));
      txt(s.enhanced ? "STUDIO" : "CLASSIC", 700, 290, 105, 29, 15,
          s.enhanced ? gold : ivory, true);
    }
    txt(s.learn >= 0 ? "Move a MIDI control"
                     : "Right-click a knob for MIDI Learn",
        823, 284, 346, 40, 15, dim);
    Colour panel(0xff242323);
    if (tab == 0) {
      box(242, 334, 568, 279, panel);
      box(820, 334, 370, 279, panel);
      txt("Amplitude", 263, 342, 200, 28, 19, ivory);
      txt("Tone", 840, 342, 170, 28, 19, ivory);
      box(269, 379, 510, 94, Colour(0xff151817));
      g.setColour(Colour(0xff303633));
      for (int x = 279; x < 779; x += 35)
        g.drawVerticalLine(x, 382, 469);
      for (int y = 389; y < 470; y += 18)
        g.drawHorizontalLine(y, 275, 775);
      float x = 287 + 114 * s.val(Atk), z = x + 30 + 114 * s.val(Dec),
            y = 463 - 73 * s.val(Sus);
      Path line;
      line.startNewSubPath(277, 463);
      line.lineTo(x, 390);
      line.lineTo(z, y);
      line.lineTo(738 - 130 * s.val(Rel), y);
      line.lineTo(770, 463);
      g.setColour(Colour(0xffc4efb7));
      g.strokePath(line, PathStrokeType(2.4f));
      line.closeSubPath();
      g.setColour(Colour(0x327edf98));
      g.fillPath(line);
      for (int i = 0; i < 4; i++) {
        dial(i, 322 + i * 135, 525, 31);
        dial(4 + i, 918 + 171 * (i % 2), 406 + 126 * (i / 2), 30);
      }
    } else if (tab == 1) {
      box(242, 334, 948, 279, panel);
      txt("FX", 268, 392, 64, 30, 19, gold);
      txt("EQ", 268, 525, 64, 30, 19, gold);
      for (int j = 0; j < 3; j++)
        dial(EqLow + j, 387 + 158 * j, 527, 30);
      for (int i = 0; i < 4; i++)
        dial(std::array<int, 4>{Space, Echo, Chorus, Warm}[i], 387 + 143 * i,
             392, 30);
      box(913, 360, 235, 40,
          s.val(Arp) >= .5 ? Colour(0xff795326) : Colour(0xff393634));
      txt(s.val(Arp) >= .5 ? "Arpeggiator   ON" : "Arpeggiator   OFF", 913, 360,
          235, 40, 18, ivory, true);
      dial(Speed, 1030, 480, 38);
    } else {
      box(242, 334, 948, 279, panel);
      txt("MIDI input   /   Omni", 277, 353, 600, 42, 25, gold);
      txt("Standalone: Options > Audio/MIDI Settings > enable your keyboard.",
          277, 405, 860, 30, 19, ivory);
      txt("Plug-in: route MIDI to Velora on an instrument track in your DAW.",
          277, 438, 860, 30, 19, ivory);
      txt("CC 1   Vibrato      CC 7   Volume      CC 11   Expression      CC "
          "64   Sustain      Bend   +/- 2 st",
          277, 478, 893, 30, 17, ivory);
      txt("Right-click a knob, then move a CC. Double-click to unmap.", 277,
          515, 830, 30, 17, dim);
      txt("A / W / S / E / D ...   Play notes with the computer keyboard", 277,
          551, 830, 30, 17, dim);
    }
    for (int i = 0; i < 2; i++) {
      box(26 + 57 * i, 652, 28, 93, panel);
      box(26 + 57 * i,
          654 + int((i ? 1 - s.mod.load() : (1 - s.bend.load()) * .5f) * 80),
          28, 10, gold);
      txt(i ? "MOD" : "PITCH", 10 + 57 * i, 748, 60, 25, 13, ivory, true);
    }
    txt("OCTAVE", 127, 657, 78, 29, 14, dim, true);
    txt("-   " + String(oct - 3) + "   +", 127, 695, 78, 32, 19, ivory, true);
  }
  std::unique_ptr<FileChooser> chooser;
  void patchFile(bool save) {
    chooser = std::make_unique<FileChooser>(
        save ? "Save patch" : "Load patch",
        File::getSpecialLocation(File::userDocumentsDirectory), "*.velora");
    int mode = save ? FileBrowserComponent::saveMode |
                          FileBrowserComponent::warnAboutOverwriting
                    : FileBrowserComponent::openMode;
    chooser->launchAsync(
        mode | FileBrowserComponent::canSelectFiles,
        [safe = SafePointer<Face>(this), save](const FileChooser &fc) {
          auto file = fc.getResult();
          if (!safe || file == File{})
            return;
          MemoryBlock m;
          if (save) {
            safe->s.getStateInformation(m);
            if (file.withFileExtension("velora").replaceWithData(m.getData(),
                                                                 m.getSize()))
              return;
          } else if ((file.getSize() == 16 + Count * 8 + total ||
                      file.getSize() == 17 + Count * 8 + total) &&
                     file.loadFileAsData(m) &&
                     ByteOrder::littleEndianInt(m.getData()) == 1) {
            safe->s.setStateInformation(m.getData(), int(m.getSize()));
            return;
          }
          AlertWindow::showMessageBoxAsync(MessageBoxIconType::WarningIcon,
                                           "Velora",
                                           "Cannot open or save this preset.");
        });
  }
  void mouseDown(const MouseEvent &e) override {
    int x = e.x, y = e.y;
    piano.grabKeyboardFocus();
    for (auto d : dials)
      if (std::hypot(x - d.x, y - d.y) < d.r + 10) {
        if (e.mods.isPopupMenu()) {
          s.learn = s.learn == d.id ? -1 : d.id;
          return;
        }
        drag = d.id;
        origin = s.val(drag);
        s.p[drag]->beginChangeGesture();
        return;
      }
    if (y < 60) {
      if (x >= 250 && x < 380)
        patchFile(x >= 315);
      else if (x >= 392 && x < 444)
        s.select((s.index + total - 1) % total);
      else if (x >= 444 && x < 704)
        browse(0);
      else if (x >= 704 && x < 746)
        s.fav[s.index] = !s.fav[s.index];
      else if (x >= 746 && x < 790)
        s.select((s.index + 1) % total);
      else if (x >= 810 && x < 890)
        s.panic = true;
    } else if (y > 630) {
      if (x < 123) {
        drag = Count + (x >= 70);
        mouseDrag(e);
      } else if (x < 211) {
        oct = jlimit(0, 5, oct + (x < 165 ? -1 : 1));
        range();
      }
    } else if (x < 231 && y >= 150 && y < 615)
      browse((y - 150) / 31);
    else if (x >= 700 && x <= 805 && y >= 290 && y <= 319 &&
             (StudioEngine::supported(s.layer[0]) ||
              StudioEngine::supported(s.layer[1])))
      s.enhanced = !s.enhanced;
    else if (x >= 244 && y >= 284 && y <= 325 && x < 697)
      tab = (x - 244) / 151;
    else if (x > 255 && x < 690 && y >= 180 && y < 260) {
      int c = (y - 180) / 40;
      if (x < 480)
        browse(0, c);
      else {
        drag = A + c;
        s.p[drag]->beginChangeGesture();
        mouseDrag(e);
      }
    } else if (tab == 1 && x >= 913 && x < 1148 && y >= 360 && y <= 400)
      s.set(Arp, s.val(Arp) < .5f ? 1.f : 0.f);
  }
  void mouseDoubleClick(const MouseEvent &e) override {
    for (auto d : dials)
      if (std::hypot(e.x - d.x, e.y - d.y) < d.r + 10) {
        s.cc[d.id] = -1;
        s.learn = -1;
      }
  }
  void mouseDrag(const MouseEvent &e) override {
    if (drag < 0)
      return;
    if (drag >= Count) {
      float v = jlimit(0.f, 1.f, (739 - e.y) / 80.f);
      if (drag == Count)
        s.wheel = int(16383 * v);
      else
        s.vibrato = int(127 * v);
    } else
      s.set(drag, drag == A || drag == B
                      ? (e.x - 489) / 177.f
                      : origin - e.getDistanceFromDragStartY() / 180.f);
  }
  void mouseUp(const MouseEvent &) override {
    if (drag == Count)
      s.wheel = 8192;
    if (drag >= 0 && drag < Count)
      s.p[drag]->endChangeGesture();
    drag = -1;
  }
};
struct Editor : AudioProcessorEditor {
  Face face;
  Editor(Synth &s) : AudioProcessorEditor(s), face(s) {
    addAndMakeVisible(face);
    face.setBounds(0, 0, 1200, 790);
    setResizable(true, true);
    getConstrainer()->setFixedAspectRatio(1200. / 790);
    setResizeLimits(720, 474, 2160, 1422);
    setSize(1080, 711);
  }
  void resized() override {
    face.setTransform(
        AffineTransform::scale(getWidth() / 1200.f, getHeight() / 790.f));
  }
};
AudioProcessorEditor *Synth::createEditor() { return new Editor(*this); }
AudioProcessor *JUCE_CALLTYPE createPluginFilter() { return new Synth; }
