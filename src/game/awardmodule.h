#ifndef AWARDMODULE_H
#define AWARDMODULE_H

#include "module.h"

// The class chain comes from the RTTI. Only the matched slots are declared.

// VTABLE: GRACHTEN 0x004ed0e0
class CAwardModule : public CModule {
public:
    CAwardModule(); // not decompiled yet
    // FUNCTION: GRACHTEN 0x0042dcb0
    // CAwardModule::`scalar deleting destructor'
    virtual ~CAwardModule();
    CString VTable0x18();    // vtable+0x18
    undefined4 VTable0x1c(); // vtable+0x1c
};

#endif // AWARDMODULE_H
