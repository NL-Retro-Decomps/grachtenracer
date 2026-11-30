#ifndef DEMOMODULE_H
#define DEMOMODULE_H

#include "racemodule.h"

// The class chain comes from the RTTI. Only the matched slots are declared.

// VTABLE: GRACHTEN 0x004ed014
class CDemoModule : public CGameModule {
public:
    void VTable0x20(); // vtable+0x20, 0x0042ce80
};

// VTABLE: GRACHTEN 0x004ed040
class CHighScoreModule : public CDemoModule {
public:
    void VTable0x20(); // vtable+0x20

    void FUN_0042cff0(); // 0x0042cff0, not decompiled yet

    undefined m_unk0x18[0x60]; // 0x18
    int m_unk0x78;             // 0x78, milliseconds left; counts down from 5000
};

#endif // DEMOMODULE_H
