#ifndef BOATCAMERA_H
#define BOATCAMERA_H

#include "engine/mecontrol.h"

// VTABLE: GRACHTEN 0x004ecec0
class CBoatCamera : public MECameraControl {
public:
    CString GetName();                    // vtable+0x24
    void VTable0x44(MEControl* p_target); // vtable+0x44, also sets 0xb8 and 0xbc from the target

    float FUN_0042fcb0(); // not decompiled yet

    undefined m_unk0xac[0x04]; // 0xac
    float m_unk0xb0;           // 0xb0, added to the target's height
    undefined m_unk0xb4[0x04]; // 0xb4
    float m_unk0xb8;           // 0xb8
    float m_unk0xbc;           // 0xbc
};

#endif // BOATCAMERA_H
