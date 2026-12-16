#include "Oscillator.h"
#include "OscillatorLFO.h"
#include "Voice.h"
#include "raylib.h"
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstdlib>

Oscillator::Oscillator() {
    this->type = WaveType::SINE;
}

Oscillator::Oscillator(float amplitude) {
    this->type = WaveType::SINE;
    this->amplitude = amplitude;

    for (int i = 0; i < NUM_VOICES; i++) {
        voices.push_back(Voice(Note(0)));
    } 
}

Oscillator::Oscillator(WaveType type) {
    this->type = type;
    for (int i = 0; i < NUM_VOICES; i++) {
        voices.push_back(Voice(Note(0)));
    }    
}

Oscillator::Oscillator(WaveType type, float amplitude) {
    this->type = type;
    setAmplitude(amplitude);

    for (int i = 0; i < NUM_VOICES; i++) {
        voices.push_back(Voice(Note(0)));
    }    
}

void Oscillator::setLevel(float dB) {
    dBLevel = dB;
    float clamped = std::clamp(dB, MIN_DECIBELS, MAX_DECIBELS);
    amplitude = powf(10.0f, clamped / 20.0f);
}

void Oscillator::setAmplitude(float value) {
    amplitude = value;
    float dB = 20.0f * std::log(value);
    dBLevel = dB;  
}

float Oscillator::generateWave(float phase, WaveType type) {

    switch (type) {
        case WaveType::SINE:
            return sinf(2.0f * PI * phase);
        case WaveType::SAWTOOTH:
            return (phase * 2.0f) - 1.0f;
        case WaveType::SQUARE:
            return (phase >= 0.5f) ? 1.0f : -1.0f;
        case WaveType::TRIANGLE:
            return (phase <= 0.5f) ? (phase - 0.25) * 4.0f : ((1.0f - phase) - 0.25f) * 4.0f;
        case WaveType::NOISE:
            return (rand() / (float)RAND_MAX) * 2.0f - 1.0f;
        default:
            return 0.0f;
    }
}

float Oscillator::updateOsc() {

    float sample = 0.0f;
    
    for (Voice& voice : voices) {
        if (voice.isActive) {
            sample += voice.updatePhase();
        }
    }

    return sample;

}

void Oscillator::noteOn(Note note) {

    Voice* freeVoice = nullptr;
    for (Voice& voice : voices) {
        if (!voice.isActive) {
            freeVoice = &voice;
            freeVoice->note = note;
            freeVoice->frequency = note.frequency;
            freeVoice->phase = 0.0f;
            freeVoice->isActive = true;
            freeVoice->restart();
            break;
        }
    }
}

void Oscillator::noteOff(Note note) {
    for (Voice& voice : voices) {
        if (voice.note == note && voice.isActive) {
            voice.release();
            voice.note = 0;
            voice.note.frequency = 0.0f;
            break;
        }
    }
}

void Oscillator::cleanupVoices() {
    for (Voice& voice : voices) {
        if (voice.isDead() && voice.isActive) {
            voice.isActive = false;
            voice.phase = 0.0f;
            break;
        }
    }
}

void Oscillator::setOctave(int octave) {
    this->octave = octave;
    for (Voice& voice : voices) {
        voice.setOctave(octave);
    }
}

void Oscillator::setPitchModulation(float pitch) {
    inputFrequency = pitch;
    for (Voice& voice : voices) {
        voice.setPitchModulation(pitch);
    }
}

void Oscillator::addLFO() {
    OscillatorLFO lfo(WaveType::SINE, 0.0f, 0.0f);
    this->lfo = lfo;
    this->lfo.isActive = true;
    for (Voice& voice : voices) {
        voice.lfo = this->lfo;
    }
    isLFOAdded = true;
}

void Oscillator::addLFO(OscillatorLFO& lfo) {
    this->lfo = lfo;
    this->lfo.isActive = true;
    for (Voice& voice : voices) {
        voice.lfo = this->lfo;
    }
    isLFOAdded = true;
}

void Oscillator::removeLFO() {
    this->lfo = OscillatorLFO();
    for (Voice& voice : voices) {
        voice.lfo = this->lfo;
    }
    isLFOAdded = false;
}

void Oscillator::setLFOFrequency(float freq) {
    lfo.frequency = freq;
    for (Voice& voice : voices) {
        voice.lfo.setFrequency(freq);
    }
}

void Oscillator::setLFOAmplitude(float amplitude) {
    lfo.amplitude = amplitude;
    for (Voice& voice : voices) {
        voice.lfo.amplitude = amplitude;
    }
}


void Oscillator::onChangeWaveType(WaveType type) {
    this->type = type;
    for (Voice& voice : voices) {
        voice.type = type;
    }
}

void Oscillator::onChangeEnvelope(float a, float d, float s, float r) {
    envelope = Envelope(a, d, s, r);

    for (Voice& voice : voices) {
        voice.updateEnvelope(envelope);
    }
}


