#include "Filter.h"
#include "../Oscillator.h"
#include "raylib.h"
#include <algorithm>
#include <cstdio>

Filter::Filter() {
    this->type = FilterType::LOW_PASS;
    cuttofHz = 10000.0f;
    Q = Filter::DEFAULT_Q;
    apply();
}

Filter::Filter(float cuttofHz, float Q) {
    this->cuttofHz = cuttofHz;
    this->Q = Q;
    apply();
}

Filter::Filter(FilterType type) {
    this->type = type;
    cuttofHz = 10000.0f;
    Q = Filter::DEFAULT_Q;
    apply();
}

float Filter::process(float input) {
    return step(input);
}

void Filter::setFilterType(FilterType filterType) {
    type = filterType;
    apply();
} 

void Filter::setCuttoff(float hz) {
    cuttofHz = std::clamp(hz, MIN_CUTTOF_HZ, MAX_CUTTOF_HZ);
    apply();
}

void Filter::setPeaking(float value) {
    Q = std::clamp(value, MIN_Q, MAX_Q);
    apply();
}

void Filter::incCuttof() {
    float newCuttof = cuttofHz + 100.0f;
    setCuttoff(newCuttof);
}

void Filter::decCuttof() {
    float newCuttof = cuttofHz - 100.0f;
    setCuttoff(newCuttof);
}
void Filter::incPeaking() {
    float newPeaking = Q + 0.01f;
    setPeaking(newPeaking);
}

void Filter::decPeaking() {
    float newPeaking = Q - 0.01f;
    setPeaking(newPeaking);
}

float Filter::step(float x) {

    float y = b0 * x + b1 * x1 + b2 * x2 - a1 * y1 - a2 * y2;

    y2 = y1;
    y1 = y;
    x2 = x1;
    x1 = x;

    return y;
}

void Filter::setCoefficients(float b0, float b1, float b2, float a1, float a2) {
    this->b0 = b0;
    this->b1 = b1;
    this->b2 = b2;
    this->a1 = a1;
    this->a2 = a2;
}

void Filter::apply() {

    float cutoffHzClamped = std::clamp(cuttofHz, MIN_CUTTOF_HZ, MAX_CUTTOF_HZ);
    float omega0 = 2.0f * PI * cutoffHzClamped / SAMPLE_RATE;
    float clampedQ = std::clamp(Q + QModulation, MIN_Q, MAX_Q);
    float alpha = std::sin(omega0) / (2.0f * clampedQ);
    float cosOmega0 = std::cos(omega0);

    float b0 = 0.0f; 
    float b1 = 0.0f; 
    float b2 = 0.0f;    
    float a0 = 0.0f;
    float a1 = 0.0f;
    float a2 = 0.0f;

    switch (type) {
        case FilterType::LOW_PASS:
            b0 = (1.0f - cosOmega0) / 2.0f;
            b1 = 1.0f - cosOmega0;
            b2 = (1.0f - cosOmega0) / 2.0f;
            a0 = 1.0f + alpha;
            a1 = -2.0f * cosOmega0;
            a2 = 1.0f - alpha;
            break;
        case FilterType::HIGH_PASS:
            b0 = (1.0f + cosOmega0) / 2.0f;
            b1 = -1.0f - cosOmega0;
            b2 = (1.0f + cosOmega0) / 2.0f;
            a0 = 1.0f + alpha;
            a1 = -2.0f * cosOmega0;
            a2 = 1.0f - alpha;
            break;
        default:
            break;
    }

    b0 /= a0;
    b1 /= a0;
    b2 /= a0;
    a1 /= a0;
    a2 /= a0;

    setCoefficients(b0, b1, b2, a1, a2);

}


