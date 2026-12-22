#include "Ui.h"
#include "Distortion.h"
#include "Filter.h"
#include "ImGuiFileDialog.h"
#include "Oscillator.h"
#include "Synth.h"
#include "external/imgui-knobs.h"
#include "imgui.h"
#include "raylib.h"
#include "rlImGui.h"
#include <cmath>
#include <cstdio>
#include <vector>

void VerticalSpacer() {
    ImGui::Dummy(ImVec2(0.0f, 12.0f));
}

void HorizontalSpacer() {
    ImGui::Dummy(ImVec2(12.0f, 0.0f));
}

std::string WaveTypeToName(WaveType type) {
    switch (type) {
        case WaveType::SINE:
            return "Sine";
        case WaveType::SAWTOOTH:
            return "Sawtooth";
        case WaveType::SQUARE:
                return "Square";
        case WaveType::TRIANGLE:
                return "Triangle";
        case WaveType::NOISE:
                return "Noise";
        default:
            return "";
    }
}

void RenderSignalDisplay(RenderTexture2D texture, Synth* synth) {

    ImGui::SetNextWindowPos(ImVec2(0, 0), ImGuiCond_Always);
    ImGui::SetNextWindowSize(ImVec2(SIGNAL_DISPLAY_WIDTH, SIGNAL_DISPLAY_HEIGHT));

    ImGui::Begin(
            "Oscilloscope",
            NULL, 
            ImGuiWindowFlags_NoResize
            | ImGuiWindowFlags_NoCollapse
            | ImGuiWindowFlags_NoScrollbar
            | ImGuiWindowFlags_NoScrollWithMouse
            );

    BeginTextureMode(texture);

            ClearBackground(BLACK);

            synth->drawSignal();
            DrawRMS(synth->avgRms.getValue());
            DrawAudioFrameTime(synth->audioFrameTime.getValue());

        rlImGuiImageRenderTexture(&texture);
        EndTextureMode();

    rlImGuiImageRenderTexture(&texture);

    ImGui::End();
}

void OscillatorControls(Oscillator& osc, int oscIndex, Synth* synth) {
    ImGui::Text("Oscillator %d", oscIndex);
    if (oscIndex != 0) {
        ImGui::SameLine();
        if (ImGui::Button(TextFormat("X##OSC%d", oscIndex))) {
            synth->removeOscillator(oscIndex);
        }
    }
    VerticalSpacer();

    ImGui::PushID(TextFormat("FrequencyKnob##%d", oscIndex));
    if (ImGuiKnobs::Knob(
                "Detune",
                &osc.inputFrequency,
                -220.0f,
                220.0f, 
                0.0f, 
                "%.0f Hz", 
                ImGuiKnobVariant_Wiper
                )
    ) {
        osc.setPitchModulation(osc.inputFrequency);
    }
    ImGui::PopID();

    ImGui::SameLine();
    ImGui::PushID(TextFormat("AmplitudeKnob##%d", oscIndex));
    if (ImGuiKnobs::Knob(
                "Level",
                &osc.dBLevel,
                MIN_DECIBELS,
                MAX_DECIBELS, 
                0.0f, 
                "%.0f dB", 
                ImGuiKnobVariant_Wiper
                )
    ) {
        osc.setLevel(osc.dBLevel);
    }
    ImGui::PopID();

    if (oscIndex == 0) {
        for (int i = 0; i < 10; i++) {
            ImGui::SameLine();
            HorizontalSpacer();
        }
        ImGui::SameLine();
    
        MasterVolumeKnob(synth);
    }
    
    if (ImGui::SliderInt(TextFormat("Octave##%d", oscIndex), &osc.octave, -6, 6)) {
        osc.setOctave(osc.octave);
    }

    if (ImGui::BeginCombo(TextFormat("Wave##%d", oscIndex), WaveTypeToName(osc.type).c_str())) {
        for (int i = 0; i < Oscillator::numWaveTypes; i++) {
            bool isSelected = (int)osc.type == i;
            if (ImGui::Selectable(WaveTypeToName((WaveType)i).c_str(), isSelected)) {
                osc.onChangeWaveType((WaveType)i);
            } 
            if (isSelected) {
                ImGui::SetItemDefaultFocus();
            }
        }
        ImGui::EndCombo();
    }
}

