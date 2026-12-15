#ifndef UI_H
#define UI_H

#include <raylib.h>
#include <vector>
#include "Delay.h"
#include "Distortion.h"
#include "Filter.h"
#include "Oscillator.h"
#include "Reverb.h"
#include "src/raylib.h"
#include "Synth.h"

#define UI_DISPLAY_WIDTH 600
#define UI_DISPLAY_HEIGHT 900

#define EFFECTS_DISPLAY_WIDTH (SIGNAL_DISPLAY_WIDTH + UI_DISPLAY_WIDTH)
#define EFFECTS_DISPLAY_HEIGHT 300

#define SECONDARY_SETTINGS_WIDTH 300 

#define BUTTON_PADDING 40

void VerticalSpacer();
void HorizontalSpacer();

std::string WaveTypeToName(WaveType type);

void RenderSignalDisplay(RenderTexture2D texture, Synth* synth);

void OscillatorControls(float* inputFrequency, float* amplitude, WaveType& wave, int oscIndex);

void RenderOscillatorTweaker(std::vector<Oscillator>& oscillators, Synth* synth);

void RenderOscillators(std::vector<Oscillator>& osclillators, Synth* synth);

void EnvelopeControls(Oscillator& osc, int oscIndex);

void DeviceDisconnectedPopup(bool hasBeenDisconnected);

void PresetLoader(Synth* synth);

void DelayControls(Delay* delay);
void FilterControls(Filter* filter);
void ReverbControls(Reverb* reverb);
void DistortionControls(Distortion* distortion);

void RenderEffects(Synth* synth);

void MasterVolumeKnob(Synth* synth);

void RenderSecondarySettings(RenderTexture2D wavTexture, Synth* synth);

void DrawRMS(float rms);

void DrawAudioFrameTime(float time);

#endif
