#ifndef DIRECTORCAMERA_H
#define DIRECTORCAMERA_H

#include "engine/mecontrol.h"

// VTABLE: GRACHTEN 0x004ed408
class CDirectorCamera : public MECameraControl {
public:
    // FUNCTION: GRACHTEN 0x0043f4d0
    // CDirectorCamera::`scalar deleting destructor'
    virtual ~CDirectorCamera();
    CString GetName(); // vtable+0x24
    void VTable0x44(MEControl* p_target); // vtable+0x44, passes the target on to its three cameras

    MERefPtr<MECameraControl> m_unk0xac; // 0xac, name guessed: one of three sub cameras
    MERefPtr<MECameraControl> m_unk0xb0; // 0xb0, name guessed: second sub camera
    MERefPtr<MECameraControl> m_unk0xb4; // 0xb4, name guessed: third sub camera
    undefined m_unk0xb8[0x0c];  // 0xb8
    int m_unk0xc4;              // 0xc4, name guessed: last change of target
    int m_unk0xc8;              // 0xc8, name guessed: when to pick a new target
};

#endif // DIRECTORCAMERA_H
