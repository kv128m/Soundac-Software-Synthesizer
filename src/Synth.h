#ifndef SYNTH_H
#define SYNTH_H

#include "Delay.h"
#include "Distortion.h"
#include "Filter.h"
#include "MidiInput.h"
#include "Oscillator.h"
#include "Reverb.h"
#include "WavetableOscillator.h"
#include "src/AverageFloat.h"
#include <vector>

#define SIGNAL_DISPLAY_WIDTH 1024
#define SIGNAL_DISPLAY_HEIGHT 900

class Synth {
public:
   
    float signal[STREAM_BUFFER_SIZE];

    std::vector<Oscillator> oscillators;
    WavetableOscillator tableOsc;

    float masterVolume = 1.0f;

    MidiInput midi;

    std::string presetName;
    std::vector<SoundPreset> presets;
    SoundPreset* selectedPreset;

    Delay* delay;
    Filter* filter;
    Reverb* reverb;
    Distortion* distortion;

    AverageFloat avgRms;
    AverageFloat audioFrameTime;

    Synth();
    ~Synth();
   
    void initDefaultOscillators();
    void addOscillator();
    void addOscillator(Oscillator osc);
    void removeOscillator(int oscIndex);

    void processSignal();
    void drawSignal();

    void loadPresets();
    void selectPreset(std::string name);
    void savePreset(std::string name);
    void onNewPreset();

    float processEffects(float input);
    void initEffects();

    void channelAction(int channel, int action);
    void setModulation(int modulation);
    void setPitchModulation(int pitch1, int pitch2);
    void setMasterVolume(float volume);
    
private:
   void calculateRMS(); 
};


#endif
