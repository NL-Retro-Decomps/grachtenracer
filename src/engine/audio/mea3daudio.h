#ifndef MEA3DAUDIO_H
#define MEA3DAUDIO_H

#include "engine/audio/meaudio.h"

#include <objbase.h> // IUnknown; after afx.h, which MFC wants first

// The audio implementation on Aureal A3D.

// The A3D device, a COM interface. Its real name (from the A3D SDK) is not
// confirmed, so it is named after its use here; only the slots used so far
// are named.
struct IMEA3DSource;

// What the device reports about the sound hardware. name guessed
struct MEA3DHardwareCaps { // SIZE 0x24
    DWORD m_size;          // 0x00
    DWORD m_flags;         // 0x04
    DWORD m_unk0x08[6];    // 0x08
    DWORD m_unk0x20;       // 0x20, zero when there is no hardware
};

struct IMEA3DDevice : public IUnknown {        // name guessed
    virtual HRESULT __stdcall VTable0x0c() = 0; // vtable+0x0c
    virtual HRESULT __stdcall VTable0x10() = 0; // vtable+0x10
    virtual HRESULT __stdcall VTable0x14() = 0; // vtable+0x14
    virtual HRESULT __stdcall VTable0x18() = 0; // vtable+0x18
    virtual HRESULT __stdcall VTable0x1c() = 0; // vtable+0x1c
    virtual HRESULT __stdcall VTable0x20() = 0; // vtable+0x20
    virtual HRESULT __stdcall VTable0x24() = 0; // vtable+0x24
    virtual HRESULT __stdcall VTable0x28() = 0; // vtable+0x28
    virtual HRESULT __stdcall VTable0x2c(MEA3DHardwareCaps* p_caps) = 0; // vtable+0x2c, reads the hardware caps
    virtual HRESULT __stdcall VTable0x30() = 0; // vtable+0x30
    virtual HRESULT __stdcall VTable0x34() = 0; // vtable+0x34
    virtual HRESULT __stdcall VTable0x38() = 0; // vtable+0x38
    virtual HRESULT __stdcall VTable0x3c(GUID* p_driver, DWORD p_features, DWORD p_quality) = 0; // vtable+0x3c, starts the device
    virtual HRESULT __stdcall VTable0x40() = 0; // vtable+0x40
    virtual HRESULT __stdcall VTable0x44(DWORD p_flags, IMEA3DSource** p_source) = 0; // vtable+0x44, makes a source
    virtual HRESULT __stdcall VTable0x48(IMEA3DSource* p_source, IMEA3DSource** p_copy) = 0; // vtable+0x48, copies a source
    virtual HRESULT __stdcall VTable0x4c() = 0; // vtable+0x4c
    virtual HRESULT __stdcall VTable0x50() = 0; // vtable+0x50
    virtual HRESULT __stdcall VTable0x54() = 0; // vtable+0x54
    virtual HRESULT __stdcall VTable0x58() = 0; // vtable+0x58
    virtual HRESULT __stdcall VTable0x5c(DWORD) = 0; // vtable+0x5c, set at the end of starting
    virtual HRESULT __stdcall VTable0x60() = 0; // vtable+0x60
    virtual HRESULT __stdcall VTable0x64(float p_volume) = 0; // vtable+0x64, sets the volume
    virtual HRESULT __stdcall VTable0x68(float* p_out) = 0;  // vtable+0x68, reads the volume
    virtual HRESULT __stdcall VTable0x6c(undefined4 p_unk) = 0; // vtable+0x6c
    virtual HRESULT __stdcall VTable0x70() = 0; // vtable+0x70
    virtual HRESULT __stdcall VTable0x74() = 0; // vtable+0x74
    virtual HRESULT __stdcall VTable0x78() = 0; // vtable+0x78
    virtual HRESULT __stdcall VTable0x7c() = 0; // vtable+0x7c
    virtual HRESULT __stdcall VTable0x80() = 0; // vtable+0x80
    virtual HRESULT __stdcall VTable0x84() = 0; // vtable+0x84
    virtual HRESULT __stdcall VTable0x88() = 0; // vtable+0x88
    virtual HRESULT __stdcall VTable0x8c() = 0; // vtable+0x8c
    virtual HRESULT __stdcall VTable0x90() = 0; // vtable+0x90
    virtual HRESULT __stdcall VTable0x94() = 0; // vtable+0x94
    virtual HRESULT __stdcall VTable0x98() = 0; // vtable+0x98
    virtual HRESULT __stdcall VTable0x9c() = 0; // vtable+0x9c
    virtual HRESULT __stdcall VTable0xa0() = 0; // vtable+0xa0, the manager's destructor calls it before letting go
    virtual HRESULT __stdcall VTable0xa4() = 0; // vtable+0xa4
    virtual HRESULT __stdcall VTable0xa8(undefined4, undefined4, undefined4, HWND p_hwnd, DWORD) = 0; // vtable+0xa8, starts the device for the window
    virtual HRESULT __stdcall VTable0xac() = 0; // vtable+0xac
    virtual HRESULT __stdcall VTable0xb0() = 0; // vtable+0xb0
    virtual HRESULT __stdcall VTable0xb4(DWORD* p_length, DWORD*) = 0; // vtable+0xb4, reads the streaming buffer length
    virtual HRESULT __stdcall VTable0xb8(DWORD p_length, DWORD) = 0; // vtable+0xb8, sets the streaming buffer length
};

