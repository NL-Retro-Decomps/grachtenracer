#ifndef MINECONTROL_H
#define MINECONTROL_H

#include "torpedocontrol.h"

// The class chain comes from the RTTI. Only the destructors are declared so
// far.
// VTABLE: GRACHTEN 0x004ee200
class CMineControl : public CFakeFloatingControl {
public:
    CMineControl(const METransform& p_matrix, MEControl* p_owner); // not decompiled yet; p_owner name guessed
    // FUNCTION: GRACHTEN 0x00462a20
    // CMineControl::`scalar deleting destructor'
    virtual ~CMineControl();

    undefined m_unk0xb8[0x08]; // 0xb8
    MEReferencable* m_unk0xc0; // 0xc0, deleted by the destructor; the type is not known yet
};

#endif // MINECONTROL_H
