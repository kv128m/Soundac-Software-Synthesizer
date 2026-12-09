#ifndef REVERB_H
#define REVERB_H

#include "Effect.h"
#include <vector>

class Reverb : public Effect {
public:

    float feedback = 0.8f; // 0.5–0.9 typical
    float damp = 0.2f; // 0–1 lowpass factor inside combs
    float wetMix = 0.3f; // 0–1 dry/wet

    Reverb();

    float process(float input) override;
    void setParams(float feedback, float damping, float wet);
    void incFeedback();
    void decFeedback();
    void incDamp();
    void decDamp();
    void incWetMix();
    void decWetMix();

private:
    std::vector<int> combDelays{1116, 1188, 1277, 1356}; // Choose reasonable delay lengths (prime numbers help)
    std::vector<int> allpassDelays{225, 556};
    std::vector<float> combFilterState{4};

    std::vector<std::vector<float>> combBuffers;
    std::vector<std::vector<float>> allpassBuffers;
    std::vector<int> posComb = {0, 0, 0, 0};
    std::vector<int> posAllpass = {0, 0};
};

#endif