// The A3D sound buffer behind a 3D source. Only the slots it calls have their
// arguments filled in.
struct IMEA3DSource : public IUnknown { // name guessed
    virtual HRESULT __stdcall VTable0x0c() = 0; // vtable+0x0c
    virtual HRESULT __stdcall VTable0x10() = 0; // vtable+0x10
    virtual HRESULT __stdcall VTable0x14() = 0; // vtable+0x14
    virtual HRESULT __stdcall VTable0x18() = 0; // vtable+0x18
    virtual HRESULT __stdcall VTable0x1c() = 0; // vtable+0x1c
    virtual HRESULT __stdcall VTable0x20() = 0; // vtable+0x20
    virtual HRESULT __stdcall VTable0x24() = 0; // vtable+0x24
    virtual HRESULT __stdcall VTable0x28() = 0; // vtable+0x28
    virtual HRESULT __stdcall VTable0x2c() = 0; // vtable+0x2c
    virtual HRESULT __stdcall VTable0x30() = 0; // vtable+0x30
    virtual HRESULT __stdcall VTable0x34(DWORD) = 0; // vtable+0x34
    virtual HRESULT __stdcall VTable0x38() = 0; // vtable+0x38
    virtual HRESULT __stdcall VTable0x3c() = 0; // vtable+0x3c
    virtual HRESULT __stdcall VTable0x40(undefined4) = 0; // vtable+0x40
    virtual HRESULT __stdcall VTable0x44() = 0; // vtable+0x44
    virtual HRESULT __stdcall VTable0x48() = 0; // vtable+0x48
    virtual HRESULT __stdcall VTable0x4c() = 0; // vtable+0x4c
    virtual HRESULT __stdcall VTable0x50(float, float, float) = 0; // vtable+0x50
    virtual HRESULT __stdcall VTable0x54(float*, float*, float*) = 0; // vtable+0x54, reads the position
    virtual HRESULT __stdcall VTable0x58() = 0; // vtable+0x58
    virtual HRESULT __stdcall VTable0x5c() = 0; // vtable+0x5c
    virtual HRESULT __stdcall VTable0x60() = 0; // vtable+0x60
    virtual HRESULT __stdcall VTable0x64() = 0; // vtable+0x64
    virtual HRESULT __stdcall VTable0x68() = 0; // vtable+0x68
    virtual HRESULT __stdcall VTable0x6c() = 0; // vtable+0x6c
    virtual HRESULT __stdcall VTable0x70(float, float, float, float, float, float) = 0; // vtable+0x70
    virtual HRESULT __stdcall VTable0x74() = 0; // vtable+0x74
    virtual HRESULT __stdcall VTable0x78() = 0; // vtable+0x78
    virtual HRESULT __stdcall VTable0x7c() = 0; // vtable+0x7c
    virtual HRESULT __stdcall VTable0x80(float, float, float) = 0; // vtable+0x80
    virtual HRESULT __stdcall VTable0x84() = 0; // vtable+0x84
    virtual HRESULT __stdcall VTable0x88() = 0; // vtable+0x88
    virtual HRESULT __stdcall VTable0x8c() = 0; // vtable+0x8c
    virtual HRESULT __stdcall VTable0x90() = 0; // vtable+0x90
    virtual HRESULT __stdcall VTable0x94() = 0; // vtable+0x94
    virtual HRESULT __stdcall VTable0x98(undefined4, undefined4, BOOL) = 0; // vtable+0x98
    virtual HRESULT __stdcall VTable0x9c() = 0; // vtable+0x9c
    virtual HRESULT __stdcall VTable0xa0(float p_gain) = 0; // vtable+0xa0, p_gain name guessed
    virtual HRESULT __stdcall VTable0xa4() = 0; // vtable+0xa4
    virtual HRESULT __stdcall VTable0xa8(float) = 0; // vtable+0xa8
    virtual HRESULT __stdcall VTable0xac(float*) = 0; // vtable+0xac
    virtual HRESULT __stdcall VTable0xb0(float) = 0; // vtable+0xb0
    virtual HRESULT __stdcall VTable0xb4() = 0; // vtable+0xb4
    virtual HRESULT __stdcall VTable0xb8(float) = 0; // vtable+0xb8
    virtual HRESULT __stdcall VTable0xbc() = 0; // vtable+0xbc
    virtual HRESULT __stdcall VTable0xc0() = 0; // vtable+0xc0
    virtual HRESULT __stdcall VTable0xc4() = 0; // vtable+0xc4
    virtual HRESULT __stdcall VTable0xc8(undefined4) = 0; // vtable+0xc8
    virtual HRESULT __stdcall VTable0xcc() = 0; // vtable+0xcc
    virtual HRESULT __stdcall VTable0xd0() = 0; // vtable+0xd0
    virtual HRESULT __stdcall VTable0xd4() = 0; // vtable+0xd4
    virtual HRESULT __stdcall VTable0xd8() = 0; // vtable+0xd8
    virtual HRESULT __stdcall VTable0xdc() = 0; // vtable+0xdc
    virtual HRESULT __stdcall VTable0xe0(DWORD* p_status) = 0; // vtable+0xe0, reads the play status
    virtual HRESULT __stdcall VTable0xe4(DWORD p_count, float* p_values) = 0; // vtable+0xe4, sets the pan
    virtual HRESULT __stdcall VTable0xe8() = 0; // vtable+0xe8
    virtual HRESULT __stdcall VTable0xec() = 0; // vtable+0xec
    virtual HRESULT __stdcall VTable0xf0() = 0; // vtable+0xf0
    virtual HRESULT __stdcall VTable0xf4() = 0; // vtable+0xf4
    virtual HRESULT __stdcall VTable0xf8() = 0; // vtable+0xf8
    virtual HRESULT __stdcall VTable0xfc() = 0; // vtable+0xfc
    virtual HRESULT __stdcall VTable0x100() = 0; // vtable+0x100
    virtual HRESULT __stdcall VTable0x104() = 0; // vtable+0x104
    virtual HRESULT __stdcall VTable0x108() = 0; // vtable+0x108
    virtual HRESULT __stdcall VTable0x10c() = 0; // vtable+0x10c
    virtual HRESULT __stdcall VTable0x110() = 0; // vtable+0x110
    virtual HRESULT __stdcall VTable0x114() = 0; // vtable+0x114
    virtual HRESULT __stdcall VTable0x118() = 0; // vtable+0x118
    virtual HRESULT __stdcall VTable0x11c() = 0; // vtable+0x11c
    virtual HRESULT __stdcall VTable0x120() = 0; // vtable+0x120
    virtual HRESULT __stdcall VTable0x124() = 0; // vtable+0x124
    virtual HRESULT __stdcall VTable0x128() = 0; // vtable+0x128
    virtual HRESULT __stdcall VTable0x12c() = 0; // vtable+0x12c
    virtual HRESULT __stdcall VTable0x130(const char* p_file, DWORD p_flags) = 0; // vtable+0x130, loads a sound file
};

