#ifndef RACEMODULE_H
#define RACEMODULE_H

#include "module.h"
#include "game.h"
#include "engine/mecontrol.h"

// The game modules. The class chain comes from the RTTI; the methods and
// members of CGameModule and CRaceModule are not known yet.

class CShutterControl;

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

    void VTable0x0c();               // vtable+0x0c, 0x0041fbf0, not decompiled yet
    void VTable0x10();               // vtable+0x10, 0x0041faf0, not decompiled yet
    CString VTable0x18();          // vtable+0x18
    undefined4 VTable0x1c();       // vtable+0x1c
    virtual void VTable0x20();     // vtable+0x20

    undefined m_unk0x18;        // 0x18
    bool m_unk0x19;             // 0x19, CDemoModule clears it
    undefined m_unk0x1a[0x02];  // 0x1a
    bool m_unk0x1c;             // 0x1c, CDemoModule clears it
    undefined m_unk0x1d[0x17];  // 0x1d
    MEControl* m_unk0x34;       // 0x34, reference counted
    int m_unk0x38;              // 0x38, CDemoModule sets 0x1a here
    MECameraControl* m_unk0x3c; // 0x3c, the camera: CDemoModule puts a CDirectorCamera here
    undefined m_unk0x40[0x04];  // 0x40
    int m_unk0x44;              // 0x44, a state; CDemoModule knows 2, 5 and 6
    undefined4 m_unk0x48;       // 0x48
    CShutterControl* m_unk0x4c; // 0x4c, name guessed
    undefined m_unk0x50[0x10];  // 0x50
};

// VTABLE: GRACHTEN 0x004ece6c
class CRaceModule : public CGameModule {
public:
    CRaceModule();
    // FUNCTION: GRACHTEN 0x00421750
    // CRaceModule::`scalar deleting destructor'
    virtual ~CRaceModule();
    void VTable0x10(); // vtable+0x10
    CString VTable0x18(); // vtable+0x18
    undefined4 VTable0x1c(); // vtable+0x1c

    // What the race module keeps here is not known yet. The object at 0x80
    // is reference counted and gets a call on its slot 0x04 before it is
    // dropped. The element types are guesses.
    class CRaceModuleUnk0x80 : public MEReferencable { // SIZE ?, name guessed
    public:
        virtual void VTable0x04(); // vtable+0x04, called by slot 0x10
    };

    undefined m_unk0x60[0x10];   // 0x60
    MEControl* m_unk0x70;        // 0x70, name guessed
    MEControl* m_unk0x74;        // 0x74, name guessed
    MEControl* m_unk0x78;        // 0x78, name guessed
    MEControl* m_unk0x7c;        // 0x7c, name guessed
    CRaceModuleUnk0x80* m_unk0x80; // 0x80, name guessed
};

// VTABLE: GRACHTEN 0x004ecd94
class CChampionshipRaceModule : public CRaceModule {
public:
    CChampionshipRaceModule();
    // FUNCTION: GRACHTEN 0x0041f1c0
    // CChampionshipRaceModule::`scalar deleting destructor'
    virtual ~CChampionshipRaceModule();
    CString VTable0x18();    // vtable+0x18
    undefined4 VTable0x1c(); // vtable+0x1c
};

#endif // RACEMODULE_H
