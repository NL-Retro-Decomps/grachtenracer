#ifndef AMBIENTSOUNDCONTROL_H
#define AMBIENTSOUNDCONTROL_H

#include "engine/audio/meaudio.h"
#include "engine/mecontrol.h"

// GLOBAL: GRACHTEN 0x0050a718
// ??_R0?AVCAmbientSoundControl@@@8

// VTABLE: GRACHTEN 0x004ec9a4
// The class chain comes from the RTTI. Only the destructors are declared so
// far.
class CAmbientSoundControl : public MEModelControl {
public:
    CAmbientSoundControl(undefined4 p_unk); // not decompiled yet
    // FUNCTION: GRACHTEN 0x0040ef30
    // CAmbientSoundControl::`scalar deleting destructor'
    virtual ~CAmbientSoundControl();
    void VTable0x08(); // vtable+0x08, plays the sound again after a random wait
    MEBoundingBox VTable0x14(); // vtable+0x14, a box of 2 x 2 x 2 around the control
    void EnableWithWaits(); // name guessed


    bool m_unk0xb8;            // 0xb8, nothing happens while it is clear
    MEAudioSource* m_sound;    // 0xbc, name guessed
    int m_minWait;             // 0xc0, name guessed: milliseconds
    int m_randomWait;          // 0xc4, name guessed: up to this much is added
    int m_wait;                // 0xc8, name guessed: counts down
};

#endif // AMBIENTSOUNDCONTROL_H