// The A3D listener object.
struct IMEA3DListener : public IUnknown { // name guessed
    virtual HRESULT __stdcall VTable0x0c(float, float, float) = 0; // vtable+0x0c
    virtual HRESULT __stdcall VTable0x10() = 0; // vtable+0x10
    virtual HRESULT __stdcall VTable0x14() = 0; // vtable+0x14
    virtual HRESULT __stdcall VTable0x18() = 0; // vtable+0x18
    virtual HRESULT __stdcall VTable0x1c() = 0; // vtable+0x1c
    virtual HRESULT __stdcall VTable0x20() = 0; // vtable+0x20
    virtual HRESULT __stdcall VTable0x24() = 0; // vtable+0x24
    virtual HRESULT __stdcall VTable0x28() = 0; // vtable+0x28
    virtual HRESULT __stdcall VTable0x2c(float, float, float, float, float, float) = 0; // vtable+0x2c
    virtual HRESULT __stdcall VTable0x30() = 0; // vtable+0x30
    virtual HRESULT __stdcall VTable0x34() = 0; // vtable+0x34
    virtual HRESULT __stdcall VTable0x38() = 0; // vtable+0x38
    virtual HRESULT __stdcall VTable0x3c(float, float, float) = 0; // vtable+0x3c
};

// The A3D class and interface IDs, in mea3daudio.cpp. Names guessed after the
// A3D SDK; the messages call the device interface IID_IA3d5.
extern const GUID CLSID_A3dApi;
extern const GUID IID_IA3d5;
extern const GUID IID_IA3dListener;

