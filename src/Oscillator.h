#ifndef OSCILLATOR_H
#define OSCILLATOR_H

#include "EffectsPreset.h"
#include "Note.h"
#include "Voice.h"
#include "nlohmann/json.hpp"
#include <cmath>
#include <string>
#include <vector>

#define STREAM_BUFFER_SIZE 1024
#define SAMPLE_RATE 44100
#define SAMPLE_DURATION (1.0f / SAMPLE_RATE)

#define MIN_DECIBELS -100.0f
#define MAX_DECIBELS 0.0f

enum class WaveType {
    SINE,
    SAWTOOTH,
    SQUARE,
    TRIANGLE,
    NOISE
};

class Oscillator {
public:

    float amplitude = 1.0f;
    int octave = 0;
    float dBLevel = 0.0f;

    float inputFrequency = 0.0f;

    static const int numWaveTypes = 5;

    WaveType type;

    std::vector<Voice> voices;

    Envelope envelope;

    OscillatorLFO lfo;
    bool isLFOAdded = false;

    Oscillator(); 
    Oscillator(float amplitude);
    Oscillator(WaveType type);
    Oscillator(WaveType type, float amplitude);

    void setLevel(float dB);
    void setAmplitude(float value);

    static float generateWave(float phase, WaveType type); 

    float updateOsc();

    void noteOn(Note note);
    void noteOff(Note note);

    void cleanupVoices();

    void setOctave(int octave);
    void setPitchModulation(float pitch);
    
    void addLFO();
    void addLFO(OscillatorLFO& lfo);
    void removeLFO();
    void setLFOFrequency(float freq);
    void setLFOAmplitude(float amplitude);

    void onChangeWaveType(WaveType type);
    void onChangeEnvelope(float a, float d, float s, float r);
    
private:
    
};

struct OscillatorPreset {
    WaveType type;
    int octave;
    float pitchModulationHz;
    float level;
    float attackTime;
    float decayTime;
    float sustainAmplitude;
    float releaseTime;
    bool isLFOAdded;
    float LFOFrequency;
    float LFOAmplitude;
};

struct SoundPreset {
    std::string name;
    std::vector<OscillatorPreset> oscillators;
    EffectsPreset effects;
};

NLOHMANN_JSON_SERIALIZE_ENUM(WaveType, {
        { WaveType::SINE, "Sine" },
        { WaveType::SAWTOOTH, "Sawtooth" },
        { WaveType::SQUARE, "Square" },
        { WaveType::TRIANGLE, "Triangle" },
        { WaveType::NOISE, "Noise" }
    })

NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(
        OscillatorPreset,
        type,
        octave,
        pitchModulationHz,
        level,
        attackTime,
        decayTime,
        sustainAmplitude,
        releaseTime,
        isLFOAdded,
        LFOFrequency,
        LFOAmplitude
    )

NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(SoundPreset, name, oscillators, effects)

#endif
