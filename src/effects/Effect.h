#ifndef EFFECT_H
#define EFFECT_H

class Effect {
public: 
    bool isOn = false;
    virtual float process(float input) = 0;
};

#endif
