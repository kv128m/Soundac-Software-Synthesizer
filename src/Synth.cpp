#include "Synth.h"
#include "EffectsPreset.h"
#include "Filter.h"
#include "Oscillator.h"
#include "nlohmann/json.hpp"
#include "raylib.h"
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <fstream>
#include <vector>
#include "Delay.h"

Synth::Synth() {
    //midi.openPort();
    midi.initChannelMapping();
}

Synth::~Synth() {
    midi.closePort();
    if (delay != nullptr) {
        delete delay;
    }
    if (filter != nullptr) {
        delete filter;
    }
    if (reverb != nullptr) {
        delete reverb;
    }
    if (distortion != nullptr) {
        delete distortion;
    }
}

void Synth::addOscillator() {
    addOscillator(Oscillator(WaveType::SINE, 1.0f));
}

void Synth::addOscillator(Oscillator osc) {
    oscillators.push_back(osc);
}

void Synth::removeOscillator(int oscIndex) {
    int index = 0;
    for (auto it = oscillators.begin(); it < oscillators.end(); it++) {
        if (index != 0) {
            if (index == oscIndex) {
                oscillators.erase(it);
            }
        }
        index++;
    }
}

void Synth::processSignal() {

    std::set<Note> pressedNotes = midi.getPressedNotes(this);

    for (int s = 0; s < STREAM_BUFFER_SIZE; s++) {

        float outputSignal = 0.0f;

        for (int i = 0; i < oscillators.size(); i++) {
            Oscillator& osc = oscillators[i];
            outputSignal += osc.updateOsc() * osc.amplitude;
        }

        //outputSignal += tableOsc.updateOsc();

        float output = processEffects(outputSignal);

        signal[s] = std::clamp( output * masterVolume, -4.0f, 4.0f);

    }

    calculateRMS();
}

void Synth::drawSignal() {

    printf("dB: %.6f\n", 20.0f * std::log(4.0f));

    int zeroCrossingIndex = 0;

    for (int i = 1; i < STREAM_BUFFER_SIZE; i++) {
        if (signal[i] >= 0.0f && signal[i - 1] < 0.0f) {
            zeroCrossingIndex = i;
            break;
        }
    }

    Vector2 signalPoints[STREAM_BUFFER_SIZE];

    for (int i = 0; i < STREAM_BUFFER_SIZE; i++) {

        int signalIndex = (i + zeroCrossingIndex) % STREAM_BUFFER_SIZE;
        signalPoints[i].x = (float)i;
        signalPoints[i].y = (SIGNAL_DISPLAY_HEIGHT / 2.0f) + (int)(signal[signalIndex] * 100);

    }
    DrawLine(
            0, 
            (SIGNAL_DISPLAY_HEIGHT / 2), 
            SIGNAL_DISPLAY_WIDTH, 
            (SIGNAL_DISPLAY_HEIGHT / 2), 
            WHITE);
    DrawLineStrip(signalPoints, STREAM_BUFFER_SIZE - zeroCrossingIndex, YELLOW);
}

void Synth::loadPresets() {
    std::ifstream file("synth_presets.json");
    if (!file.is_open()) {
        printf("File not found");
        return;
    }

    nlohmann::json j;
    try {
        file >> j;
    } catch (...) {
        printf("Reading from json failed");
        return;
    }

    std::vector<SoundPreset> loadedPresets;

    try {
        loadedPresets = j;
    } catch (...) {
        printf("Loading from json failed");
        return;
    }

    presets = loadedPresets;
}

