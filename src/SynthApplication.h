#ifndef SYNTH_APPLICATION_H
#define SYNTH_APPLICATION_H

#include <cstdio>
#include <cmath>
#include <cstdlib>
#include <ctime>
#include <raylib.h>
#include "Synth.h"
#include "imgui.h"

#define SCREEN_WIDTH 1600  // 1600 optimal
#define SCREEN_HEIGHT 1200 // 1200 optimal

#define STREAM_BUFFER_SIZE 1024
#define SAMPLE_RATE 44100
#define SAMPLE_DURATION (1.0f / SAMPLE_RATE)

namespace SynthRuntime {

    class Application {
    public:

        Application();
        ~Application();

        void run();

    private:

        void Init();
        void InitAudio();
        void ApplyTheme();
        void InitSynth();

        Synth synth;

        AudioStream stream;
        RenderTexture2D signalTexture;
        RenderTexture2D wavSignalTexture;
        ImFont* font;
    };
}

#endif
