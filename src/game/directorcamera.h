#ifndef DIRECTORCAMERA_H
#define DIRECTORCAMERA_H

#include "engine/mecontrol.h"
#include "fixedcamera.h"

// VTABLE: GRACHTEN 0x004ed408
class CDirectorCamera : public MECameraControl {
public:
    CDirectorCamera(); // 0x0043f2d0, not decompiled yet
    // FUNCTION: GRACHTEN 0x0043f4d0
    // CDirectorCamera::`scalar deleting destructor'
    virtual ~CDirectorCamera();
    CString GetName(); // vtable+0x24
    void VTable0x08();                    // vtable+0x08, runs the camera in use and takes its matrix
    void VTable0x44(MEControl* p_target); // vtable+0x44, passes the target on to its three cameras

    void FUN_0043f700(); // 0x0043f700, not decompiled yet; picks another camera

    MERefPtr<MECameraControl> m_unk0xac; // 0xac, name guessed: one of three sub cameras
    MERefPtr<CFixedCamera> m_unk0xb0;    // 0xb0, name guessed: second sub camera
    MERefPtr<MECameraControl> m_unk0xb4; // 0xb4, name guessed: third sub camera
    int m_unk0xb8;              // 0xb8, which sub camera is in use: 0, 1 or 2
    unsigned int m_unk0xbc;     // 0xbc, name guessed: when it was picked
    unsigned int m_unk0xc0;     // 0xc0, name guessed: how long it stays, 9000 at first
    int m_unk0xc4;              // 0xc4, name guessed: last change of target
    int m_unk0xc8;              // 0xc8, name guessed: when to pick a new target
};

#endif // DIRECTORCAMERA_H
