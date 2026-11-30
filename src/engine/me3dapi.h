#ifndef ME3DAPI_H
#define ME3DAPI_H

#include <afx.h>
#include <ddraw.h> // after afx.h, which MFC wants first

#include "decomp.h"

// The 3D APIs the engine can draw with. The class chain comes from the RTTI:
// ME3DSWAPI sits between ME3DAPI and the ones that draw through a surface
// (GDI, Genesis, DirectX 5). Only the matched slots are declared.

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

// VTABLE: GRACHTEN 0x004eea5c
class MED3D : public ME3DAPI {
public:
    CString GetName();         // vtable+0x04
    BOOL VTable0x60();         // vtable+0x60
    HDC GetDC();               // vtable+0x6c, name guessed
    void ReleaseDC(HDC p_dc);  // vtable+0x70, name guessed

    undefined m_unk0x39c[0xb0];    // 0x39c
    LPDIRECTDRAWSURFACE m_surface; // 0x44c, name guessed: GetDC and ReleaseDC go to it
    undefined m_unk0x450[0x60];    // 0x450
    undefined4 m_unk0x4b0;         // 0x4b0, flags: slot 0x60 tests the low 3 bits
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
    CString GetName(); // vtable+0x04
};

// VTABLE: GRACHTEN 0x004ef050
class MEOpenGL : public ME3DAPI {
public:
    CString GetName(); // vtable+0x04
};

#endif // ME3DAPI_H
