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

    MERefPtr<CChaseCamera> m_unk0xac;    // 0xac, name guessed: the first of its three cameras
    MERefPtr<CFixedCamera> m_unk0xb0;    // 0xb0, name guessed: the second
    MERefPtr<CHeliCamera> m_unk0xb4;     // 0xb4, name guessed: the third
    int m_unk0xb8;              // 0xb8, which sub camera is in use: 0, 1 or 2
    unsigned int m_unk0xbc;     // 0xbc, name guessed: when it was picked
    unsigned int m_unk0xc0;     // 0xc0, name guessed: how long it stays, 9000 at first
    int m_unk0xc4;              // 0xc4, name guessed: last change of target
    int m_unk0xc8;              // 0xc8, name guessed: when to pick a new target
};

#endif // DIRECTORCAMERA_H
