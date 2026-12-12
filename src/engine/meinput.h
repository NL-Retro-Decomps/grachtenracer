#ifndef MEINPUT_H
#define MEINPUT_H

#include <afx.h>
#include <mmsystem.h>

#include "decomp.h"
#include "engine/me3dapi.h" // MEVector2

// The input devices. The class chain comes from the RTTI. Slot 0x00 is
// probably the destructor; only the matched slots are declared.

// The DirectInput objects behind MEDirectInputJoystick, called through their
// vtables. Only the called slots have names.
struct IMEDirectInputEffect;
struct MEDeviceInstance;

// DIDFT_OPTIONAL of later DirectInput versions; DINPUT.H of Visual C++ 6.0 is
// DirectInput 5's and does not have it. The data formats below use it.
#define ME_DIDFT_OPTIONAL 0x80000000

struct IMEDirectInputDevice : public IUnknown { // name guessed
    virtual HRESULT __stdcall VTable0x0c() = 0; // vtable+0x0c
    virtual HRESULT __stdcall VTable0x10() = 0; // vtable+0x10
    virtual HRESULT __stdcall VTable0x14() = 0; // vtable+0x14
    virtual HRESULT __stdcall SetProperty(REFGUID p_property, const void* p_header) = 0; // vtable+0x18
    virtual HRESULT __stdcall Acquire() = 0;    // vtable+0x1c
    virtual HRESULT __stdcall Unacquire() = 0;  // vtable+0x20
    virtual HRESULT __stdcall GetState(DWORD p_size, void* p_state) = 0; // vtable+0x24
    virtual HRESULT __stdcall GetDeviceData(DWORD p_size, void* p_data, DWORD* p_count, DWORD p_flags) = 0; // vtable+0x28
    virtual HRESULT __stdcall SetDataFormat(const void* p_format) = 0; // vtable+0x2c
    virtual HRESULT __stdcall VTable0x30() = 0; // vtable+0x30
    virtual HRESULT __stdcall SetCooperativeLevel(HWND p_hwnd, DWORD p_flags) = 0; // vtable+0x34
    virtual HRESULT __stdcall VTable0x38() = 0; // vtable+0x38
    virtual HRESULT __stdcall VTable0x3c() = 0; // vtable+0x3c
    virtual HRESULT __stdcall VTable0x40() = 0; // vtable+0x40
    virtual HRESULT __stdcall VTable0x44() = 0; // vtable+0x44
    virtual HRESULT __stdcall CreateEffect(REFGUID p_guid, const void* p_effect, IMEDirectInputEffect** p_out, IUnknown* p_outer) = 0; // vtable+0x48
    virtual HRESULT __stdcall VTable0x4c() = 0; // vtable+0x4c
    virtual HRESULT __stdcall VTable0x50() = 0; // vtable+0x50
    virtual HRESULT __stdcall VTable0x54() = 0; // vtable+0x54
    virtual HRESULT __stdcall VTable0x58() = 0; // vtable+0x58
    virtual HRESULT __stdcall VTable0x5c() = 0; // vtable+0x5c
    virtual HRESULT __stdcall VTable0x60() = 0; // vtable+0x60
    virtual HRESULT __stdcall Poll() = 0;       // vtable+0x64
};

struct IMEDirectInput : public IUnknown { // name guessed
    virtual HRESULT __stdcall CreateDevice(REFGUID p_guid, IUnknown** p_device, IUnknown* p_outer) = 0; // vtable+0x0c
    virtual HRESULT __stdcall EnumDevices(DWORD p_type, BOOL(CALLBACK* p_callback)(const MEDeviceInstance*, void*), void* p_context, DWORD p_flags) = 0; // vtable+0x10
};

// The start of DIDEVICEINSTANCE, as the enumeration callback gets it. name guessed
struct MEDeviceInstance {
    DWORD m_size;       // 0x00
    GUID m_instance;    // 0x04
};

// What a DirectInput joystick reports, the layout of DIJOYSTATE. name guessed
struct MEJoystickState {
    LONG m_x;                     // 0x00
    LONG m_y;                     // 0x04
    LONG m_unk0x08[10];           // 0x08
    unsigned char m_buttons[32];  // 0x30
};

// What a DirectInput mouse reports, the layout of DIMOUSESTATE. name guessed
struct MEMouseState {
    LONG m_x;                     // 0x00
    LONG m_y;                     // 0x04
    LONG m_z;                     // 0x08
    unsigned char m_buttons[4];   // 0x0c
};

