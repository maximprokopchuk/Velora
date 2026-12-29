#include "Synth.cpp"
#include <fstream>
#include <iostream>

int main(int argc, char **argv) {
  ScopedJuceInitialiser_GUI gui;
  SharedResourcePointer<StudioLibrary> cache;
  for (int id : {0, 131, 19, 129}) {
    Synth s;
    s.prepareToPlay(48000, 256);
    s.select(id);
    s.enhanced = argc < 2 || String(argv[1]) != "classic";
    if (s.studio.library->count != 258)
      return 2;
    MidiBuffer seq;
    auto key = [&](double time, int k, int velocity, double length) {
      seq.addEvent(MidiMessage::noteOn(1, k, (uint8)velocity),
                   int(time * 48000));
      seq.addEvent(MidiMessage::noteOff(1, k), int((time + length) * 48000));
    };
    // Identical dynamic and chord tests, with no external instruments or
    // effects.
    for (int i = 0; i < 3; i++)
      key(.1 + .78 * i, 62, 38 + 37 * i, .56);
    int chords[][5] = {
        {38, 45, 53, 60, 64}, {43, 50, 59, 62, 69}, {36, 48, 55, 59, 64}};
    for (int j = 0; j < 3; j++) {
      double start = 2.55 + j * 2.35;
      for (int i = 0; i < 5; i++) {
        double offset = i * (id == 0 ? .155 : .014);
        key(start + offset, chords[j][i],
            (j == 0   ? 57
             : j == 1 ? 96
                      : 77) +
                i * 4,
            (j == 2 ? 3.15 : 2.25) - offset);
      }
    }
    std::ofstream out(std::to_string(id) + ".f32", std::ios::binary);
    AudioBuffer<float> b(2, 256);
    MidiBuffer m;
    for (int pos = 0; pos < 12 * 48000; pos += 256) {
      m.addEvents(seq, pos, 256, -pos);
      s.processBlock(b, m);
      for (int i = 0; i < 256; i++)
        for (int c = 0; c < 2; c++) {
          float v = b.getSample(c, i);
          if (!std::isfinite(v))
            return 1;
          out.write((char *)&v, 4);
        }
    }
    std::cerr << id << " " << s.name(id) << " OK\n";
  }
}
