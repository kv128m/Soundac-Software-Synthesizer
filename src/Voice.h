#ifndef VOICE_H
#define VOICE_H

#include "Envelope.h"
#include "Note.h"
#include "OscillatorLFO.h"

enum class WaveType;

#define NUM_VOICES 6

class Voice {
public:
    Note note;
    float frequency = 0.0f;
    float phase = 0.0f;
    WaveType type;

    bool isActive = false;

    float pitchTune = 0.0f;
    float pitchModulationHz = 0.0f;

    Envelope envelope;

    OscillatorLFO lfo;

    Voice(Note note);

    Voice(Note note, WaveType type);

    float updatePhase();

    void setOctave(int octave);
    void setPitchModulation(float pitch);

    void updateEnvelope(Envelope envelope);

    void release();
    void restart();
    bool isDead();

private:
    float clampFrequency(float freq);
};

#endif
