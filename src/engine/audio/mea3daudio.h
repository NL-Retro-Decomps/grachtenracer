#ifndef MEA3DAUDIO_H
#define MEA3DAUDIO_H

#include "engine/audio/meaudio.h"

#include <objbase.h> // IUnknown; after afx.h, which MFC wants first

// The audio implementation on Aureal A3D.

// The A3D device, a COM interface. Its real name (from the A3D SDK) is not
// confirmed, so it is named after its use here; only the slots used so far
// are named.
struct IMEA3DDevice : public IUnknown {        // name guessed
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
    virtual HRESULT __stdcall VTable0x34() = 0; // vtable+0x34
    virtual HRESULT __stdcall VTable0x38() = 0; // vtable+0x38
    virtual HRESULT __stdcall VTable0x3c() = 0; // vtable+0x3c
    virtual HRESULT __stdcall VTable0x40() = 0; // vtable+0x40
    virtual HRESULT __stdcall VTable0x44() = 0; // vtable+0x44
    virtual HRESULT __stdcall VTable0x48() = 0; // vtable+0x48
    virtual HRESULT __stdcall VTable0x4c() = 0; // vtable+0x4c
    virtual HRESULT __stdcall VTable0x50() = 0; // vtable+0x50
    virtual HRESULT __stdcall VTable0x54() = 0; // vtable+0x54
    virtual HRESULT __stdcall VTable0x58() = 0; // vtable+0x58
    virtual HRESULT __stdcall VTable0x5c() = 0; // vtable+0x5c
    virtual HRESULT __stdcall VTable0x60() = 0; // vtable+0x60
    virtual HRESULT __stdcall VTable0x64() = 0; // vtable+0x64
    virtual HRESULT __stdcall VTable0x68(float* p_out) = 0;  // vtable+0x68, reads the volume
    virtual HRESULT __stdcall VTable0x6c(undefined4 p_unk) = 0; // vtable+0x6c
};

// VTABLE: GRACHTEN 0x004eee34
// SIZE 0x40
class MEA3DAudioManager : public MEAudioManager {
public:
    CString GetName();                // vtable+0x04
    float GetVolume();                // vtable+0x10
    void VTable0x14(undefined4 p_unk); // vtable+0x14
    void VTable0x1c();                // vtable+0x1c
    void VTable0x20();                // vtable+0x20

    IMEA3DDevice* m_device; // 0x38, name guessed; released in the constructor when starting fails
    undefined4 m_unk0x3c;   // 0x3c
};

#endif // MEA3DAUDIO_H
