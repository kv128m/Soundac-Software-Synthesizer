#include "Envelope.h"
#include "Oscillator.h"

Envelope::Envelope() {
    attackTime = 0.0f;
    decayTime = 0.0f;
    sustainAmplitude = 1.0f;
    releaseTime = 0.0f;
}

Envelope::Envelope(float a, float d, float s, float r) {
    attackTime = a;
    decayTime = d;
    sustainAmplitude = s;
    releaseTime = r;
}

float Envelope::getNextSample() {
    float sample = advance();
    if (!hasBeenReleased) {
        lastValueBeforeRelease = sample;
    }
    return sample;
}

float Envelope::advance() {

    timeSinceStart += SAMPLE_DURATION;

    if (hasBeenReleased) {
        if (timeSinceStart < releaseTime) {
            return lastValueBeforeRelease * (1.0f - timeSinceStart / releaseTime);
        } else {
            return 0.0f;
        }
    }

    if (timeSinceStart < attackTime) {
        return timeSinceStart / attackTime;
    }

    if (timeSinceStart < attackTime + decayTime) {
        float timeSinceDecayStarted = timeSinceStart - attackTime;
        return 1.0f - (1.0f - sustainAmplitude) * timeSinceDecayStarted / decayTime;
    }

    return sustainAmplitude;
}

void Envelope::restart() {
    timeSinceStart = 0.0f;
    hasBeenReleased = false;
    isCompleted = false;
}
    
void Envelope::release() {
    if (!hasBeenReleased) {
        timeSinceStart = 0.0f;
        hasBeenReleased = true;
    }
}

bool Envelope::isComplete() {
    if (hasBeenReleased) {
        isCompleted = timeSinceStart >= releaseTime;
        return isCompleted;
    }
    
    return isCompleted;
}