void RenderOscillatorTweaker(std::vector<Oscillator>& oscillators, Synth* synth) {

    PresetLoader(synth);

    for (int i = 0; i < oscillators.size(); i++) {
        Oscillator& osc = oscillators[i];

        OscillatorControls(osc, i, synth);
        EnvelopeControls(osc, i);

        VerticalSpacer();

        if (!osc.isLFOAdded) {
            if (ImGui::Button(TextFormat("Add LFO##%d", i))) {
                osc.addLFO();
            }
        } else {
            ImGui::Text("LFO %d", i);
            ImGui::SameLine();
            if (ImGui::Button(TextFormat("X##LFO%d", i))) {
                osc.removeLFO();
            }

            if (ImGui::SliderFloat(
                        TextFormat("Frequency##LFO%d", i),
                        &osc.lfo.frequency,
                        0.0f,
                        60.0f,
                        "%.f Hz"
                        )
            ) {
                osc.setLFOFrequency(osc.lfo.frequency);
            }
            if (ImGui::SliderFloat(
                    TextFormat("Amplitude##LFO%d", i),
                    &osc.lfo.amplitude, 
                    0.0f, 
                    50.0f,
                    "%.2f"
                    )
            ) {
                osc.setLFOAmplitude(osc.lfo.amplitude);
            }
        }

        VerticalSpacer();
        ImGui::Separator();
        VerticalSpacer();
    }

    ImVec2 buttonWidth = ImVec2(ImGui::GetContentRegionAvail().x - BUTTON_PADDING, 0);

    ImGui::Spacing();
    ImGui::Spacing();
    ImGui::Spacing();

    if (ImGui::Button("+", buttonWidth)) {
        synth->addOscillator();
    }

}

void RenderOscillators(std::vector<Oscillator>& osclillators, Synth* synth) {

    ImGui::SetNextWindowPos(ImVec2(SIGNAL_DISPLAY_WIDTH, 0), ImGuiCond_Always);
    ImGui::SetNextWindowSize(ImVec2(UI_DISPLAY_WIDTH, UI_DISPLAY_HEIGHT));

    ImGui::Begin("Tweaker", NULL, 
            ImGuiWindowFlags_NoResize | 
            ImGuiWindowFlags_NoCollapse | 
            ImGuiWindowFlags_HorizontalScrollbar);

    RenderOscillatorTweaker(osclillators, synth);

    ImGui::End();

}

void EnvelopeControls(Oscillator& osc, int oscIndex) {

    VerticalSpacer();

    Envelope& env = osc.envelope;

    ImGui::PushID(TextFormat("A##%d", oscIndex));
    if (ImGuiKnobs::Knob("A", &env.attackTime, 0.0f, 1.0f)) {
        osc.onChangeEnvelope(
                env.attackTime, 
                env.decayTime,
                env.sustainAmplitude,
                env.releaseTime
                );
    }
    ImGui::PopID();

    ImGui::PushID(TextFormat("D##%d", oscIndex));
    ImGui::SameLine();
    if (ImGuiKnobs::Knob("D", &env.decayTime, 0.0f, 1.0f)) {
        osc.onChangeEnvelope(
                env.attackTime, 
                env.decayTime,
                env.sustainAmplitude,
                env.releaseTime
                );
    }
    ImGui::PopID();

    ImGui::PushID(TextFormat("S##%d", oscIndex));
    ImGui::SameLine();
    if (ImGuiKnobs::Knob("S", &env.sustainAmplitude, 0.0f, 1.0f)) {
        osc.onChangeEnvelope(
                env.attackTime, 
                env.decayTime,
                env.sustainAmplitude,
                env.releaseTime
                );
    }
    ImGui::PopID();

    ImGui::PushID(TextFormat("R##%d", oscIndex));
    ImGui::SameLine();
    if (ImGuiKnobs::Knob("R", &env.releaseTime, 0.0f, 1.0f)) {
        osc.onChangeEnvelope(
                env.attackTime, 
                env.decayTime,
                env.sustainAmplitude,
                env.releaseTime
                );
    }
    ImGui::PopID();
}

