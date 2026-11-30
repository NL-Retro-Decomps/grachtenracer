#ifndef METRANSFORM_H
#define METRANSFORM_H

#include "decomp.h"
#include "engine/mevector3.h"

// Three rows of four floats; the default constructor sets the diagonal to 1.
// The class has no RTTI. name guessed
class METransform { // SIZE 0x30
public:
    METransform(); // 0x0046a090, defined in engine/memtransform.cpp
    METransform(float p_scale);
    METransform(float p_x, float p_y, float p_z);
    METransform(const void* p_rotation, const MEVector3& p_position);

    void Translate(const MEVector3& p_offset); // name guessed
    void FUN_0046a4a0(float p_scale);          // scales all twelve values
    void FUN_0046a4d0(const void* p_rotation); // not decompiled yet
    bool Transpose();                          // name guessed: transposes the 3x3 part

    void SetPosition(const MEVector3& p_position); // name guessed: the fourth column
    MEVector3 GetPosition() const { return MEVector3(m_unk0x00[3], m_unk0x00[7], m_unk0x00[11]); } // name guessed
    MEVector3 GetAxisZ() const { return MEVector3(m_unk0x00[2], m_unk0x00[6], m_unk0x00[10]); }    // name guessed: the third column
    void FUN_0046a9b0(); // 0x0046a9b0, not decompiled yet
    METransform operator*(const METransform& p_other) const; // not decompiled yet

    float m_unk0x00[12]; // 0x00
};

#endif // METRANSFORM_H
