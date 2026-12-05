#ifndef CHASECAMERA_H
#define CHASECAMERA_H

#include "engine/mecontrol.h"

// VTABLE: GRACHTEN 0x004ed394
// SIZE 0xcc
class CChaseCamera : public MECameraControl {
public:
    CChaseCamera();
    // FUNCTION: GRACHTEN 0x0043e580
    // CChaseCamera::`scalar deleting destructor'
    virtual ~CChaseCamera();
    CString GetName();                    // vtable+0x24
    void VTable0x44(MEControl* p_target); // vtable+0x44, also sets 0xb0 from the target

    // Four values, returned by value. Class name not known yet.
    // Starts as (0, 0, 0, 1): a rotation as a quaternion? name guessed
    struct Unk0xb0 {
        Unk0xb0() {}
        Unk0xb0(float p_x, float p_y, float p_z, float p_w) // name guessed
        {
            m_unk0x00[0] = p_x;
            m_unk0x00[1] = p_y;
            m_unk0x00[2] = p_z;
            m_unk0x00[3] = p_w;
        }

        float FUN_0043f270() const;      // name guessed: adds up the squares of the four values; in chasecamera.cpp
        void FUN_0043f2a0(float p_scale); // name guessed: multiplies the four values by p_scale; in chasecamera.cpp

        float m_unk0x00[4]; // 0x00
    };

    Unk0xb0 FUN_0043e680(); // not decompiled yet
    void FUN_0043e630(float p_unk); // 0x0043e630, name guessed

    volatile float m_unk0xac; // 0xac, name guessed: clamped to 0..15 by
                              // 0x0043e630; volatile as seen in the code
    Unk0xb0 m_unk0xb0;         // 0xb0
    float m_unk0xc0;           // 0xc0, 5.0 at first
    float m_unk0xc4;           // 0xc4, 90 degrees at first
    bool m_unk0xc8;            // 0xc8
};

#endif // CHASECAMERA_H
