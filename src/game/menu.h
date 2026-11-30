#ifndef MENU_H
#define MENU_H

#include "module.h"

// The menus are modules. CMenuModule and CSimpleMenu come from the RTTI; their
// own methods and members are not known yet.

class CMenuModule : public CModule {
};

class CSimpleMenu : public CMenuModule {
};

// VTABLE: GRACHTEN 0x004eca60
class CChampionshipMenu : public CMenuModule {
public:
    undefined4 VTable0x1c(); // vtable+0x1c
    int VTable0x24();        // vtable+0x24
};

// VTABLE: GRACHTEN 0x004ecce0
class CTrackMenu : public CMenuModule {
public:
    undefined4 VTable0x1c(); // vtable+0x1c
    int VTable0x24();        // vtable+0x24
};

// VTABLE: GRACHTEN 0x004ecb04
class CMainMenu : public CMenuModule {
public:
    CString VTable0x18();    // vtable+0x18
    undefined4 VTable0x1c(); // vtable+0x1c
    int VTable0x24();        // vtable+0x24
};

// VTABLE: GRACHTEN 0x004eca98
class CCharacterMenu : public CMenuModule {
public:
    CString VTable0x18();    // vtable+0x18
    undefined4 VTable0x1c(); // vtable+0x1c
    int VTable0x24();        // vtable+0x24
};

// VTABLE: GRACHTEN 0x004ec6f0
class CProfileMenu : public CSimpleMenu {
public:
    // FUNCTION: GRACHTEN 0x00406ca0
    // CProfileMenu::`scalar deleting destructor'
    virtual ~CProfileMenu();   // vtable+0x?? name guessed
    CString VTable0x18();      // vtable+0x18
    undefined4 VTable0x1c();   // vtable+0x1c
};

// VTABLE: GRACHTEN 0x004ec724
class COptionsMenu : public CSimpleMenu {
public:
    // FUNCTION: GRACHTEN 0x00406c80
    // COptionsMenu::`scalar deleting destructor'
    virtual ~COptionsMenu(); // vtable+0x?? name guessed
    CString VTable0x18();    // vtable+0x18
};

// VTABLE: GRACHTEN 0x004ec6bc
class CDifficultyMenu : public CSimpleMenu {
public:
    // FUNCTION: GRACHTEN 0x00406cc0
    // CDifficultyMenu::`scalar deleting destructor'
    virtual ~CDifficultyMenu(); // vtable+0x?? name guessed
    CString VTable0x18();       // vtable+0x18
};

// VTABLE: GRACHTEN 0x004ec688
class CControlsMenu : public CSimpleMenu {
public:
    // FUNCTION: GRACHTEN 0x00406ce0
    // CControlsMenu::`scalar deleting destructor'
    virtual ~CControlsMenu(); // vtable+0x?? name guessed
    CString VTable0x18();     // vtable+0x18
};

// VTABLE: GRACHTEN 0x004ec654
class CSoundVolumeMenu : public CSimpleMenu {
public:
    // FUNCTION: GRACHTEN 0x00406bd0
    // CSoundVolumeMenu::`scalar deleting destructor'
    virtual ~CSoundVolumeMenu(); // vtable+0x?? name guessed
    CString VTable0x18();        // vtable+0x18
};

// Both CChampionshipMenu and CTrackMenu choose their slot 0x1c value from it
// (2 to 5, and 6 to 9). Meaning not known yet.
extern int g_unk0x51ff70;

inline bool IsUnk0x51ff70(int p_a, int p_b, int p_c, int p_d) // name guessed
{
    if (g_unk0x51ff70 == p_a || g_unk0x51ff70 == p_b || g_unk0x51ff70 == p_c || g_unk0x51ff70 == p_d) {
        return TRUE;
    }
    return FALSE;
}


#endif // MENU_H
