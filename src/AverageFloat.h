#ifndef AVERAGE_FLOAT_H
#define AVERAGE_FLOAT_H

class AverageFloat {
public:

    AverageFloat() {
        for (int i = 0; i < NUM_SAMPLES; i++) {
            samples[i] = 0.0f;
        }
     }

    void setValue(float value) {
        samples[index] = value;
        index = (index + 1) % NUM_SAMPLES;
    }

    float getValue() {

        for (int i = 0; i < NUM_SAMPLES; i++) {
            value += samples[i];
        }

        value /= NUM_SAMPLES;
        return value;
    }

private:
    static const int NUM_SAMPLES = 12;
    int index = 0;
    float samples[NUM_SAMPLES];
    float value = 0.0f;
};

#endif
