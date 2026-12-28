/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
#ifndef AMBIENTSOUNDCONTROL_H
#define AMBIENTSOUNDCONTROL_H

#include "engine/audio/meaudio.h"
#include "engine/mecontrol.h"

// GLOBAL: GRACHTEN 0x0050a718
// ??_R0?AVCAmbientSoundControl@@@8

// VTABLE: GRACHTEN 0x004ec9a4
// SIZE 0xcc
class CAmbientSoundControl : public MEModelControl {
public:
    // Inlined into CScenery::AddEntry (0x0040ebb0). name guessed
    CAmbientSoundControl(METransform p_matrix, const char* p_file) :
        MEModelControl(p_matrix, NULL), m_enabled(true), m_sound(NULL)
    {
        EnableWithWaits();
        m_sound = g_audioManager->Get3DSource(p_file, (MEObject*) this);
        if (m_sound) {
            m_sound->Play(false);
        }
        m_visible = false;
    }
    // FUNCTION: GRACHTEN 0x0040ef30
    // CAmbientSoundControl::`scalar deleting destructor'
    virtual ~CAmbientSoundControl();
    void Update();             // vtable+0x08, plays the sound again after a random wait
    MEBoundingBox GetBounds(); // vtable+0x14, a box of 2 x 2 x 2 around the control
    void EnableWithWaits(); // name guessed


    bool m_enabled;         // 0xb8, nothing happens while it is clear
    MEAudioSource* m_sound; // 0xbc, name guessed
    int m_minWait;          // 0xc0, name guessed: milliseconds
    int m_randomWait;       // 0xc4, name guessed: up to this much is added
    int m_wait;             // 0xc8, name guessed: counts down
};

#endif // AMBIENTSOUNDCONTROL_H
