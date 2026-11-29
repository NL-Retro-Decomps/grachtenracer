#ifndef MENU_H
#define MENU_H

#include "module.h"

// The menus are modules. CMenuModule and CSimpleMenu come from the RTTI; their
// own methods and members are not known yet.

class CMenuModule : public CModule {
};

class CSimpleMenu : public CMenuModule {
};

// VTABLE: GRACHTEN 0x004ec6f0
class CProfileMenu : public CSimpleMenu {
public:
    CString VTable0x18(); // vtable+0x18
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

#endif // MENU_H
