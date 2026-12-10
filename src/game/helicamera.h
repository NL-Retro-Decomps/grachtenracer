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
    CString GetName(); // vtable+0x24
    void VTable0x44(MEControl* p_target); // vtable+0x44, name guessed: follows the target and flies above it

    MEVector3 m_unk0xac; // 0xac
    bool m_unk0xb8;      // 0xb8
};

#endif // HELICAMERA_H
