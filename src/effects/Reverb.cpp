#include "Reverb.h"
#include "raylib.h"
#include <algorithm>
#include <cmath>

Reverb::Reverb() {
    for (auto d : combDelays) 
        combBuffers.emplace_back(d);
    for (auto d : allpassDelays) 
        allpassBuffers.emplace_back(d);
}

float Reverb::process(float input) {

    float in = input;

    // Parallel comb filters
    float combOut;
    for (int i = 0; i < combBuffers.size(); ++i) {
        std::vector<float>& buf = combBuffers[i];
        int delay = combDelays[i];
        float& filterState = combFilterState[i];

        float y = buf[posComb[i]]; // delayed sample
        filterState = y * (1.0f - damp) + filterState * damp; // damping
        buf[posComb[i]] = in + filterState * feedback; // feedback write

        combOut += y;
        posComb[i] = (posComb[i] + 1) % delay;
    }

    // Normalize wet level
    combOut /= static_cast<float>(combBuffers.size());
    combOut *= 1.5f; // Restore energy after averaging

    // Series allpass filters for diffusion
    float apOut = combOut;
    for (int i = 0; i < allpassBuffers.size(); ++i) {
        std::vector<float>& buf = allpassBuffers[i];
        int delay = allpassDelays[i];
        float bufOut = buf[posAllpass[i]];

        // Allpass filter structure
        float x = apOut + (-0.5f) * bufOut;
        buf[posAllpass[i]] = x;
        apOut = bufOut + x * 0.5f;

        posAllpass[i] = (posAllpass[i] + 1) % delay;
    }

    // Equal-power dry/wet mixing
    wetMix = std::clamp(wetMix, 0.0f, 1.0f);
    float dryGain = std::cos(wetMix * static_cast<float>(PI / 2.0));
    float wetGain = std::sin(wetMix * static_cast<float>(PI / 2.0));
    float out = in * dryGain + apOut * wetGain;

    // Soft clip for safety (prevents runaway feedback)
    return std::tanh(out);
}

void Reverb::setParams(float feedback, float damping, float wet) {
    this->feedback = feedback;
    this->damp = damping;
    this->wetMix = wet;
}

void Reverb::incFeedback() {
    float newFeedback = std::clamp(feedback + 0.01f, 0.0f, 1.0f);
    feedback = newFeedback;
}

void Reverb::decFeedback() {
    float newFeedback = std::clamp(feedback - 0.01f, 0.0f, 1.0f);
    feedback = newFeedback;
}

void Reverb::incDamp() {
    float newDamp = std::clamp(damp + 0.01f, 0.0f, 1.0f);
    damp = newDamp;
}

void Reverb::decDamp() {
    float newDamp = std::clamp(damp - 0.01f, 0.0f, 1.0f);
    damp = newDamp;
}

void Reverb::incWetMix() {
    float newWetMix = std::clamp(wetMix + 0.01f, 0.0f, 1.0f);
    wetMix = newWetMix;
}

void Reverb::decWetMix() {
    float newWetMix = std::clamp(wetMix - 0.01f, 0.0f, 1.0f);
    wetMix = newWetMix;
}