void DeviceDisconnectedPopup(bool hasBeenDisconnected)  {

    static bool shouldClose = false;

    if (hasBeenDisconnected) {
        ImGui::OpenPopup("Midi disconnected");
    }

    ImGui::SetNextWindowSize(
            ImVec2(ImGui::GetIO().DisplaySize.x * 0.30f, 
                ImGui::GetIO().DisplaySize.y * 0.30f)
            );

    if (ImGui::BeginPopupModal("Midi disconnected")) {
        ImGui::Text("Midi device has been disconnected!");
        if (shouldClose) {
            ImGui::CloseCurrentPopup();
        }
        if (ImGui::Button("Close")) {
            shouldClose = true;
        }
        ImGui::EndPopup();
    }

    if (ImGui::IsPopupOpen("Midi disconnected") && !hasBeenDisconnected) {
        shouldClose = true;
    }

}

void PresetLoader(Synth* synth) {

    std::vector<SoundPreset> presets = synth->presets;

    std::vector<std::string> names;
    names.push_back("New preset");
    for (SoundPreset& preset : presets) {
        names.push_back(preset.name);
    }

    static std::string selectedName = "New Preset";

    ImGui::Text("Sound preset");
    VerticalSpacer();

    if (!presets.empty()) {
        if (ImGui::BeginCombo("Select##SoundPreset", selectedName.c_str())) {
            for (int i = 0; i < names.size(); i++) {
                bool isSelected = selectedName == names[i];
                if (ImGui::Selectable(names[i].c_str(), isSelected)) {
                    selectedName = names[i];
                    synth->selectPreset(selectedName);
                } 
                if (isSelected) {
                    ImGui::SetItemDefaultFocus();
                }
            }
            ImGui::EndCombo();
        }
    } else {
        VerticalSpacer();
        ImGui::Text("No presets");
        VerticalSpacer();
    }

    static char text[32];
    ImGui::InputText("Preset name", text, 32);

    if (ImGui::Button("Save")) {
        std::string name(text);
        if (name.empty())
            return;
        synth->savePreset(name);
    }
    //ImGui::SameLine();

    // if (ImGui::Button("Load")) {
    //
    // }

    VerticalSpacer();
}


void DelayControls(Delay* delay) {

    if (ImGuiKnobs::Knob(
                "Delay",
              &delay->delayTime,
                0.0f,
                2.0f, 
                0, 
                "%.2f s", 
                ImGuiKnobVariant_Wiper
                )
    ) {
        delay->setDelay(delay->delayTime);
    }

    ImGui::SameLine();
    if (ImGuiKnobs::Knob(
                "Gain",
                &delay->gain,
                0.0f,
                1.0f, 
                0, 
                "%.2f", 
                ImGuiKnobVariant_Wiper
                )
    ) {
        delay->setGain(delay->gain);
    }
}

