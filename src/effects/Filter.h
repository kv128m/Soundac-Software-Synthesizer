#ifndef FILTER_H
#define FILTER_H

#include "nlohmann/json.hpp"
#include <cmath>

enum class FilterType {
    LOW_PASS,
    HIGH_PASS
};

class Filter {
public:

    bool isOn = false;

    static constexpr float MIN_CUTTOF_HZ = 5.0f;
    static constexpr float MAX_CUTTOF_HZ = 20000.0f;
    static constexpr float MIN_Q = 0.1f;
    static constexpr float MAX_Q = 5.0f;
    const float DEFAULT_Q = sqrtf(2.0f) / 2.0f;

    FilterType type;

    float cuttofHz;
    float Q;
    float QModulation = 0.0f;

    Filter();
    Filter(float cuttofHz, float Q);
    Filter(FilterType type);

    float process(float input);
    void setFilterType(FilterType filterType);
    void setCuttoff(float hz);
    void setPeaking(float value);
    void incCuttof();
    void decCuttof();
    void incPeaking();
    void decPeaking();

private:

    float step(float x);
    void setCoefficients(float b0, float b1, float b2, float a1, float a2);
    void apply();

    float b0 = 1.0f;
    float b1 = 1.0f;
    float b2 = 1.0f;
    float a1 = 1.0f;
    float a2 = 1.0f;

    float y1 = 0.0f;
    float y2 = 0.0f;
    float x1 = 0.0f;
    float x2 = 0.0f;

};

NLOHMANN_JSON_SERIALIZE_ENUM(FilterType, {
        { FilterType::LOW_PASS, "LowPass" },
        { FilterType::HIGH_PASS, "HighPass" }
    })

#endif
