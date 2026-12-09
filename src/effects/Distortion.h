#ifndef DISTORTION_H
#define DISTORTION_H

#include "Effect.h"
#include "nlohmann/json.hpp"

enum class DistortionType {
    FOLDBACK,
    HARD_CLIP,
    SOFT_CLIP
};

class Distortion : public Effect {
public:

    Distortion();
 
    float process(float input) override;
    void setDistortion(float value);
    void setThreshold(float value);
    float getDistortion();
    float getThreshold();
    void setDistortionType(DistortionType type);
    DistortionType getDistoritonType();
    void incDistortion();
    void decDistortion();
    void incThreshold();
    void decThreshold();

private:
    float processFoldback(float input);
    float processSoftClip(float input);
    float processHardClip(float input);

    float drive;
    float threshold;
    DistortionType type;

};

NLOHMANN_JSON_SERIALIZE_ENUM(DistortionType, {
        { DistortionType::FOLDBACK, "Foldback" },
        { DistortionType::HARD_CLIP, "HardClip" },
        { DistortionType::SOFT_CLIP, "SoftClip" }
    })

#endif
