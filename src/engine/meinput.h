#ifndef MEINPUT_H
#define MEINPUT_H

#include <afx.h>

#include "decomp.h"

// The input devices. The class chain comes from the RTTI. Slot 0x00 is
// probably the destructor; only the matched slots are declared.

class MEInputDevice {
public:
    virtual ~MEInputDevice() {}                // vtable+0x00
    virtual CString GetName() = 0;             // vtable+0x04, name guessed
    virtual void VTable0x08() = 0;             // vtable+0x08, arguments not known yet
    virtual bool VTable0x0c(undefined4) = 0;   // vtable+0x0c
    virtual void VTable0x10() = 0;             // vtable+0x10
};

class MEKeyboard : public MEInputDevice {
public:
    MEKeyboard(); // not decompiled yet
    // FUNCTION: GRACHTEN 0x00473250
    // MEKeyboard::`scalar deleting destructor'
    virtual ~MEKeyboard();
    void VTable0x08(); // vtable+0x08, 0x004732c0
    void VTable0x10(); // vtable+0x10, clears both key tables

    undefined m_unk0x04[0x2c];   // 0x04
    unsigned char m_unk0x30[0x100];  // 0x30
    unsigned char m_unk0x130[0x100]; // 0x130
};

class MEJoystick : public MEInputDevice {
};

class MEMouse : public MEInputDevice {
};

// VTABLE: GRACHTEN 0x004ee870
class MEWindowsKeyboard : public MEKeyboard {
public:
    // FUNCTION: GRACHTEN 0x00486bf0
    // MEWindowsKeyboard::`scalar deleting destructor'
    virtual ~MEWindowsKeyboard();
    CString GetName();             // vtable+0x04
    void VTable0x08();             // vtable+0x08, reads all keys
    bool VTable0x0c(undefined4);   // vtable+0x0c
    void VTable0x10();             // vtable+0x10, reads all keys once and drops the result
};

// VTABLE: GRACHTEN 0x004ee888
class MEWindowsJoystick : public MEJoystick {
public:
    MEWindowsJoystick(); // not decompiled yet
    // FUNCTION: GRACHTEN 0x00486db0
    // MEWindowsJoystick::`scalar deleting destructor'
    virtual ~MEWindowsJoystick();
    CString GetName(); // vtable+0x04
};

// VTABLE: GRACHTEN 0x004ee8a4
class MEWindowsMouse : public MEMouse {
public:
    MEWindowsMouse(undefined4 p_unk); // not decompiled yet
    // FUNCTION: GRACHTEN 0x00487040
    // MEWindowsMouse::`scalar deleting destructor'
    virtual ~MEWindowsMouse();
    CString GetName(); // vtable+0x04
};

// VTABLE: GRACHTEN 0x004ee8c0
class MEDirectInputKeyboard : public MEKeyboard {
public:
    // FUNCTION: GRACHTEN 0x00487470
    // MEDirectInputKeyboard::`scalar deleting destructor'
    virtual ~MEDirectInputKeyboard();
    CString GetName(); // vtable+0x04
};

// VTABLE: GRACHTEN 0x004ee8d8
class MEDirectInputJoystick : public MEJoystick {
public:
    MEDirectInputJoystick(undefined4 p_a, undefined4 p_b, undefined4 p_c, undefined4 p_d); // not decompiled yet
    // FUNCTION: GRACHTEN 0x00487910
    // MEDirectInputJoystick::`scalar deleting destructor'
    virtual ~MEDirectInputJoystick();
    CString GetName(); // vtable+0x04
};

// VTABLE: GRACHTEN 0x004ee8f8
class MEDirectInputMouse : public MEMouse {
public:
    MEDirectInputMouse(undefined4 p_a, undefined4 p_b, undefined4 p_c); // not decompiled yet
    // FUNCTION: GRACHTEN 0x00488070
    // MEDirectInputMouse::`scalar deleting destructor'
    virtual ~MEDirectInputMouse();
    CString GetName(); // vtable+0x04
};

#endif // MEINPUT_H
