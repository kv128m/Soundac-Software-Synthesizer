#ifndef LFO_H
#define LFO_H

enum class WaveType;

class OscillatorLFO {
public:
    float phase = 0.0f;
    float amplitude = 0.0f;
    float frequency = 0.0f;
    bool isActive = false;

    float inputFrequency = 0.0f;

    WaveType type;

    OscillatorLFO();
    OscillatorLFO(float amplitude, float frequency);
    OscillatorLFO(WaveType type, float amplitude, float frequency);

    void setFrequency(float frequency);

    float updateOsc();
private:
    float clampFrequency(float freq);
};

#endif
