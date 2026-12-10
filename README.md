# Soundac - Software synthesizer

Open source software synthesizer and MIDI keyboard player written in C++.

![Soundac screenshot](assets/screenshot_1.png)
![Synth wave screenshot](assets/screenshot_2.png)

---

## Features
- Oscillators that generate sound with various waveforms
- Combining multiple oscillators to create unique sounds
- Low Frequency Oscillators to combine with main ones to achieve tremolo
- Raising or lowering octaves
- ADSR Envelope that can be attached to any oscillator for shaping of the sound
- Oscilloscope view of the output waveform
- Low-pass and high-pass filters with resonance control to attenuate certain frequencies
- Audio DSP effects: Delay, Reverb, Distortion
- Sound preset saving and loading for preserving unique sounds
- Supported channels: Mono
- MIDI keyboard connection support for playing and controlling sound effects

---

## Building

```
git clone --recursive https://github.com/kv128m/Soundac-Software-Synthesizer
cd Soundac-Software-Synthesizer
mkdir build && cd build
cmake ..
make soundac-synthesizer
./soundac-synthesizer
```

---

## License
This project is licensed under the **MIT License** — see the [LICENSE](LICENSE) file for details.