void Synth::selectPreset(std::string name) {
    presetName = name;
    oscillators.clear();

    if (name == "New preset") {
        onNewPreset();
        return;
    }

    for (int i = 0; i < presets.size(); i++) {
        if (presets[i].name == name) {
            std::vector<OscillatorPreset> oscPresets = presets[i].oscillators;

            for (OscillatorPreset& osc : oscPresets) {

                Oscillator newOsc = Oscillator(osc.type, osc.level);
                newOsc.setOctave(osc.octave);
                newOsc.setPitchModulation(osc.pitchModulationHz);

                if (osc.isLFOAdded) {
                    newOsc.addLFO();
                    newOsc.setLFOFrequency(osc.LFOFrequency);
                    newOsc.setLFOAmplitude(osc.LFOAmplitude);
                }

                newOsc.onChangeWaveType(osc.type);
                newOsc.onChangeEnvelope(
                        osc.attackTime, 
                        osc.decayTime, 
                        osc.sustainAmplitude, 
                        osc.releaseTime
                    );

                addOscillator(newOsc);
            }

            EffectsPreset effects = presets[i].effects;

            delay->isOn = effects.isDelayOn;
            delay->delayTime = effects.delayTime;
            delay->gain = effects.delayGain;
            filter->isOn = effects.isFilterOn;
            filter->type = effects.filterType;
            filter->cuttofHz = effects.filterCuttofHz;
            filter->Q = effects.filterQ;
            reverb->isOn = effects.isReverbOn;
            reverb->feedback = effects.reverbFeedback;
            reverb->damp = effects.reverbDamp;
            reverb->wetMix = effects.reverbWetMix;
            distortion->isOn = effects.isDistortionOn;

            delay->setDelay(effects.delayTime);
            filter->setFilterType(effects.filterType);
            filter->setCuttoff(effects.filterCuttofHz);
            filter->setPeaking(effects.filterQ);
            distortion->setDistortion(effects.distortionDrive);
            distortion->setThreshold(effects.distortionThreshold);
            distortion->setDistortionType(effects.distortionType);
        }
    }
}

void Synth::savePreset(std::string name) {

    std::vector<OscillatorPreset> oscillatorPresets;

    for (Oscillator& osc : oscillators) {
        OscillatorPreset preset;
        preset.type = osc.type;
        preset.octave = osc.octave;
        preset.pitchModulationHz = osc.inputFrequency;
        preset.level = osc.amplitude;
        preset.attackTime = osc.envelope.attackTime;
        preset.decayTime = osc.envelope.decayTime;
        preset.sustainAmplitude = osc.envelope.sustainAmplitude;
        preset.releaseTime = osc.envelope.releaseTime;
        preset.isLFOAdded = osc.isLFOAdded;
        preset.LFOFrequency = osc.lfo.frequency;
        preset.LFOAmplitude = osc.lfo.amplitude;

        oscillatorPresets.push_back(preset);
    }

    EffectsPreset effects;
    effects.isDelayOn = delay->isOn;
    effects.delayTime = delay->delayTime;
    effects.delayGain = delay->gain;
    effects.isFilterOn = filter->isOn;
    effects.filterType = filter->type;
    effects.filterCuttofHz = filter->cuttofHz;
    effects.filterQ = filter->Q;
    effects.isReverbOn = reverb->isOn;
    effects.reverbFeedback = reverb->feedback;
    effects.reverbDamp = reverb->damp;
    effects.reverbWetMix = reverb->wetMix;
    effects.isDistortionOn = distortion->isOn;
    effects.distortionDrive = distortion->getDistortion();
    effects.distortionThreshold = distortion->getThreshold();
    effects.distortionType = distortion->getDistoritonType();

    SoundPreset presetToSave;
    presetToSave.name = name;
    presetToSave.oscillators = oscillatorPresets;
    presetToSave.effects = effects;

    presets.push_back(presetToSave);

    nlohmann::json j = presets;

    std::ofstream file("synth_presets.json");
    if (!file.is_open()) {
        printf("File not found");
        return;
    }

    file << j.dump(4);
    file.close();

    // save notify popup
}

void Synth::onNewPreset() {

    initDefaultOscillators();

    if (delay != nullptr) {
        delete delay;
    }
    if (filter != nullptr) {
        delete filter;
    }
    if (reverb != nullptr) {
        delete reverb;
    }
    if (distortion != nullptr) {
        delete distortion;
    }

    initEffects();
}

float Synth::processEffects(float input) {
    
    float output = input;

    if (delay->isOn) {
        output += delay->process(output);
    }
    if (filter->isOn) {
        output = filter->process(output);
    }
    if (distortion->isOn) {
        output = distortion->process(output);
    }
    if (reverb->isOn) {
        output = reverb->process(output);
    }

    return output;
}

