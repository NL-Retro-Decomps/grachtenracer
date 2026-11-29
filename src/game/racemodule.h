#ifndef RACEMODULE_H
#define RACEMODULE_H

#include "module.h"

// The game modules. The class chain comes from the RTTI; the methods and
// members of CGameModule and CRaceModule are not known yet.

class CGameModule : public CModule {
};

class CRaceModule : public CGameModule {
};

// VTABLE: GRACHTEN 0x004ecd94
class CChampionshipRaceModule : public CRaceModule {
public:
    CString VTable0x18();    // vtable+0x18
    undefined4 VTable0x1c(); // vtable+0x1c
};

#endif // RACEMODULE_H
