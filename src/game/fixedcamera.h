/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
#ifndef FIXEDCAMERA_H
#define FIXEDCAMERA_H

#include "engine/mecontrol.h"

// VTABLE: GRACHTEN 0x004ed50c
// SIZE 0xb0
class CFixedCamera : public MECameraControl {
public:
    CFixedCamera();
    // FUNCTION: GRACHTEN 0x00440b60
    // CFixedCamera::`scalar deleting destructor'
    virtual ~CFixedCamera();
    CString GetName();                   // vtable+0x24
    void Update();                       // vtable+0x08, turns towards the target and checks that it is in sight
    void SetTarget(MEControl* p_target); // vtable+0x44, picks a new random place near the target

    bool m_justPlaced;         // 0xac, true at first
    bool m_targetInSight;      // 0xad, CDirectorCamera moves on from this camera while it is clear
    undefined m_unk0xae[0x02]; // 0xae
};

#endif // FIXEDCAMERA_H