// Helpers of the A3D SDK, compiled into the game; see ia3dutil.cpp.
HRESULT A3dRegister();    // name guessed
int A3dDetectHardware();  // name guessed: 0 none, 1 A3D, 2 generic audio hardware

// VTABLE: GRACHTEN 0x004eee6c
// SIZE 0x08
class MEA3DListener : public MEListener {
public:
    // FUNCTION: GRACHTEN 0x004a47c0
    // MEA3DListener::`scalar deleting destructor'
    virtual ~MEA3DListener();
    MEA3DListener(IMEA3DListener* p_listener) { m_listener = p_listener; }

    void SetPosition(float p_x, float p_y, float p_z);                                  // vtable+0x04
    void VTable0x08(float p_a, float p_b, float p_c, float p_d, float p_e, float p_f); // vtable+0x08
    void SetVelocity(float p_x, float p_y, float p_z);                                  // vtable+0x0c

    IMEA3DListener* m_listener; // 0x04, name guessed; the manager passes its member at 0x3c
};

// VTABLE: GRACHTEN 0x004eee34
// SIZE 0x40
class MEA3DAudioManager : public MEAudioManager {
public:
    // FUNCTION: GRACHTEN 0x004a39a0
    // MEA3DAudioManager::`scalar deleting destructor'
    MEA3DAudioManager(HWND p_hwnd, const char* p_configFile);
    virtual ~MEA3DAudioManager();
    CString GetName();                // vtable+0x04
    MEListener* GetListener();        // vtable+0x08
    void SetVolume(float p_volume);   // vtable+0x0c
    float GetVolume();                // vtable+0x10
    void VTable0x14(undefined4 p_unk); // vtable+0x14
    void VTable0x1c();                // vtable+0x1c
    void VTable0x20();                // vtable+0x20
    ME3DAudioSource* Create3DSource(const char* p_name, MEObject* p_object); // vtable+0x24
    ME3DAudioSource* Clone3DSource(ME3DAudioSource* p_source, MEObject* p_object); // vtable+0x28
    MEStereoAudioSource* CreateStereoSource(const char* p_name, MEObject* p_object, bool p_unk); // vtable+0x2c
    MEStereoAudioSource* CloneStereoSource(MEStereoAudioSource* p_source, MEObject* p_object); // vtable+0x30

    HRESULT Init(HWND p_hwnd); // name guessed: starts A3D for the window

    IMEA3DDevice* m_device; // 0x38, name guessed; released in the constructor when starting fails
    IMEA3DListener* m_unk0x3c; // 0x3c, handed to the listener
};