void RenderEffects(Synth* synth) {

    ImGui::SetNextWindowPos(ImVec2(0, SIGNAL_DISPLAY_HEIGHT), ImGuiCond_Always);
    ImGui::SetNextWindowSize(ImVec2(EFFECTS_DISPLAY_WIDTH, EFFECTS_DISPLAY_HEIGHT));

    ImGui::Begin("Effects", NULL, 
            ImGuiWindowFlags_NoResize | 
            ImGuiWindowFlags_NoCollapse | 
            ImGuiWindowFlags_HorizontalScrollbar | ImGuiWindowFlags_NoTitleBar);

    ImGui::Columns(4, "Effect titles");
    ImGui::Text("Delay");

    ImGui::SameLine();
    if (ImGui::RadioButton(synth->delay->isOn ? "ON##delayToggle" : "OFF##delayToggle", synth->delay->isOn)) {
        synth->delay->isOn = !synth->delay->isOn;
    }

    ImGui::NextColumn();
    ImGui::Text("Filter");

    ImGui::SameLine();
    if (ImGui::RadioButton(synth->filter->isOn ? "ON##filterToggle" : "OFF##filterToggle", synth->filter->isOn)) {
        synth->filter->isOn = !synth->filter->isOn;
    }

    ImGui::NextColumn();
    ImGui::Text("Reverb");

    ImGui::SameLine();
    if (ImGui::RadioButton(synth->reverb->isOn ? "ON##reverbToggle" : "OFF##reverbToggle", synth->reverb->isOn)) {
        synth->reverb->isOn = !synth->reverb->isOn;
    }

    ImGui::NextColumn();
    ImGui::Text("Distortion");

    ImGui::SameLine();
    if (ImGui::RadioButton(synth->distortion->isOn ? "ON##distortionToggle" : "OFF##distortionToggle", synth->distortion->isOn)) {
        synth->distortion->isOn = !synth->distortion->isOn;
    }

    ImGui::Columns();

    VerticalSpacer();
    ImGui::Separator();
    VerticalSpacer();

    ImGui::Columns(4, "Effect controls");
    DelayControls(synth->delay);
    ImGui::NextColumn();
    FilterControls(synth->filter);
    ImGui::NextColumn();
    ReverbControls(synth->reverb);
    ImGui::NextColumn();
    DistortionControls(synth->distortion);
    ImGui::Columns();

    ImGui::End();

}

void FilterControls(Filter* filter) {
   if (ImGuiKnobs::Knob(
                "Cuttof",
              &filter->cuttofHz,
                Filter::MIN_CUTTOF_HZ,
                Filter::MAX_CUTTOF_HZ, 
                0, 
                "%.0f Hz", 
                ImGuiKnobVariant_Wiper
                )
    ) {
        filter->setCuttoff(filter->cuttofHz);
    }

    ImGui::SameLine();
    if (ImGuiKnobs::Knob(
                "Peaking",
                &filter->Q,
                Filter::MIN_Q,
                Filter::MAX_Q, 
                0, 
                "%.2f", 
                ImGuiKnobVariant_Wiper
                )
    ) {
        filter->setPeaking(filter->Q);
    }

    ImGui::SameLine();
    ImGui::BeginGroup();
    if (ImGui::RadioButton("LPF", filter->type == FilterType::LOW_PASS)) {
        filter->setFilterType(FilterType::LOW_PASS);
    }
    if (ImGui::RadioButton("HPF", filter->type == FilterType::HIGH_PASS)) {
        filter->setFilterType(FilterType::HIGH_PASS);
    }
    ImGui::EndGroup();
}

void ReverbControls(Reverb* reverb) {
    if (ImGuiKnobs::Knob(
                "Feedback",
              &reverb->feedback,
                0.0f,
                1.0f, 
                0, 
                "%.2f", 
                ImGuiKnobVariant_Wiper
                )
    ) {
        //reverb->setParams(reverb->feedback, float damping, float wet)
    }

    ImGui::SameLine();
    if (ImGuiKnobs::Knob(
                "Damp",
                &reverb->damp,
                0.0f,
                1.0f, 
                0, 
                "%.2f", 
                ImGuiKnobVariant_Wiper
                )
    ) {

    }

    ImGui::SameLine();
    if (ImGuiKnobs::Knob(
                "Dry/Wet",
                &reverb->wetMix,
                0.0f,
                1.0f, 
                0, 
                "%.2f", 
                ImGuiKnobVariant_Wiper
                )
    ) {

    }


}

