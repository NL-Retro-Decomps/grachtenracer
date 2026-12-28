/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
#ifndef DIRECTORCAMERA_H
#define DIRECTORCAMERA_H

#include "engine/mecontrol.h"
#include "chasecamera.h"
#include "fixedcamera.h"
#include "helicamera.h"

// VTABLE: GRACHTEN 0x004ed408
// SIZE 0xcc
class CDirectorCamera : public MECameraControl {
public:
    CDirectorCamera(); // makes its three cameras
    // FUNCTION: GRACHTEN 0x0043f4d0
    // CDirectorCamera::`scalar deleting destructor'
    virtual ~CDirectorCamera();
    CString GetName();                   // vtable+0x24
    void Update();                       // vtable+0x08, runs the camera in use and takes its matrix
    void SetTarget(MEControl* p_target); // vtable+0x44, passes the target on to its three cameras

    void ChangeCamera(); // 0x0043f700, name guessed: picks another target and camera

    MERefPtr<CChaseCamera> m_chaseCamera; // 0xac, the first of its three cameras
    MERefPtr<CFixedCamera> m_fixedCamera; // 0xb0, the second
    MERefPtr<CHeliCamera> m_heliCamera;   // 0xb4, the third
    int m_activeCamera;                   // 0xb8, which sub camera is in use: 0, 1 or 2
    unsigned int m_cameraStart;           // 0xbc, when it was picked
    unsigned int m_cameraDuration;        // 0xc0, how long it stays, 9000 at first
    int m_targetStart;                    // 0xc4, last change of target
    int m_targetDuration;                 // 0xc8, when to pick a new target
};

#endif // DIRECTORCAMERA_H
