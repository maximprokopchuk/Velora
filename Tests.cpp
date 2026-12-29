#include "Synth.cpp"
#include <fstream>
#include <iostream>
#define verifyVelora(v)                                                        \
  do {                                                                         \
    if (!(v))                                                                  \
      throw std::runtime_error(#v);                                            \
  } while (false)
int main() {
  ScopedJuceInitialiser_GUI gui;
  Synth s;
  s.prepareToPlay(48000, 256);
  verifyVelora(s.studio.library->count == 258);
  int roots[] = {30, 11, 13, 13, 21, 11};
  for (int j = 0; j < 6; j++)
    for (int k = 0; k < (j == 0 ? 4 : 2); k++)
      verifyVelora(s.studio.library->group[j][k].size() == size_t(roots[j]));
  std::cerr << "258 Studio samples decoded\n";
  AudioBuffer<float> b(2, 256);
  MidiBuffer m;
  for (int k = 0; k <= 128; k++)
    verifyVelora(s.preset(k) >= 0);
  s.learn = Cut;
  s.event(MidiMessage::controllerEvent(1, 74, 63));
  verifyVelora(s.cc[Cut] == 74 && s.val(Cut) > .49 && s.val(Cut) < .5);
  MemoryBlock state;
  s.getStateInformation(state);
  s.setStateInformation(state.getData(), int(state.getSize()) - 1);
  verifyVelora(!s.enhanced);
  s.cc[Cut] = -1;
  s.select(30);
  s.setStateInformation(state.getData(), int(state.getSize()));
  verifyVelora(s.enhanced && s.index == 129 && s.cc[Cut] == 74);
  s.cc[Cut] = -1;
  s.event(MidiMessage::pitchWheel(1, 12288));
  verifyVelora(s.bend == .5f);
  s.event(MidiMessage::controllerEvent(1, 1, 127));
  verifyVelora(s.mod == 1.f);
  s.reset();
  s.select(131);
  s.set(Space, 0);
  s.set(Chorus, 0);
  m.addEvent(MidiMessage::noteOn(1, 60, .85f), 0);
  m.addEvent(MidiMessage::controllerEvent(1, 64, 127), 10);
  m.addEvent(MidiMessage::noteOff(1, 60), 20);
  for (int i = 0; i < 200; i++)
    s.processBlock(b, m);
  std::cerr << b.getMagnitude(0, 256) << "\n";
  verifyVelora(b.getMagnitude(0, 256) > .001);
  m.addEvent(MidiMessage::controllerEvent(1, 64, 0), 0);
  for (int i = 0; i < 200; i++)
    s.processBlock(b, m);
  std::cerr << b.getMagnitude(0, 256) << "\n";
  verifyVelora(b.getMagnitude(0, 256) < .0001);
  std::cerr << "Pedal, mappings, state OK\n";
  for (int patch : {19, 48}) {
    s.reset();
    s.select(patch);
    s.set(Space, 0);
    m.addEvent(MidiMessage::noteOn(1, 60, .66f), 0);
    for (int j = 0; j < 2400; j++) {
      s.processBlock(b, m);
      verifyVelora(std::isfinite(b.getMagnitude(0, 256)));
    }
    verifyVelora(b.getMagnitude(0, 256) > .0001f);
  }
  Editor ed(s);
  ed.setSize(1200, 790);
  int chords[][5] = {{45, 52, 59, 60, 67},
                     {41, 48, 57, 64, 67},
                     {48, 55, 59, 62, 64},
                     {43, 50, 57, 60, 62}};
  for (int id : {129, 131, 130, 133, 134, 135}) {
    s.reset();
    s.select(id);
    MidiBuffer seq;
    for (int i = 0; i < 4; i++)
      for (int j = 0; j < 5; j++) {
        int start = i * 96000 + j * ((id == 130 || id == 135) ? 10000 : 530);
        seq.addEvent(MidiMessage::noteOn(1, chords[i][j], .58f + .08f * j),
                     start);
        seq.addEvent(MidiMessage::noteOff(1, chords[i][j]),
                     (i + 1) * 96000 - 3200);
      }
    std::ofstream out(std::to_string(id) + ".raw", std::ios::binary);
    float peak = 0;
    for (int pos = 0; pos < 528000; pos += 256) {
      m.addEvents(seq, pos, 256, -pos);
      s.processBlock(b, m);
      if (pos == 48128 && (id == 129 || id == 131 || id == 130)) {
        ed.face.tab = id == 129 ? 0 : id == 131 ? 1 : 2;
        auto image = ed.createComponentSnapshot(ed.getLocalBounds());
        FileOutputStream f(File::getCurrentWorkingDirectory().getChildFile(
            String(id) + ".png"));
        f.setPosition(0);
        f.truncate();
        PNGImageFormat().writeImageToStream(image, f);
      }
      for (int i = 0; i < 256; i++)
        for (int c = 0; c < 2; c++) {
          float v = b.getSample(c, i);
          verifyVelora(std::isfinite(v));
          peak = jmax(peak, std::abs(v));
          out.write((char *)&v, 4);
        }
    }
    std::cerr << id << " " << s.name(id) << " peak " << peak << "\n";
    verifyVelora(peak > .005 && peak < 1);
  }

  Synth sweep;
  sweep.prepareToPlay(44100, 256);
  for (int id = 0; id < total; id++) {
    sweep.select(id);
    sweep.reset();
    int k = id == 128 ? 36 : 60;
    m.addEvent(MidiMessage::noteOn(1, k, .83f), 31);
    float mx = 0;
    for (int j = 0; j < 90; j++) {
      sweep.processBlock(b, m);
      mx = jmax(mx, b.getMagnitude(0, 256));
    }
    if (mx < .00001f)
      std::cerr << "Low signal: " << sweep.name(id) << "\n";
    verifyVelora(mx > 0 && mx < 1);
  }
  std::cerr << total << " presets passed at 44100 Hz\n";
}