struct IMEDirectInputEffect : public IUnknown { // name guessed
    virtual HRESULT __stdcall VTable0x0c() = 0;                          // vtable+0x0c
    virtual HRESULT __stdcall VTable0x10() = 0;                          // vtable+0x10
    virtual HRESULT __stdcall VTable0x14() = 0;                          // vtable+0x14
    virtual HRESULT __stdcall SetParameters(const void* p_effect, DWORD p_flags) = 0; // vtable+0x18
    virtual HRESULT __stdcall Start(DWORD p_iterations, DWORD p_flags) = 0; // vtable+0x1c
};

// VTABLE: GRACHTEN 0x004ee3c4
class MEInputDevice { // SIZE 0x30
public:
    MEInputDevice();
    // The original inlines the destructor into this one; ours calls it.
    // FUNCTION: GRACHTEN 0x0046c100
    // MEInputDevice::`scalar deleting destructor'
    virtual ~MEInputDevice();                  // vtable+0x00

    // The state of the button at p_index, or 0 when the index is outside the
    // table at 0x10. name guessed
    unsigned char GetButtonState(int p_index); // 0x0042c9e0, name guessed

    virtual CString GetName() = 0;             // vtable+0x04, name guessed
    virtual bool VTable0x08() = 0;             // vtable+0x08, reads the device
    virtual bool VTable0x0c(bool p_on) = 0;    // vtable+0x0c
    virtual void VTable0x10() = 0;             // vtable+0x10

    bool m_unk0x04;            // 0x04
    float m_x;                 // 0x08, name guessed: -0.1 to 0.1 on the keyboard
    float m_y;                 // 0x0c, name guessed
    unsigned char m_buttons[32]; // 0x10, name guessed
};

// The device that has the input; its destructor clears it. name guessed
extern MEInputDevice* g_unk0x5226d4;

// In engine/meinputsystem.cpp. name guessed
bool MEReadInput();

bool MEInitialize(); // name guessed

// In engine/meinputsystem.cpp: drops the world, the devices, the audio
// manager and the game. name guessed
void MEShutdown();
void MEShutdown3D();

// VTABLE: GRACHTEN 0x004ee420
class MEKeyboard : public MEInputDevice {
public:
    MEKeyboard();
    // FUNCTION: GRACHTEN 0x00473250
    // MEKeyboard::`scalar deleting destructor'
    virtual ~MEKeyboard();
    bool VTable0x08(); // vtable+0x08, turns the arrow keys into m_x and m_y

    // The level editor's huge VTable0x14 keeps this out of line (0x0042ca00);
    // the holder in mekeyboard.cpp keeps our copy. name guessed
    // FUNCTION: GRACHTEN 0x0042ca00
    unsigned char IsKeyDown(int p_key) { return m_unk0x130[p_key]; } // name guessed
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
    virtual bool VTable0x14(float p_x, float p_y); // vtable+0x14, pushes the stick with force feedback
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

// How far the mice move per count. name guessed
extern float g_mouseScale;

// How far an arrow key moves the axis. name guessed
extern float g_keyStep;

// The joystick and the Windows keyboard scale their axes by it. name guessed
extern float g_axisScale;

// VTABLE: GRACHTEN 0x004ee870
class MEWindowsKeyboard : public MEKeyboard {
public:
    MEWindowsKeyboard();
    // FUNCTION: GRACHTEN 0x00486bf0
    // MEWindowsKeyboard::`scalar deleting destructor'
    virtual ~MEWindowsKeyboard();
    CString GetName();             // vtable+0x04
    bool VTable0x08();             // vtable+0x08, reads all keys
    bool VTable0x0c(bool p_on);    // vtable+0x0c
    void VTable0x10();             // vtable+0x10, reads all keys once and drops the result
};

// VTABLE: GRACHTEN 0x004ee888
class MEWindowsJoystick : public MEJoystick {
public:
    MEWindowsJoystick(); // not decompiled yet
    // FUNCTION: GRACHTEN 0x00486db0
    // MEWindowsJoystick::`scalar deleting destructor'
    virtual ~MEWindowsJoystick();
    bool VTable0x08();                 // vtable+0x08, reads the joystick
    bool VTable0x0c(bool p_on);        // vtable+0x0c
    CString GetName(); // vtable+0x04
    void VTable0x10() {} // vtable+0x10, empty: the linker folded it into 0x00403030

    JOYCAPS m_caps;     // 0x30, name guessed
    UINT m_id;          // 0x1c4, name guessed: the joystick number
    MMRESULT m_result;  // 0x1c8, name guessed: of the last read
};

// VTABLE: GRACHTEN 0x004ee8a4
class MEWindowsMouse : public MEMouse {
public:
    MEWindowsMouse(HWND p_hwnd);
    // FUNCTION: GRACHTEN 0x00487040
    // MEWindowsMouse::`scalar deleting destructor'
    virtual ~MEWindowsMouse();
    CString GetName(); // vtable+0x04
    bool VTable0x08(); // vtable+0x08, reads the cursor and puts it back near the middle
    bool VTable0x0c(bool p_on); // vtable+0x0c, hides and captures the cursor, or shows and frees it
    void VTable0x10() {} // vtable+0x10, empty: the linker folded it into 0x00403030
    void GetPosition(MEVector2& p_pos); // vtable+0x14

