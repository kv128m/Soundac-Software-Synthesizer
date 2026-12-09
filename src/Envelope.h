#ifndef ENVELOPE_H
#define ENVELOPE_H

class Envelope {
public:
    float attackTime;
    float decayTime;
    float sustainAmplitude;
    float releaseTime;

    float timeSinceStart = 0.0f;
    bool hasBeenReleased = false;
    float lastValueBeforeRelease = 0.0f;

    bool isCompleted = false;

    Envelope();
    Envelope(float a, float d, float s, float r);
    
    float getNextSample();
    float advance();

    void restart();
    void release();
    bool isComplete();

};

#endif
