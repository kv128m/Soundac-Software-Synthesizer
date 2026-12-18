#ifndef MIDI_INPUT_H
#define MIDI_INPUT_H

#include "Note.h"
#include "RtMidi.h"
#include <map>
#include <set>
#include <vector>

class Synth;

struct MidiConnection {
    int portIndex;
    std::string portName;
};

enum class ChannelActionType {
    DELAY_TIME,
    DELAY_GAIN,
    FILTER_CUTTOF,
    FILTER_PEAKING,
    REVERB_FEEDBACK,
    REVERB_DAMP,
    REVERB_DRY_WET,
    DISTORTION_DRIVE,
    DISTORTION_THRESHOLD
};

enum {
    MIDI_CHANNEL_INC,
    MIDI_CHANNEL_DEC
};

class MidiInput {
public:

    bool isPortOpen;
    std::set<Note> pressedNotes;

    std::vector<MidiConnection> availableDevices;

    bool openPort();
    void closePort();
    bool hasBeenDisconnected();

    std::set<Note> getPressedNotes(Synth* synth);

    std::map<int, ChannelActionType> channelMappings;

    void setDefaultChannelMapping() {
        channelMappings.insert({ 0, ChannelActionType::DELAY_TIME});
        channelMappings.insert({ 1, ChannelActionType::FILTER_CUTTOF});
        channelMappings.insert({ 2, ChannelActionType::FILTER_PEAKING});
        channelMappings.insert({ 3, ChannelActionType::REVERB_FEEDBACK});
        channelMappings.insert({ 4, ChannelActionType::REVERB_DAMP});
        channelMappings.insert({ 5, ChannelActionType::REVERB_DRY_WET});
        channelMappings.insert({ 6, ChannelActionType::DISTORTION_DRIVE});
        channelMappings.insert({ 7, ChannelActionType::DISTORTION_THRESHOLD});
    }

    void mapChannel(int channel, ChannelActionType type) {
        if (channel < 0 || channel > 7)
            return;

        channelMappings.insert_or_assign(channel, type);
    }

    ChannelActionType getActionForChannel(int channel) {
        return channelMappings.at(channel);
    }

    
private:
    RtMidiIn midiIn;
    bool hadDevice = false;
    int connectedPortIndex = -1;

};

#endif