    HWND m_hwnd;     // 0x34, name guessed
    LONG m_lastX;    // 0x38, name guessed: where the cursor was put
    LONG m_lastY;    // 0x3c, name guessed
    LONG m_centerX;  // 0x40, name guessed
    LONG m_centerY;  // 0x44, name guessed
};

// VTABLE: GRACHTEN 0x004ee8c0
class MEDirectInputKeyboard : public MEKeyboard {
public:
    MEDirectInputKeyboard(HWND p_hwnd, HINSTANCE p_instance, bool p_exclusive); // p_exclusive name guessed
    // FUNCTION: GRACHTEN 0x00487470
    // MEDirectInputKeyboard::`scalar deleting destructor'
    virtual ~MEDirectInputKeyboard();
    CString GetName(); // vtable+0x04
    bool VTable0x08(); // vtable+0x08, reads the keys
    bool VTable0x0c(bool p_on); // vtable+0x0c, acquires or releases the device

    bool Init(bool p_exclusive); // name guessed: makes the device

    HMODULE m_library;              // 0x230, name guessed: freed by the destructor
    IMEDirectInput* m_input;        // 0x234, name guessed
    IMEDirectInputDevice* m_device; // 0x238, name guessed
    HWND m_hwnd;                    // 0x23c, name guessed
    HRESULT m_result;               // 0x240, name guessed: of the last call
};

// VTABLE: GRACHTEN 0x004ee8d8
class MEDirectInputJoystick : public MEJoystick {
public:
    MEDirectInputJoystick(HWND p_hwnd, HINSTANCE p_instance, bool p_forceFeedback, bool p_exclusive); // names guessed
    // FUNCTION: GRACHTEN 0x00487910
    // MEDirectInputJoystick::`scalar deleting destructor'
    virtual ~MEDirectInputJoystick();
    CString GetName(); // vtable+0x04
    bool VTable0x08(); // vtable+0x08, reads the device
    bool VTable0x0c(bool p_on); // vtable+0x0c, acquires or releases the device
    void VTable0x10() {} // vtable+0x10, empty: the linker folded it into 0x00403030
    bool VTable0x14(float p_x, float p_y); // vtable+0x14

    bool Init(bool p_exclusive); // name guessed: finds and sets up the device
    bool CheckResult(HRESULT p_result, const char* p_function); // name guessed
    // name guessed: opens the first joystick DirectInput finds
    static BOOL CALLBACK EnumDevice(const MEDeviceInstance* p_instance, void* p_context);

    HMODULE m_library;             // 0x30, name guessed: freed by the destructor
    IMEDirectInputEffect* m_effect; // 0x34, name guessed: started when the device is acquired
    IMEDirectInput* m_input;       // 0x38, name guessed
    IMEDirectInputDevice* m_device; // 0x3c, name guessed
    bool m_forceFeedback;          // 0x40, name guessed: Init asks for a force feedback joystick and makes an effect
    HWND m_hwnd;                   // 0x44, name guessed
    HRESULT m_result;              // 0x48, name guessed: of the last call
};

// VTABLE: GRACHTEN 0x004ee8f8
class MEDirectInputMouse : public MEMouse {
public:
    MEDirectInputMouse(HWND p_hwnd, HINSTANCE p_instance, bool p_exclusive); // p_exclusive name guessed
    // FUNCTION: GRACHTEN 0x00488070
    // MEDirectInputMouse::`scalar deleting destructor'
    virtual ~MEDirectInputMouse();
    CString GetName(); // vtable+0x04
    bool VTable0x08();                  // vtable+0x08, reads the device
    bool VTable0x0c(bool p_on);         // vtable+0x0c, acquires or releases the device
    void VTable0x10() {} // vtable+0x10, empty: the linker folded it into 0x00403030
    void GetPosition(MEVector2& p_pos); // vtable+0x14

    bool Init(bool p_exclusive);                                // name guessed: makes the device
    bool CheckResult(HRESULT p_result, const char* p_function); // name guessed

    HRESULT m_result;               // 0x34, name guessed: of the last read
    HWND m_hwnd;                    // 0x38, name guessed
    HMODULE m_library;              // 0x3c, name guessed: freed by the destructor
    IMEDirectInput* m_input;        // 0x40, name guessed
    IMEDirectInputDevice* m_device; // 0x44, name guessed
};

#endif // MEINPUT_H
