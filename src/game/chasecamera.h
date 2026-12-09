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
    void VTable0x08();                    // vtable+0x08, follows the target
    CString GetName();                    // vtable+0x24
    void VTable0x44(MEControl* p_target); // vtable+0x44, also sets 0xb0 from the target

    MEQuaternion FUN_0043e680(); // name guessed: the target's heading on the ground, as a rotation
    void FUN_0043e630(float p_unk); // 0x0043e630, name guessed

    volatile float m_unk0xac; // 0xac, name guessed: clamped to 0..15 by
                              // 0x0043e630; volatile as seen in the code
    MEQuaternion m_unk0xb0;    // 0xb0, starts as (0, 0, 0, 1)
    float m_unk0xc0;           // 0xc0, 5.0 at first
    float m_unk0xc4;           // 0xc4, 90 degrees at first
    bool m_unk0xc8;            // 0xc8
};

#endif // CHASECAMERA_H
