#ifndef MEINPUT_H
#define MEINPUT_H

#include <afx.h>

#include "decomp.h"

// The input devices. The class chain comes from the RTTI. Slot 0x00 is
// probably the destructor; only the matched slots are declared.

class MEInputDevice {
public:
    virtual CString GetName() = 0; // vtable+0x04, name guessed
};

class MEKeyboard : public MEInputDevice {
};

class MEJoystick : public MEInputDevice {
};

class MEMouse : public MEInputDevice {
};

// VTABLE: GRACHTEN 0x004ee870
class MEWindowsKeyboard : public MEKeyboard {
public:
    CString GetName(); // vtable+0x04
};

// VTABLE: GRACHTEN 0x004ee888
class MEWindowsJoystick : public MEJoystick {
public:
    CString GetName(); // vtable+0x04
};

// VTABLE: GRACHTEN 0x004ee8a4
class MEWindowsMouse : public MEMouse {
public:
    CString GetName(); // vtable+0x04
};

// VTABLE: GRACHTEN 0x004ee8c0
class MEDirectInputKeyboard : public MEKeyboard {
public:
    CString GetName(); // vtable+0x04
};

// VTABLE: GRACHTEN 0x004ee8d8
class MEDirectInputJoystick : public MEJoystick {
public:
    CString GetName(); // vtable+0x04
};

// VTABLE: GRACHTEN 0x004ee8f8
class MEDirectInputMouse : public MEMouse {
public:
    CString GetName(); // vtable+0x04
};

#endif // MEINPUT_H