void DistortionControls(Distortion* distortion) {

    float drive = distortion->getDistortion();
    float threshold = distortion->getThreshold();

    if (ImGuiKnobs::Knob(
                "Drive",
                &drive,
                0.1f,
                1.0f, 
                0, 
                "%.2f", 
                ImGuiKnobVariant_Wiper
                )
    ) {
        distortion->setDistortion(drive);
    }

    ImGui::SameLine();
    if (ImGuiKnobs::Knob(
                "Threshold",
                &threshold,
                0.1f,
                1.0f, 
                0, 
                "%.2f", 
                ImGuiKnobVariant_Wiper
                )
    ) {
        distortion->setThreshold(threshold);
    }

    ImGui::SameLine();
    ImGui::BeginGroup();
    if (ImGui::RadioButton("FOLD", distortion->getDistoritonType() == DistortionType::FOLDBACK)) {
        distortion->setDistortionType(DistortionType::FOLDBACK);
    }
    if (ImGui::RadioButton("HARD", distortion->getDistoritonType() == DistortionType::HARD_CLIP)) {
        distortion->setDistortionType(DistortionType::HARD_CLIP);
    }
    if (ImGui::RadioButton("SOFT", distortion->getDistoritonType() == DistortionType::SOFT_CLIP)) {
        distortion->setDistortionType(DistortionType::SOFT_CLIP);
    }
    ImGui::EndGroup();
}

void MasterVolumeKnob(Synth* synth) {
    if (ImGuiKnobs::Knob(
                "Volume",
                &synth->masterVolume,
                0.0f,
                1.0f, 
                0, 
                "%.2f", 
                ImGuiKnobVariant_Wiper
                )
    ) {
        synth->setMasterVolume(synth->masterVolume);
    }
}

void RenderSecondarySettings(RenderTexture2D wavTexture, Synth* synth) {

    ImGui::SetNextWindowPos(ImVec2((SIGNAL_DISPLAY_WIDTH + UI_DISPLAY_WIDTH), 0), ImGuiCond_Always);
    ImGui::SetNextWindowSize(ImVec2(SECONDARY_SETTINGS_WIDTH, UI_DISPLAY_HEIGHT));

    ImGui::Begin("Settings", NULL, 
            ImGuiWindowFlags_NoResize | 
            ImGuiWindowFlags_NoCollapse | 
            ImGuiWindowFlags_HorizontalScrollbar);

    ImGui::Text("New window");

    static bool isFileDialogOpen = false;

    if (ImGui::Button("Import sound")) {
        isFileDialogOpen = true;
        IGFD::FileDialogConfig config;
	      config.path = ".";
        ImGuiFileDialog::Instance()->OpenDialog("OpenSoundFileDialog", "Choose File", ".wav", config);
    }

    BeginTextureMode(wavTexture);

        ClearBackground(BLACK);

        // for (int i = 0; i < wavetable.size(); i++) {
        //     DrawPixel(i, (int)(wavetable[i] * 0.0001f), YELLOW);
        // }

        DrawLine(
        0, 
        (100 / 2), 
        200, 
        (100 / 2), 
        WHITE
        );

        rlImGuiImageRenderTexture(&wavTexture);
        EndTextureMode();

    rlImGuiImageRenderTexture(&wavTexture);


        


    if (ImGuiFileDialog::Instance()->Display(
                "OpenSoundFileDialog",
                ImGuiWindowFlags_NoCollapse,
                ImVec2(1200, 800),
                ImVec2(1400, 900)
                )) {
        if (ImGuiFileDialog::Instance()->IsOk()) {
            std::string filePathName = ImGuiFileDialog::Instance()->GetFilePathName();
            std::string filePath = ImGuiFileDialog::Instance()->GetCurrentPath();

            printf("Loaded filepathName: %s\n", filePathName.c_str());
            printf("Loaded filepath: %s\n", filePath.c_str());

            synth->tableOsc.loadWave(filePathName);
    }
    
    ImGuiFileDialog::Instance()->Close();
  }
    ImGui::End();
}

void DrawRMS(float rms) {
    float rms_dB = 20.0f * std::log(rms);
    if (rms_dB < MIN_DECIBELS) {
        rms_dB = -INFINITY;
    }
    DrawText(TextFormat("RMS: %.2f dB", rms_dB), 100, 100, 24, YELLOW);
}

void DrawAudioFrameTime(float time) {
    DrawText(TextFormat("Audio frame time: %.2f ms", time * 1000.0f), 300, 100, 24, YELLOW);
}
