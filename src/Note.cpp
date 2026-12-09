#include "Note.h"

Note::Note(int midiValue) {
    this->midiValue = midiValue;
    frequency = midiNoteToFrequency(midiValue);
}

float Note::midiNoteToFrequency(int value) {
    float A = 440.0f;
    return (A / 32.0f) * pow(2, ((value - 9) / Note::NOTES_PER_OCTAVE));
}

bool Note::operator<(const Note& other) const {
    return (midiValue < other.midiValue);
}

bool Note::operator>(const Note& other) const {
    return (midiValue > other.midiValue);
}

bool Note::operator<=(const Note& other) const {
    return *this < other || *this == other;
}

bool Note::operator>=(const Note& other) const {
    return *this > other || *this == other;
}

bool Note::operator==(const Note& other) const {
    return midiValue == other.midiValue;
}

const float Note::NOTES_PER_OCTAVE = 12.0f;
