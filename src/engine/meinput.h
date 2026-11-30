#ifndef MEINPUT_H
#define MEINPUT_H

#include <afx.h>

#include "decomp.h"
#include "engine/me3dapi.h" // MEVector2

// The input devices. The class chain comes from the RTTI. Slot 0x00 is
// probably the destructor; only the matched slots are declared.

// VTABLE: GRACHTEN 0x004ee3c4
class MEInputDevice { // SIZE 0x30
public:
    MEInputDevice();
    // The original inlines the destructor into this one; ours calls it.
    // FUNCTION: GRACHTEN 0x0046c100
    // MEInputDevice::`scalar deleting destructor'
    virtual ~MEInputDevice();                  // vtable+0x00
    virtual CString GetName() = 0;             // vtable+0x04, name guessed
    virtual void VTable0x08() = 0;             // vtable+0x08, arguments not known yet
    virtual bool VTable0x0c(undefined4) = 0;   // vtable+0x0c
    virtual void VTable0x10() = 0;             // vtable+0x10

    bool m_unk0x04;            // 0x04
    undefined4 m_unk0x08;      // 0x08
    undefined4 m_unk0x0c;      // 0x0c
    undefined4 m_unk0x10[8];   // 0x10
};

// The device that has the input; its destructor clears it. name guessed
extern MEInputDevice* g_unk0x5226d4;

// VTABLE: GRACHTEN 0x004ee420
class MEKeyboard : public MEInputDevice {
public:
    MEKeyboard();
    // FUNCTION: GRACHTEN 0x00473250
    // MEKeyboard::`scalar deleting destructor'
    virtual ~MEKeyboard();
    void VTable0x08(); // vtable+0x08, 0x004732c0
    void VTable0x10(); // vtable+0x10, clears both key tables

    unsigned char m_unk0x30[0x100];  // 0x30
    unsigned char m_unk0x130[0x100]; // 0x130
};

// VTABLE: GRACHTEN 0x004ee438
class MEJoystick : public MEInputDevice {
public:
    MEJoystick();
    // FUNCTION: GRACHTEN 0x004733c0
    // MEJoystick::`scalar deleting destructor'
    virtual ~MEJoystick();
    virtual bool VTable0x14(undefined4 p_a, undefined4 p_b); // vtable+0x14
};

// VTABLE: GRACHTEN 0x004ee3dc
class MEMouse : public MEInputDevice {
public:
    MEMouse();
    // FUNCTION: GRACHTEN 0x0046c1e0
    // MEMouse::`scalar deleting destructor'
    virtual ~MEMouse();
    virtual void GetPosition(MEVector2& p_pos) = 0; // vtable+0x14, name guessed: the cursor relative to the window

    undefined4 m_unk0x30; // 0x30
};

// The one keyboard, joystick and mouse: a new one deletes the old one.
// names guessed
extern MEKeyboard* g_keyboard;
extern MEJoystick* g_joystick;
extern MEMouse* g_mouse;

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
    bool VTable0x0c(undefined4 p_unk); // vtable+0x0c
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
    void GetPosition(MEVector2& p_pos); // vtable+0x14

    HWND m_hwnd; // 0x34, name guessed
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
    void GetPosition(MEVector2& p_pos); // vtable+0x14

    undefined4 m_unk0x34; // 0x34
    HWND m_hwnd;          // 0x38, name guessed
};

#endif // MEINPUT_H
