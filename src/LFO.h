#ifndef LFO_H
#define LFO_H

enum class WaveType;

class LFO {
public:
    float phase = 0.0f;
    float amplitude = 0.0f;
    float frequency = 0.0f;
    bool isActive = false;

    WaveType type;

    LFO();
    LFO(float amplitude, float frequency);
    LFO(WaveType type, float amplitude, float frequency);

    void setFrequency(float frequency);

    float updateOsc();
private:
    float clampFrequency(float freq);
};

#endif
