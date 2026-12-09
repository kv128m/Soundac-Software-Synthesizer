#include "Delay.h"
#include "../Oscillator.h"
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <vector>

Delay::Delay() {
    setDelay(0.4f);
    gain = 0.4f;
}

Delay::Delay(float delayTime) {
    setDelay(delayTime);
    gain = 0.4f;
}

float Delay::process(float input) {
    if (buffer.empty())
        return input;

    int delaySamples = (int)std::round((delayTime * SAMPLE_RATE)) + 1;
    int readIndex = writeIndex - delaySamples;
    if (readIndex < 0) {
        readIndex += buffer.size();
    }

    float delayedSample = buffer[readIndex];

    buffer[writeIndex] = input;
    writeIndex = (writeIndex + 1) % buffer.size();
    
    return delayedSample * gain;
}

void Delay::setDelay(float delay) {
    if (delay < 0.0f) {
        return;
    }

    delayTime = delay;
    int newDelaySamples = (int)std::round((delayTime * SAMPLE_RATE)) + 1;

    if (buffer.size() != newDelaySamples) {
        buffer.resize(newDelaySamples, 0.0f);
        writeIndex = 0;
    }
}

void Delay::setGain(float gain) {
    this->gain = gain;
}

void Delay::incDelay() {
    float newDelayTime = std::clamp(delayTime + 0.01f, 0.0f, 2.0f);
    setDelay(newDelayTime);
}

void Delay::decDelay() {
    float newDelayTime = std::clamp(delayTime - 0.01f, 0.0f, 2.0f);
    setDelay(newDelayTime);
}

void Delay::incGain() {
    float newGain = std::clamp(gain + 0.01f, 0.0f, 1.0f);
    setGain(newGain);
}

void Delay::decGain() {
    float newGain = std::clamp(gain - 0.01f, 0.0f, 1.0f);
    setGain(newGain);
}

