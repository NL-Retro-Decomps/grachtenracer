#ifndef MEINPUT_H
#define MEINPUT_H

#include <afx.h>
#include <mmsystem.h>

#include "decomp.h"
#include "engine/me3dapi.h" // MEVector2

// The input devices. The class chain comes from the RTTI. Slot 0x00 is
// probably the destructor; only the matched slots are declared.

// The DirectInput objects behind MEDirectInputJoystick, called through their
// vtables. The names are those of the DirectX SDK (IDirectInput,
// IDirectInputDevice2, IDirectInputEffect); the slots that the game does not
// call are declared without their parameters.
struct IMEDirectInputEffect;
struct MEDeviceInstance;

// DIDFT_OPTIONAL of later DirectInput versions; DINPUT.H of Visual C++ 6.0 is
// DirectInput 5's and does not have it. The data formats below use it.
#define ME_DIDFT_OPTIONAL 0x80000000

struct IMEDirectInputDevice : public IUnknown { // name guessed
    virtual HRESULT __stdcall GetCapabilities() = 0; // vtable+0x0c
    virtual HRESULT __stdcall EnumObjects() = 0; // vtable+0x10
    virtual HRESULT __stdcall GetProperty() = 0; // vtable+0x14
    virtual HRESULT __stdcall SetProperty(REFGUID p_property, const void* p_header) = 0; // vtable+0x18
    virtual HRESULT __stdcall Acquire() = 0;    // vtable+0x1c
    virtual HRESULT __stdcall Unacquire() = 0;  // vtable+0x20
    virtual HRESULT __stdcall GetDeviceState(DWORD p_size, void* p_state) = 0; // vtable+0x24
    virtual HRESULT __stdcall GetDeviceData(DWORD p_size, void* p_data, DWORD* p_count, DWORD p_flags) = 0; // vtable+0x28
    virtual HRESULT __stdcall SetDataFormat(const void* p_format) = 0; // vtable+0x2c
    virtual HRESULT __stdcall SetEventNotification() = 0; // vtable+0x30
    virtual HRESULT __stdcall SetCooperativeLevel(HWND p_hwnd, DWORD p_flags) = 0; // vtable+0x34
    virtual HRESULT __stdcall GetObjectInfo() = 0; // vtable+0x38
    virtual HRESULT __stdcall GetDeviceInfo() = 0; // vtable+0x3c
    virtual HRESULT __stdcall RunControlPanel() = 0; // vtable+0x40
    virtual HRESULT __stdcall Initialize() = 0;                          // vtable+0x44
    virtual HRESULT __stdcall CreateEffect(REFGUID p_guid, const void* p_effect, IMEDirectInputEffect** p_out, IUnknown* p_outer) = 0; // vtable+0x48
    virtual HRESULT __stdcall EnumEffects() = 0; // vtable+0x4c
    virtual HRESULT __stdcall GetEffectInfo() = 0; // vtable+0x50
    virtual HRESULT __stdcall GetForceFeedbackState() = 0; // vtable+0x54
    virtual HRESULT __stdcall SendForceFeedbackCommand() = 0; // vtable+0x58
    virtual HRESULT __stdcall EnumCreatedEffectObjects() = 0; // vtable+0x5c
    virtual HRESULT __stdcall Escape() = 0; // vtable+0x60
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
    LONG m_z;                     // 0x08
    LONG m_rotation[3];           // 0x0c
    LONG m_sliders[2];            // 0x18
    DWORD m_povs[4];              // 0x20, the hat switches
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
    virtual HRESULT __stdcall Initialize() = 0;                          // vtable+0x0c
    virtual HRESULT __stdcall GetEffectGuid() = 0;                       // vtable+0x10
    virtual HRESULT __stdcall GetParameters() = 0;                       // vtable+0x14
    virtual HRESULT __stdcall SetParameters(const void* p_effect, DWORD p_flags) = 0; // vtable+0x18
    virtual HRESULT __stdcall Start(DWORD p_iterations, DWORD p_flags) = 0; // vtable+0x1c
};

// VTABLE: GRACHTEN 0x004ee3c4
class MEInputDevice { // SIZE 0x30
public:
    MEInputDevice();
    // FUNCTION: GRACHTEN 0x0046c100
    // MEInputDevice::`scalar deleting destructor'
    virtual ~MEInputDevice();                  // vtable+0x00

