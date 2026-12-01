#ifndef MINECONTROL_H
#define MINECONTROL_H

#include "torpedocontrol.h"

// The class chain comes from the RTTI. Only the destructors are declared so
// far.
class CMineControl : public CFakeFloatingControl {
public:
    CMineControl(const METransform& p_matrix, MEControl* p_owner); // not decompiled yet; p_owner name guessed
    // FUNCTION: GRACHTEN 0x00462a20
    // CMineControl::`scalar deleting destructor'
    virtual ~CMineControl();

    undefined m_unk0xb8[0x0c]; // 0xb8
};

#endif // MINECONTROL_H
