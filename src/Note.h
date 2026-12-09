#ifndef NOTE_H
#define NOTE_H

#include <cmath>
#include <cstdio>

class Note {
public:

    int midiValue;
    int key;
    int octave;
    float frequency;

    static const float NOTES_PER_OCTAVE;

    Note(int midiValue);

    float midiNoteToFrequency(int value);

    bool operator<(const Note& other) const; 
    bool operator>(const Note& other) const;
    bool operator<=(const Note& other) const;
    bool operator>=(const Note& other) const;
    bool operator==(const Note& other) const;

};

#endif