    // The state of the button at p_index, or 0 when the index is outside the
    // table at 0x10. name guessed
    // FUNCTION: GRACHTEN 0x0042c9e0
    unsigned char GetButtonState(int p_index)
    {
        if (p_index < 0 || p_index >= 0x20) {
            return 0;
        }
        return m_buttons[p_index];
    }

    virtual CString GetName() = 0;             // vtable+0x04, name guessed
    virtual bool Read() = 0;                   // vtable+0x08, name guessed: gets the new state
    virtual bool SetActive(bool p_active) = 0; // vtable+0x0c, name guessed: takes or releases the device
    virtual void Clear() = 0;                  // vtable+0x10, name guessed: forgets the state

    bool m_available;          // 0x04, name guessed: false when the device could not be opened
    float m_x;                 // 0x08, name guessed: -0.1 to 0.1 on the keyboard
    float m_y;                 // 0x0c, name guessed
    unsigned char m_buttons[32]; // 0x10, name guessed
};

// The device that has the input; its destructor clears it. name guessed
extern MEInputDevice* g_activeInput;

// In engine/meinputsystem.cpp. name guessed
bool MEReadInput();
bool MEClearInput(); // name guessed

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
    bool Read();                    // vtable+0x08, turns the arrow keys into m_x and m_y

    // The level editor calls IsKeyDown out of line after handling the camera keys. Name guessed.
    // FUNCTION: GRACHTEN 0x0042ca00
    bool IsKeyDown(int p_key) { return m_keysPressed[p_key]; } // name guessed
    void Clear();                   // vtable+0x10, clears both key tables

    unsigned char m_keysHeld[0x100]; // 0x30, name guessed: down now
    bool m_keysPressed[0x100];       // 0x130, name guessed: down now, or pressed since the last read
};

// VTABLE: GRACHTEN 0x004ee438
class MEJoystick : public MEInputDevice {
public:
    MEJoystick();
    // FUNCTION: GRACHTEN 0x004733c0
    // MEJoystick::`scalar deleting destructor'
    virtual ~MEJoystick();
    virtual bool SetForce(float p_x, float p_y); // vtable+0x14, name guessed: pushes the stick with force feedback
};

// VTABLE: GRACHTEN 0x004ee3dc
class MEMouse : public MEInputDevice {
public:
    MEMouse();
    // FUNCTION: GRACHTEN 0x0046c1e0
    // MEMouse::`scalar deleting destructor'
    virtual ~MEMouse();
    virtual void GetPosition(MEVector2& p_pos) = 0; // vtable+0x14, name guessed: the cursor relative to the window

    DWORD m_lastReadTime; // 0x30, name guessed: the mice read at most once per 20 ms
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
    bool Read();                    // vtable+0x08, reads all keys
    bool SetActive(bool p_active);  // vtable+0x0c
    void Clear();                   // vtable+0x10, reads all keys once and drops the result
};

// VTABLE: GRACHTEN 0x004ee888
class MEWindowsJoystick : public MEJoystick {
public:
    MEWindowsJoystick();
    // FUNCTION: GRACHTEN 0x00486db0
    // MEWindowsJoystick::`scalar deleting destructor'
    virtual ~MEWindowsJoystick();
    bool Read();                    // vtable+0x08, reads the joystick
    bool SetActive(bool p_active);  // vtable+0x0c
    CString GetName(); // vtable+0x04
    void Clear() {}                 // vtable+0x10, empty: the linker folded it into 0x00403030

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
    bool Read();                    // vtable+0x08, reads the cursor and puts it back near the middle
    bool SetActive(bool p_active);  // vtable+0x0c, hides and captures the cursor, or shows and frees it
    void Clear() {}                 // vtable+0x10, empty: the linker folded it into 0x00403030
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
    bool Read();                    // vtable+0x08, reads the keys
    bool SetActive(bool p_active);  // vtable+0x0c, acquires or releases the device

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
    bool Read();                    // vtable+0x08, reads the device
    bool SetActive(bool p_active);  // vtable+0x0c, acquires or releases the device
    void Clear() {}                 // vtable+0x10, empty: the linker folded it into 0x00403030
    bool SetForce(float p_x, float p_y); // vtable+0x14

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
    bool Read();                    // vtable+0x08, reads the device
    bool SetActive(bool p_active);  // vtable+0x0c, acquires or releases the device
    void Clear() {}                 // vtable+0x10, empty: the linker folded it into 0x00403030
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
