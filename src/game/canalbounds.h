#ifndef CANALBOUNDS_H
#define CANALBOUNDS_H

#include "engine/mecontrol.h"

// The class chain comes from the RTTI. Only the matched slots are declared.

// VTABLE: GRACHTEN 0x004ed300
class CCanalBounds : public MEControl {
public:
    // FUNCTION: GRACHTEN 0x0043b930
    // CCanalBounds::`scalar deleting destructor'
    virtual ~CCanalBounds();
    CString GetName();                                        // vtable+0x24
    void VTable0x30(undefined4 p_a, undefined4 p_b, undefined4); // vtable+0x30

    void FUN_0043c970(undefined4 p_unk, undefined4 p_a, undefined4 p_b); // 0x0043c970, not decompiled yet
};

#endif // CANALBOUNDS_H
