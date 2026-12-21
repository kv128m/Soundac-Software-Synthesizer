#include "Voice.h"
#include "Envelope.h"
#include "Oscillator.h"
#include <algorithm>
#include <cmath>
#include <cstdio>

Voice::Voice(Note note): note(note) {
    this->note = note;
    frequency = note.frequency;
    this->type = WaveType::SINE;
}

Voice::Voice(Note note, WaveType type): note(note) {
    this->note = note;
    frequency = note.frequency;
    this->type = type;
}

float Voice::updatePhase() {

    float lfoFreq = 0.0f; 

    if (lfo.isActive) {
        lfoFreq = lfo.updateOsc() * lfo.amplitude;
    }

    phase += clampFrequency(frequency + lfoFreq) * SAMPLE_DURATION;
    if (phase < 0.0f) {
        phase += 1.0f;
    }
    if (phase >= 1.0f) {
        phase -= 1.0f;
    }

    return Oscillator::generateWave(phase, type) * envelope.getNextSample();
}

void Voice::setOctave(int octave) {
    pitchTune = octave * Note::NOTES_PER_OCTAVE;
}

void Voice::setPitchModulation(float pitch) {
    pitchModulationHz = pitch;
}

void Voice::updateEnvelope(Envelope envelope) {
    this->envelope.attackTime = envelope.attackTime;
    this->envelope.decayTime = envelope.decayTime;
    this->envelope.sustainAmplitude = envelope.sustainAmplitude;
    this->envelope.releaseTime = envelope.releaseTime;
}

void Voice::release() {
    envelope.release(); 
}

void Voice::restart() {
    envelope.restart();
}

bool Voice::isDead() {
    return envelope.isComplete();
}

float Voice::clampFrequency(float freq) {
    float actual = (freq * pow(2, pitchTune / Note::NOTES_PER_OCTAVE)) + pitchModulationHz;
    return std::min(actual, SAMPLE_RATE / 2.0f);
}

