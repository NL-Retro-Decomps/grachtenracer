#ifndef HELPTEXTCONTROL_H
#define HELPTEXTCONTROL_H

#include "engine/mecontrol.h"

// VTABLE: GRACHTEN 0x004ed634
class CHelpTextControl : public MEControl {
public:
    CHelpTextControl(undefined4 p_text); // 0x00442d70, not decompiled yet; p_text name guessed
    // FUNCTION: GRACHTEN 0x00443390
    // CHelpTextControl::`scalar deleting destructor'
    virtual ~CHelpTextControl();
    void VTable0x08(); // vtable+0x08, passed on to both parts
    void VTable0x0c(); // vtable+0x0c, passed on to both parts

    MERefPtr<MEControl> m_unk0xa0; // 0xa0
    MERefPtr<MEControl> m_unk0xa4; // 0xa4
};

#endif // HELPTEXTCONTROL_H
