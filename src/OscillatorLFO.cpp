#include "OscillatorLFO.h"
#include "Oscillator.h"

OscillatorLFO::OscillatorLFO() {

}

OscillatorLFO::OscillatorLFO(float amplitude, float frequency) {
    this->amplitude = amplitude;
    this->frequency = frequency;
    type = WaveType::SINE;
}

OscillatorLFO::OscillatorLFO(WaveType type, float amplitude, float frequency) {
    this->amplitude = amplitude;
    this->frequency = frequency;
    this->type = type;
}

void OscillatorLFO::setFrequency(float frequency) {
    this->frequency = frequency;
}

float OscillatorLFO::updateOsc() {
    phase += clampFrequency(frequency) * SAMPLE_DURATION;
    if (phase < 0.0f) {
        phase += 1.0f;
    }
    if (phase >= 1.0f) {
        phase -= 1.0f;
    }

    return Oscillator::generateWave(phase, type);

}

float OscillatorLFO::clampFrequency(float freq) {
    return std::min(freq, SAMPLE_RATE / 2.0f);
}

