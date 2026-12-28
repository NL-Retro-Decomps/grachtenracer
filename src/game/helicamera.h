/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
#ifndef HELICAMERA_H
#define HELICAMERA_H

#include "engine/mecontrol.h"

// VTABLE: GRACHTEN 0x004ed5d4
// SIZE 0xbc
class CHeliCamera : public MECameraControl {
public:
    CHeliCamera();
    // FUNCTION: GRACHTEN 0x00442480
    // CHeliCamera::`scalar deleting destructor'
    virtual ~CHeliCamera();
    void Update();                       // vtable+0x08, flies after the target and looks at it
    CString GetName();                   // vtable+0x24
    void SetTarget(MEControl* p_target); // vtable+0x44, follows the target and flies above it

    MEVector3 m_velocity; // 0xac, name guessed
    bool m_justPlaced;    // 0xb8, true until the first update places the camera at once
};

#endif // HELICAMERA_H
