#ifndef EFFECTS_PRESET_H
#define EFFECTS_PRESET_H

#include "Distortion.h"
#include "Filter.h"
#include "nlohmann/json.hpp"

struct EffectsPreset {
    bool isDelayOn;
    float delayTime;
    float delayGain;
    bool isFilterOn;
    FilterType filterType;
    float filterCuttofHz;
    float filterQ;
    float isReverbOn;
    float reverbFeedback;
    float reverbDamp;   
    float reverbWetMix;
    bool isDistortionOn;
    float distortionDrive;
    float distortionThreshold;
    DistortionType distortionType;
};

NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(
        EffectsPreset,
        isDelayOn,
        delayTime,
        delayGain,
        isFilterOn,
        filterType,
        filterCuttofHz,
        filterQ,
        isReverbOn,
        reverbFeedback,
        reverbDamp,
        reverbWetMix,
        isDistortionOn,
        distortionDrive,
        distortionThreshold,
        distortionType
    )

#endif