void Synth::initEffects() {
    delay = new Delay();
    filter = new Filter();
    reverb = new Reverb();
    distortion = new Distortion();
}

void Synth::initDefaultOscillators() {
    addOscillator(Oscillator(WaveType::SINE, 0.9f));
    addOscillator(Oscillator(WaveType::SINE, 0.1f));
}

void Synth::channelAction(int channel, int action) {
    
    ChannelActionType type = midi.getActionForChannel(channel);
    
    switch (type) {

        case ChannelActionType::DELAY_TIME:
            switch (action) {
                case 0:
                    delay->incDelay();
                    break;
                case 1:
                    delay->decDelay();
                    break;
                default:
                    break;
            }
            break;

        case ChannelActionType::DELAY_GAIN:
            switch (action) {
                case 0:
                    delay->incGain();
                    break;
                case 1:
                    delay->decGain();
                    break;
                default:
                    break;
            }
            break;

        case ChannelActionType::FILTER_CUTTOF:
            switch (action) {
                case 0:
                    filter->incCuttof();
                    break;
                case 1:
                    filter->decCuttof();
                    break;
                default:
                    break;
            }
            break;

        case ChannelActionType::FILTER_PEAKING:
            switch (action) {
                case 0:
                    filter->incPeaking();
                    break;
                case 1:
                    filter->decPeaking();
                    break;
                default:
                    break;
            }
            break;

        case ChannelActionType::REVERB_FEEDBACK:
            switch (action) {
                case 0:
                    reverb->incFeedback();
                    break;
                case 1:
                    reverb->decFeedback();
                    break;
                default:
                    break;
            }
            break;

        case ChannelActionType::REVERB_DAMP:
            switch (action) {
                case 0:
                    reverb->incDamp();
                    break;
                case 1:
                    reverb->decDamp();
                    break;
                default:
                    break;
            }
            break;
        case ChannelActionType::REVERB_DRY_WET:
            switch (action) {
                case 0:
                    reverb->incWetMix();
                    break;
                case 1:
                    reverb->decWetMix();
                    break;
                default:
                    break;
            }
            break;

        case ChannelActionType::DISTORTION_DRIVE:
            switch (action) {
                case 0:
                    distortion->incDistortion();
                    break;
                case 1:
                    distortion->decDistortion();
                    break;
                default:
                    break;
            }
            break;

        case ChannelActionType::DISTORTION_THRESHOLD:
            switch (action) {
                case 0:
                    distortion->incThreshold();
                    break;
                case 1:
                    distortion->decThreshold();
                    break;
                default:
                    break;
            }
            break;


        default:
            break;
    }
}

void Synth::setModulation(int modulation) {
   printf("Modulation: %d\n", modulation); 
}

void Synth::setPitchModulation(int pitch1, int pitch2) {

    static auto scale = [&](float minFrom, float maxFrom, float minTo, float maxTo, float value) {
        return (maxTo - minTo) * ((value - minFrom) / (maxFrom - minFrom)) + minTo;
    };

    int pitchValue = pitch2 * 128 + pitch1;

    if (pitchValue >= 0 && pitchValue < 8192) {
        float pitchScaled = scale(0.0f, 8192.0f, -220.0f, 0.0f, (float)pitchValue);
        for (Oscillator& osc : oscillators) {
            osc.setPitchModulation(pitchScaled);
        }
    } else if (pitchValue > 8192 && pitchValue <= 16383) {
        float pitchScaled = scale(8192.0f, 16383.0f, 0.0f, 220.0f, (float)pitchValue);
        for (Oscillator& osc : oscillators) {
            osc.setPitchModulation(pitchScaled);
        }
    } else if (pitchValue == 8192) {
        for (Oscillator& osc : oscillators) {
            osc.setPitchModulation(0.0f);
        }
    }
}

void Synth::setMasterVolume(float volume) {
    masterVolume = std::clamp(volume, 0.0f, 1.0f);
}

void Synth::calculateRMS() {
    
    float rms = 0.0f;

    for (int i = 0; i < STREAM_BUFFER_SIZE; i++) {
        rms += signal[i] * signal[i];
    }

    rms /= STREAM_BUFFER_SIZE;
    rms = std::sqrt(rms);

    avgRms.setValue(rms);
}
