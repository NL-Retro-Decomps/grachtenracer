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
    int VTable0x24(); // vtable+0x24
};

// VTABLE: GRACHTEN 0x004ecce0
class CTrackMenu : public CMenuModule {
public:
    int VTable0x24(); // vtable+0x24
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
    CString VTable0x18();    // vtable+0x18
    undefined4 VTable0x1c(); // vtable+0x1c
};

// VTABLE: GRACHTEN 0x004ec724
class COptionsMenu : public CSimpleMenu {
public:
    CString VTable0x18(); // vtable+0x18
};

// VTABLE: GRACHTEN 0x004ec6bc
class CDifficultyMenu : public CSimpleMenu {
public:
    CString VTable0x18(); // vtable+0x18
};

// VTABLE: GRACHTEN 0x004ec688
class CControlsMenu : public CSimpleMenu {
public:
    CString VTable0x18(); // vtable+0x18
};

// VTABLE: GRACHTEN 0x004ec654
class CSoundVolumeMenu : public CSimpleMenu {
public:
    CString VTable0x18(); // vtable+0x18
};

#endif // MENU_H
