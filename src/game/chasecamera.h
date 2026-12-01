#ifndef CHASECAMERA_H
#define CHASECAMERA_H

#include "engine/mecontrol.h"

// VTABLE: GRACHTEN 0x004ed394
class CChaseCamera : public MECameraControl {
public:
    // FUNCTION: GRACHTEN 0x0043e580
    // CChaseCamera::`scalar deleting destructor'
    virtual ~CChaseCamera();
    CString GetName();                    // vtable+0x24
    void VTable0x44(MEControl* p_target); // vtable+0x44, also sets 0xb0 from the target

    // Four values, returned by value. Class name not known yet.
    struct Unk0xb0 {
        undefined4 m_unk0x00[4]; // 0x00
    };

    Unk0xb0 FUN_0043e680(); // not decompiled yet
    void FUN_0043e630(float p_unk); // 0x0043e630, name guessed

    volatile float m_unk0xac; // 0xac, name guessed: clamped to 0..15 by
                              // 0x0043e630; volatile as seen in the code
    Unk0xb0 m_unk0xb0;         // 0xb0
};

#endif // CHASECAMERA_H