// The class chain comes from the RTTI. Only the destructor is declared so far.
// VTABLE: GRACHTEN 0x004eeed4
class MEA3DStereoAudioSource : public MEStereoAudioSource {
public:
    MEA3DStereoAudioSource(MEA3DStereoAudioSource* p_source, MEObject* p_object); // a copy that plays for p_object
    MEA3DStereoAudioSource(const char* p_name, MEObject* p_object, bool p_unk); // p_unk adds flag 4 to the device's flag 1
    bool SetName(const char* p_name);  // vtable+0x04
    void SetPan(float p_left, float p_right); // vtable+0x34
    // FUNCTION: GRACHTEN 0x004a4050
    // MEA3DStereoAudioSource::`scalar deleting destructor'
    virtual ~MEA3DStereoAudioSource();
    void VTable0x0c(undefined4 p_unk); // vtable+0x0c
    void VTable0x10(float p_volume); // vtable+0x10
    void VTable0x14(float p_pitch);    // vtable+0x14, name guessed
    float VTable0x18();                // vtable+0x18
    void VTable0x1c(bool p_on);        // vtable+0x1c
    bool IsPlaying();                  // vtable+0x20
    void VTable0x24();                 // vtable+0x24
    void VTable0x28(undefined4 p_unk); // vtable+0x28

    IMEA3DSource* m_source; // 0x10, name guessed
};

// GLOBAL: GRACHTEN 0x005115b0
// ??_R0?AVMEA3DStereoAudioSource@@@8

// GLOBAL: GRACHTEN 0x00511588
// ??_R0?AVMEA3D3DAudioSource@@@8

// VTABLE: GRACHTEN 0x004eee80
class MEA3D3DAudioSource : public ME3DAudioSource {
public:
    MEA3D3DAudioSource(const char* p_name, MEObject* p_object);
    bool SetName(const char* p_name); // vtable+0x04
    MEA3D3DAudioSource(MEA3D3DAudioSource* p_source, MEObject* p_object); // a copy that plays for p_object
    // FUNCTION: GRACHTEN 0x004a4410
    // MEA3D3DAudioSource::`scalar deleting destructor'
    virtual ~MEA3D3DAudioSource();
    void VTable0x0c(undefined4 p_unk); // vtable+0x0c
    void VTable0x10(float p_volume); // vtable+0x10
    void VTable0x14(float p_pitch);    // vtable+0x14, name guessed
    float VTable0x18();                // vtable+0x18
    void VTable0x1c(bool p_on);        // vtable+0x1c
    bool IsPlaying();                  // vtable+0x20
    void VTable0x24();                 // vtable+0x24
    void VTable0x28(undefined4 p_unk); // vtable+0x28
    void SetPosition(float p_x, float p_y, float p_z);                                  // vtable+0x34
    void GetPosition(MEVector3& p_position);                                            // vtable+0x38
    void VTable0x3c(float p_a, float p_b, float p_c, float p_d, float p_e, float p_f); // vtable+0x3c
    void SetVelocity(float p_x, float p_y, float p_z);                                  // vtable+0x40
    void VTable0x44(float p_value);                                                     // vtable+0x44
    void VTable0x48(undefined4 p_a, undefined4 p_b, bool p_c);                          // vtable+0x48
    void VTable0x4c(float p_value);                                                     // vtable+0x4c

    IMEA3DSource* m_source; // 0x10, name guessed
};

inline MEA3D3DAudioSource::MEA3D3DAudioSource(MEA3D3DAudioSource* p_source, MEObject* p_object)
    : ME3DAudioSource(p_source, p_object)
{
    m_source = NULL;
    MEA3DAudioManager* manager = (MEA3DAudioManager*) g_audioManager;
    if (manager && manager->m_device) {
        manager->m_device->VTable0x48(p_source->m_source, &m_source);
    }
}


// The same shape as MEA3D3DAudioSource's copy; slot 0x30 of the manager inlines it.
inline MEA3DStereoAudioSource::MEA3DStereoAudioSource(MEA3DStereoAudioSource* p_source, MEObject* p_object)
    : MEStereoAudioSource(p_source, p_object)
{
    m_source = NULL;
    MEA3DAudioManager* manager = (MEA3DAudioManager*) g_audioManager;
    if (manager && manager->m_device) {
        manager->m_device->VTable0x48(p_source->m_source, &m_source);
    }
}

#endif // MEA3DAUDIO_H
