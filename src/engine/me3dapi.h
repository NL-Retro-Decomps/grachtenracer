#ifndef ME3DAPI_H
#define ME3DAPI_H

#include <afx.h>
#include <ddraw.h> // after afx.h, which MFC wants first

#include "decomp.h"

// The 3D APIs the engine can draw with. The class chain comes from the RTTI:
// ME3DSWAPI sits between ME3DAPI and the ones that draw through a surface
// (GDI, Genesis, DirectX 5). Only the matched slots are declared.

// The object the 3D APIs pass to slot 0x84. Class name not known yet.
class METexture { // name guessed
public:
    undefined m_unk0x00[0x14]; // 0x00
    undefined4 m_handle;       // 0x14, name guessed: passed on to the device
};

// The Direct3D devices behind MED3D and MEDX5, called through their vtables.
// Only the called slots have their arguments filled in.
struct IMED3DDevice : public IUnknown { // name guessed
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
    virtual HRESULT __stdcall VTable0x5c(undefined4, undefined4) = 0; // vtable+0x5c
    virtual HRESULT __stdcall VTable0x60() = 0; // vtable+0x60
    virtual HRESULT __stdcall VTable0x64() = 0; // vtable+0x64
    virtual HRESULT __stdcall VTable0x68() = 0; // vtable+0x68
    virtual HRESULT __stdcall VTable0x6c() = 0; // vtable+0x6c
    virtual HRESULT __stdcall VTable0x70() = 0; // vtable+0x70
    virtual HRESULT __stdcall VTable0x74() = 0; // vtable+0x74
    virtual HRESULT __stdcall VTable0x78() = 0; // vtable+0x78
    virtual HRESULT __stdcall VTable0x7c() = 0; // vtable+0x7c
    virtual HRESULT __stdcall VTable0x80() = 0; // vtable+0x80
    virtual HRESULT __stdcall VTable0x84() = 0; // vtable+0x84
    virtual HRESULT __stdcall VTable0x88() = 0; // vtable+0x88
    virtual HRESULT __stdcall VTable0x8c(undefined4, undefined4) = 0; // vtable+0x8c
};

// VTABLE: GRACHTEN 0x004ee4d0
class ME3DAPI {
public:
    virtual CString GetName() = 0;     // vtable+0x04, name guessed
    void VTable0x2c(undefined4 p_unk); // vtable+0x2c

    undefined m_unk0x04[0x394]; // 0x04
    undefined4 m_unk0x398;      // 0x398
};

class ME3DSWAPI : public ME3DAPI {
};

// 32 bytes MED3D keeps twice (0x548 and 0x568). Name and meaning not known yet.
struct MED3DUnk0x20 { // name guessed
    undefined4 m_unk0x00[8];
};

// VTABLE: GRACHTEN 0x004eea5c
class MED3D : public ME3DAPI {
public:
    CString GetName();         // vtable+0x04
    BOOL VTable0x60();         // vtable+0x60
    HDC GetDC();               // vtable+0x6c, name guessed
    void ReleaseDC(HDC p_dc);  // vtable+0x70, name guessed
    void SetTexture(METexture* p_texture); // vtable+0x84, name guessed
    void VTable0x68();         // vtable+0x68

    undefined m_unk0x39c[0xb0];    // 0x39c
    LPDIRECTDRAWSURFACE m_surface; // 0x44c, name guessed: GetDC and ReleaseDC go to it
    undefined m_unk0x450[0x08];    // 0x450
    IMED3DDevice* m_device;        // 0x458, name guessed
    undefined m_unk0x45c[0x54];    // 0x45c
    undefined4 m_unk0x4b0;         // 0x4b0, flags: slot 0x60 tests the low 3 bits
    undefined m_unk0x4b4[0x94];    // 0x4b4
    MED3DUnk0x20 m_unk0x548;       // 0x548, slot 0x68 copies 0x568 here
    MED3DUnk0x20 m_unk0x568;       // 0x568
};

// VTABLE: GRACHTEN 0x004eef10
class MEGDI : public ME3DSWAPI {
public:
    CString GetName(); // vtable+0x04
    HDC GetDC();       // vtable+0x6c, name guessed

    undefined m_unk0x39c[0xe0]; // 0x39c
    HDC m_dc;                   // 0x47c, name guessed
};

// VTABLE: GRACHTEN 0x004eefb0
class MEGenesis : public ME3DSWAPI {
public:
    CString GetName();                     // vtable+0x04
    void VTable0x74(bool p_a, bool p_b);   // vtable+0x74, clears flag 4 / 8 when true
    void VTable0x78(BOOL p_on);            // vtable+0x78, sets flag 1
    void SetTexture(METexture* p_texture); // vtable+0x84, name guessed

    undefined m_unk0x39c[0x198]; // 0x39c
    undefined4 m_flags;          // 0x534, name guessed
    undefined4 m_texture;        // 0x538, name guessed: the handle of the texture set last
};

// VTABLE: GRACHTEN 0x004ef050
class MEOpenGL : public ME3DAPI {
public:
    CString GetName(); // vtable+0x04
};

#endif // ME3DAPI_H
