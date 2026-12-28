/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
#ifndef BOATCAMERA_H
#define BOATCAMERA_H

#include "engine/mecontrol.h"

// VTABLE: GRACHTEN 0x004ecec0
// SIZE 0xc0
class CBoatCamera : public MECameraControl {
public:
    // Shared with MEStrafingCamera. The destructor forwards to MECameraControl.
    // FUNCTION: GRACHTEN 0x0042c980
    // CBoatCamera::`scalar deleting destructor'
    // SYNTHETIC: GRACHTEN 0x0042c9a0
    // CBoatCamera::~CBoatCamera

    // Inline: CLevelEditor::Open builds one with this body.
    CBoatCamera() : MECameraControl(NULL), m_distance(7.0f), m_heightAbove(2.0f), m_pitch(0.0f), m_heading(0.0f), m_height(0.0f) {}
    void Update();                       // vtable+0x08, follows the boat; the mouse turns and moves it
    CString GetName();                   // vtable+0x24
    void SetTarget(MEControl* p_target); // vtable+0x44, also sets 0xb8 and 0xbc from the target

    float GetTargetHeading(); // the target's heading, or zero without a target

    float m_distance;    // 0xac, the distance behind, -2 to 50 (the mouse with button 0)
    float m_heightAbove; // 0xb0, added to the target's height, 0 to 50
    float m_pitch;       // 0xb4, the pitch, -pi/2 to pi/2 (the mouse with button 1)
    float m_heading;     // 0xb8, the heading, follows GetTargetHeading
    float m_height;      // 0xbc, the height
};

#endif // BOATCAMERA_H
