/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
#ifndef CHASECAMERA_H
#define CHASECAMERA_H

#include "engine/mecontrol.h"
#include "engine/mequaternion.h"

// VTABLE: GRACHTEN 0x004ed394
// SIZE 0xcc
class CChaseCamera : public MECameraControl {
public:
    CChaseCamera();
    // FUNCTION: GRACHTEN 0x0043e580
    // CChaseCamera::`scalar deleting destructor'
    virtual ~CChaseCamera();
    void Update();                       // vtable+0x08, follows the target
    CString GetName();                   // vtable+0x24
    void SetTarget(MEControl* p_target); // vtable+0x44, also sets 0xb0 from the target

    MEQuaternion GetTargetRotation(); // the target's heading on the ground, as a rotation
    void SetDistance(float p_distance); // 0x0043e630

    volatile float m_wantedDistance; // 0xac, clamped to 0..15 by
                              // 0x0043e630; volatile as seen in the code
    MEQuaternion m_rotation;    // 0xb0, starts as (0, 0, 0, 1)
    float m_distance;           // 0xc0, 5.0 at first
    float m_currentFieldOfView; // 0xc4, 90 degrees at first
    bool m_takesKeys;           // 0xc8
};

#endif // CHASECAMERA_H
