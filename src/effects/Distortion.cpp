#include "Distortion.h"
#include <algorithm>
#include <cassert>
#include <cmath>

Distortion::Distortion() {
    setDistortion(0.80f);
    setThreshold(0.60f);
    setDistortionType(DistortionType::FOLDBACK);
}

float Distortion::process(float input) {

    switch (type) {

        case DistortionType::FOLDBACK:
            return processFoldback(input);
        case DistortionType::HARD_CLIP:
            return processHardClip(input);
        case DistortionType::SOFT_CLIP:
            return processSoftClip(input);
        default:
            return input;
    }

}

void Distortion::setDistortion(float value) {
    if (value <= 0.0f)
        return;
    drive = value;
}

void Distortion::setThreshold(float value) {
    if (value <= 0.0f)
        return;
    if (type == DistortionType::HARD_CLIP && value > 1.0f)
        return;
    threshold = value;
}

float Distortion::getDistortion() {
    return drive;
}

float Distortion::getThreshold() {
    return threshold;
}

void Distortion::setDistortionType(DistortionType type) {
    this->type = type;
}

DistortionType Distortion::getDistoritonType() {
    return type;
}

void Distortion::incDistortion() {
    float newDrive = std::clamp(drive + 0.01f, 0.1f, 1.0f);
    setDistortion(newDrive);
}

void Distortion::decDistortion() {
    float newDrive = std::clamp(drive - 0.01f, 0.1f, 1.0f);
    setDistortion(newDrive);
}

void Distortion::incThreshold() {
    float newThreshold = std::clamp(threshold + 0.01f, 0.1f, 1.0f);
    setThreshold(newThreshold);
}

void Distortion::decThreshold() {
    float newThreshold = std::clamp(threshold - 0.01f, 0.1f, 1.0f);
    setThreshold(newThreshold);
}

float Distortion::processFoldback(float input) {

    float sample = drive * input;
 
    // Fold the signal until it falls within [-threshold, +threshold]
    while (sample > threshold || sample < -threshold)
    {
        if (sample > threshold)
            sample = 2.0f * threshold - sample;
 
        if (sample < -threshold)
            sample = -2.0f * threshold - sample;
    }
 
    return sample;
}

float Distortion::processSoftClip(float input) {
    return std::tanh(drive * input);
}

float Distortion::processHardClip(float input) {
    const float driven = drive * input;
    return std::clamp(driven, -threshold, threshold);
}

