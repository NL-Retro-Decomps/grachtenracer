#ifndef METRANSFORM_H
#define METRANSFORM_H

#include "decomp.h"
#include "engine/mevector3.h"

// Three rows of four floats; the default constructor sets the diagonal to 1.
// The class has no RTTI. name guessed
class METransform { // SIZE 0x30
public:
    METransform(); // 0x0046a090, defined in engine/memtransform.cpp

    void SetPosition(const MEVector3& p_position); // name guessed: the fourth column
    MEVector3 GetPosition() const { return MEVector3(m_unk0x00[3], m_unk0x00[7], m_unk0x00[11]); } // name guessed
    void FUN_0046a9b0(); // 0x0046a9b0, not decompiled yet

    float m_unk0x00[12]; // 0x00
};

#endif // METRANSFORM_H
