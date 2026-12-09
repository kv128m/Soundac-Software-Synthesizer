#ifndef DELAY_H
#define DELAY_H

#include "Effect.h"
#include <vector>

class Delay : public Effect {
public:

    float delayTime;
    float gain;

    Delay();
    Delay(float delayTime);

    float process(float input) override;
    void setDelay(float delay);
    void setGain(float gain);
    void incDelay();
    void decDelay();
    void incGain();
    void decGain();
    
private:
    std::vector<float> buffer;
    int writeIndex = 0;
};

#endif
