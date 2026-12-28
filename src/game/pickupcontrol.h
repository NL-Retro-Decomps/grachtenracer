/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
#ifndef PICKUPCONTROL_H
#define PICKUPCONTROL_H

#include "engine/audio/meaudio.h"
#include "engine/mecontrol.h"

class CBoatControl;

// The class chain comes from the RTTI. Only what decompiled code uses is
// declared.
// VTABLE: GRACHTEN 0x004ee2c4
class CPickUpControl : public MEModelControl {
public:
    CPickUpControl(const METransform& p_matrix, int p_type);
    // FUNCTION: GRACHTEN 0x00463e50
    // CPickUpControl::`scalar deleting destructor'
    virtual ~CPickUpControl();
    void Update();                      // vtable+0x08, spins, bobs and waits for a boat to take it
    void Collect(CBoatControl* p_boat); // 0x00464170

    int m_type;                   // 0xb8, 0 turbo, 1 torpedo, 2 missile, 3 mines, 4 spring, 5 random
    unsigned int m_takenTime;     // 0xbc, the game time it was taken; it comes back 5 seconds later
    MEStereoAudioSource* m_sound; // 0xc0, the pick-up sound; deleted by the destructor
    float m_growTime;             // 0xc4, counts down from 0.5 seconds while it grows back
};

#endif // PICKUPCONTROL_H
