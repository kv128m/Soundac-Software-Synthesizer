#include "LFO.h"
#include "Oscillator.h"
#include <cstdio>

LFO::LFO() {

}

LFO::LFO(float amplitude, float frequency) {
    this->amplitude = amplitude;
    this->frequency = frequency;
    type = WaveType::SINE;
}

LFO::LFO(WaveType type, float amplitude, float frequency) {
    this->amplitude = amplitude;
    this->frequency = frequency;
    this->type = type;
}

void LFO::setFrequency(float frequency) {
    this->frequency = frequency;
    if (frequency == 0.0f) {
        phase = 0.0f;
    }
}

float LFO::updateOsc() {
    phase += clampFrequency(frequency) * SAMPLE_DURATION;
    if (phase < 0.0f) {
        phase += 1.0f;
    }
    if (phase >= 1.0f) {
        phase -= 1.0f;
    }

    return Oscillator::generateWave(phase, type);

}

float LFO::clampFrequency(float freq) {
    return std::min(freq, SAMPLE_RATE / 2.0f);
}

