#ifndef RACEMODULE_H
#define RACEMODULE_H

#include "module.h"
#include "game.h"

// The game modules. The class chain comes from the RTTI; the methods and
// members of CGameModule and CRaceModule are not known yet.

// VTABLE: GRACHTEN 0x004ece1c
class CGameModule : public CModule {
public:
    // FUNCTION: GRACHTEN 0x0041f980
    // CGameModule::`scalar deleting destructor'
    CGameModule(); // not decompiled yet
    virtual ~CGameModule();

    // FUNCTION: GRACHTEN 0x0041f160
    void VTable0x04(bool p_active) // vtable+0x04, pauses the game while the window is inactive
    {
        if (g_game) {
            g_game->SetPaused(!p_active);
        }
    }

    void VTable0x10();               // vtable+0x10, 0x0041faf0, not decompiled yet
    CString VTable0x18();          // vtable+0x18
    undefined4 VTable0x1c();       // vtable+0x1c
    virtual void VTable0x20();     // vtable+0x20

    undefined m_unk0x18[0x48]; // 0x18
};

// VTABLE: GRACHTEN 0x004ece6c
class CRaceModule : public CGameModule {
public:
    // FUNCTION: GRACHTEN 0x00421750
    // CRaceModule::`scalar deleting destructor'
    virtual ~CRaceModule();
    CString VTable0x18(); // vtable+0x18
    undefined4 VTable0x1c(); // vtable+0x1c
};

// VTABLE: GRACHTEN 0x004ecd94
class CChampionshipRaceModule : public CRaceModule {
public:
    // FUNCTION: GRACHTEN 0x0041f1c0
    // CChampionshipRaceModule::`scalar deleting destructor'
    virtual ~CChampionshipRaceModule();
    CString VTable0x18();    // vtable+0x18
    undefined4 VTable0x1c(); // vtable+0x1c
};

#endif // RACEMODULE_H
