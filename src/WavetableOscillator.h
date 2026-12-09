#ifndef WAVETABLE_OSCILLATOR_H
#define WAVETABLE_OSCILLATOR_H

#include "Note.h"
#include "Voice.h"
#include "raylib.h"
#include <cmath>
#include <string>
#include <vector>

class WavetableVoice {
public:

    Note note;
    float index = 0.0f;
    float indexIncrement = 0.0f;
    bool isActive = false;

    std::vector<float> wavetable;

    WavetableVoice(Note note): note(note) {
        this->note = note;
    }

    float updatePhase() {
        float size = wavetable.size();
        index = std::fmod(index, (float)wavetable.size());
        float sample = interpolate();
        index += indexIncrement;
        return sample;
    }

    void setFrequency(float frequency, float tableLength) {
        indexIncrement = frequency * (tableLength / 44100);
    }


private:
    float interpolate() {
        float indexBase = std::floor(index);
        float indexFract = index - indexBase;
        float value1 = wavetable[indexBase];
        float value2 = wavetable[indexBase + 1];
        return value1 + ((value2 - value1) * indexFract);
    }
};

class WavetableOscillator {
public:

    float updateOsc() {

        float sample = 0.0f;
    
        for (WavetableVoice& voice : voices) {
            if (voice.isActive) {
                sample += voice.updatePhase();
            }
        }

        return sample;
    }

    bool loadWave(std::string path) {
        Wave wav = LoadWave(path.c_str());
        WaveFormat(&wav, 44100, 32, 1);
        printf("Wav loaded\n");
        printf("Sample rate: %d\n", wav.sampleRate);
        printf("Frame count: %d\n", wav.frameCount);
        printf("Channels: %d\n", wav.channels);
        printf("Sample size: %d\n", wav.sampleSize);

        generateTableFromWav(wav);

        return true;
    }

    std::vector<float>& getWavetable() { return wavetable; }

private:

    void generateTableFromWav(Wave wav) {
        float* samples = LoadWaveSamples(wav);
        for (int i = 0; i < /*wav.frameCount*/ tableLength; i++) {
            wavetable.push_back(samples[i]);
        }
        for (int i = 0; i < NUM_VOICES; i++) {
            WavetableVoice voice(Note(0));
            voice.wavetable = wavetable;
            voices.push_back(voice);
        } 
        UnloadWaveSamples(samples);

        voices[0].isActive = true;
        voices[0].setFrequency(220.0f, wavetable.size());
    }

    float tableLength = 4096;
    std::vector<float> wavetable;

    std::vector<WavetableVoice> voices; 

};

#endif
