#include "MidiInput.h"
#include "Note.h"
#include "Oscillator.h"
#include "RtMidi.h"
#include <cstdio>
#include <vector>
#include "Synth.h"

bool MidiInput::openPort() {
    unsigned int portCount = midiIn.getPortCount();

    if (portCount == 0) {  
        printf("[MIDI] No ports available\n");
        return false;
    }

    if (isPortOpen && connectedPortIndex >= 0 && connectedPortIndex < portCount) {
        std::string currentName = "";

        try {
            currentName = midiIn.getPortName(connectedPortIndex);
        } catch (RtMidiError& e) {
            printf("[MIDI] Device disconnected\n");
            midiIn.closePort();
            isPortOpen = false;
            hadDevice = false;
            connectedPortIndex = -1;

            availableDevices.clear();
            for (int i = 0; i < portCount; i++) {
                std::string name = midiIn.getPortName(i);
                availableDevices.push_back({ .portIndex = i, .portName = name});
            }

            return false;
        }

        if (currentName.find("Midi Through") == std::string::npos) {
            return false;
        }
    }

    try {
        std::string portName = "";

        availableDevices.clear();

        for (int i = 0; i < portCount; i++) {
            portName = midiIn.getPortName(i);

            availableDevices.push_back({ .portIndex = i, .portName = portName });

            if (portName.find("Midi Through") != std::string::npos) {
                continue;
            }

            if (isPortOpen) {
                midiIn.closePort();
            }

            midiIn.openPort(i);
            isPortOpen = true;
            hadDevice = true;
            connectedPortIndex = i;
            printf("[MIDI] Port opened -> %s\n", portName.c_str());
            break;
        }

        return true;
    } catch (RtMidiError& e) {
        printf("[MIDI] Failed to open port: %s\n", e.getMessage().c_str());
        return false;
    }
}

void MidiInput::closePort() {
    if (isPortOpen) {
        midiIn.closePort();
        isPortOpen = false;
        printf("[MIDI] Port closed\n");
    }
}

bool MidiInput::hasBeenDisconnected() {
    if (!isPortOpen && hadDevice) {
        return true;
    }
    return false;
}

std::set<Note> MidiInput::getPressedNotes(Synth* synth) {

    openPort();

    std::vector<unsigned char> msg;

    std::vector<Oscillator>& oscillators = synth->oscillators;

    for (int i = 0; i < oscillators.size(); i++) {
        oscillators[i].cleanupVoices();
    }
    
    try {
        while (true) {

            msg.clear();
            midiIn.getMessage(&msg);

            if (msg.empty())
                break;

            unsigned char status = msg[0];
            unsigned char note = msg[1];
            unsigned char velocity = msg[2];
            int command = status & 0xF0;

            // printf("[MIDI] Message: status = 0x%.2X\n", status);
            // printf("[MIDI] Message: note = %d | 0x%.2X\n", note, note);
            // printf("[MIDI] Message: velocity = %d | 0x%.2X\n", velocity, velocity);
            // printf("[MIDI] Message: command = %d | 0x%.2X\n", command, command);

            Note convertedNote = Note((int)note);

            if (command == 0x90 && velocity > 0) {
                pressedNotes.insert(convertedNote);
                for (int i = 0; i < oscillators.size(); i++) {
                    oscillators[i].noteOn(convertedNote);
                }
            } else if (command == 0x80 || (command == 0x90 && velocity == 0)) {
                for (int i = 0; i < oscillators.size(); i++) {
                    oscillators[i].noteOff(convertedNote);
                }
                pressedNotes.erase(convertedNote);
            } else if (command == 0xB0) {

                switch (note) {

                    case 1:
                        synth->setModulation(velocity);
                        break;
                    case 70:
                        if (velocity == 1) {
                            synth->channelAction(0, MIDI_CHANNEL_INC);
                        } else if (velocity == 127) {
                            synth->channelAction(0, MIDI_CHANNEL_DEC);
                        }
                        break;
                    case 71:
                        if (velocity == 1) {
                            synth->channelAction(1, MIDI_CHANNEL_INC);
                        } else if (velocity == 127) {
                            synth->channelAction(1, MIDI_CHANNEL_DEC);
                        }
                        break;
                    case 72:
                        if (velocity == 1) {
                            synth->channelAction(2, MIDI_CHANNEL_INC);
                        } else if (velocity == 127) {
                            synth->channelAction(2, MIDI_CHANNEL_DEC);
                        }
                        break;
                    case 73:
                        if (velocity == 1) {
                            synth->channelAction(3, MIDI_CHANNEL_INC);
                        } else if (velocity == 127) {
                            synth->channelAction(3, MIDI_CHANNEL_DEC);
                        }
                        break;
                    case 74:
                        if (velocity == 1) {
                            synth->channelAction(4, MIDI_CHANNEL_INC);
                        } else if (velocity == 127) {
                            synth->channelAction(4, MIDI_CHANNEL_DEC);
                        }
                        break;
                    case 75:
                        if (velocity == 1) {
                            synth->channelAction(5, MIDI_CHANNEL_INC);
                        } else if (velocity == 127) {
                            synth->channelAction(5, MIDI_CHANNEL_DEC);
                        }
                        break;
                    case 76:
                        if (velocity == 1) {
                            synth->channelAction(6, MIDI_CHANNEL_INC);
                        } else if (velocity == 127) {
                            synth->channelAction(6, MIDI_CHANNEL_DEC);
                        }
                        break;
                    case 77:
                        if (velocity == 1) {
                            synth->channelAction(7, MIDI_CHANNEL_INC);
                        } else if (velocity == 127) {
                            synth->channelAction(7, MIDI_CHANNEL_DEC);
                        }
                        break;
                    default:
                        break;
                }

            } else if (command == 0xE0) {
               synth->setPitchModulation(note, velocity); 
            }

        }
    } catch (RtMidiError& e) {
        printf("[MIDI] Error reading message: %s\n", e.getMessage().c_str());
        midiIn.closePort();
        isPortOpen = false;
    }

    if (midiIn.getPortCount() == 1 && isPortOpen) {
        printf("[MIDI] Device disconnected\n");
        midiIn.closePort();
        isPortOpen = false;
        connectedPortIndex = -1;
    }

    return pressedNotes;
}

