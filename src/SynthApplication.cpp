#include "SynthApplication.h"
#include "Ui.h"
#include "imgui.h"
#include "raylib.h"
#include "rlImGui.h"

SynthRuntime::Application::Application() {
    Init();
    InitAudio();
    ApplyTheme();
    InitSynth();
}

SynthRuntime::Application::~Application() {
    rlImGuiShutdown();
    UnloadAudioStream(stream);
    CloseAudioDevice();
    CloseWindow();
}

void SynthRuntime::Application::run() {

    while (!WindowShouldClose()) {

        if (IsAudioStreamProcessed(stream)) {

            float audioFrameStartTime = GetTime();
            synth.processSignal();
            UpdateAudioStream(stream, synth.signal, STREAM_BUFFER_SIZE);
            synth.audioFrameTime.setValue(GetTime() - audioFrameStartTime);
        }

        BeginDrawing();
        ClearBackground(BLACK);

        rlImGuiBegin();

        if (font != nullptr) {
            ImGui::PushFont(font);
        }

        RenderSignalDisplay(signalTexture, &synth);

        RenderOscillators(synth.oscillators, &synth);

        RenderEffects(&synth);

        DeviceDisconnectedPopup(synth.midi.hasBeenDisconnected());

        ImGui::PopFont();

        rlImGuiEnd();

        EndDrawing();
    }

}

void SynthRuntime::Application::Init() {

    SetConfigFlags(FLAG_WINDOW_RESIZABLE);
    InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "Synthesizer");
    SetTargetFPS(60);
    rlImGuiSetup(true); 
    srand(time(NULL));

}

void SynthRuntime::Application::InitAudio() {

    InitAudioDevice();
    SetAudioStreamBufferSizeDefault(STREAM_BUFFER_SIZE);
    stream = LoadAudioStream(SAMPLE_RATE, 32, 1);
    PlayAudioStream(stream);
    SetAudioStreamVolume(stream, 0.5f);

}

void SynthRuntime::Application::ApplyTheme() {

    ImGuiIO& io = ImGui::GetIO();
    io.FontGlobalScale = 2.0f;
    font = io.Fonts->AddFontFromFileTTF("resources/VeraMono.ttf");

    ImGuiStyle& style = ImGui::GetStyle();
    ImVec4* colors = style.Colors;

    colors[ImGuiCol_WindowBg] = ImVec4(0.12f, 0.12f, 0.12f, 1.0f);
    colors[ImGuiCol_PopupBg] = ImVec4(0.12f, 0.12f, 0.12f, 1.0f);
    colors[ImGuiCol_Border] = ImVec4(0.1f, 0.1f, 0.1f, 1.0f);

    colors[ImGuiCol_FrameBg] = ImVec4(0.1f, 0.1f, 0.1f, 1.0f);

    style.WindowRounding = 4.0f;
    style.FrameRounding = 4.0f;
    style.ChildRounding = 6.0f;
    style.GrabRounding = 4.0f;
    style.PopupRounding = 4.0f;

    style.WindowPadding = ImVec2(16.0f, 16.0f);

}

void SynthRuntime::Application::InitSynth() {

    signalTexture = LoadRenderTexture(SIGNAL_DISPLAY_WIDTH, SIGNAL_DISPLAY_HEIGHT);
    wavSignalTexture = LoadRenderTexture(200, 100);
    synth.initDefaultOscillators();
    synth.loadPresets();
    synth.initEffects();

}
