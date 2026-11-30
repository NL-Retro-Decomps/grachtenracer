#ifndef MEDX5_H
#define MEDX5_H

#include <afx.h>
#include <ddraw.h> // after afx.h, which MFC wants first

#include "decomp.h"
#include "engine/me3dapi.h"

// The 3D API on DirectX 5. The members of the base classes are not known yet,
// so they are padding here.

// MEDXFailed with the DX5 prefix. Name guessed.
inline bool MEDX5Failed(HRESULT p_result, const char* p_where)
{
    if (p_result == DD_OK) {
        return false;
    }
    MEDebugPrint("DX5: Error %x in %s: %s\n", p_result, p_where, FUN_004af0f0(p_result));
    return true;
}

// VTABLE: GRACHTEN 0x004ef0f4
class MEDX5 : public ME3DSWAPI {
public:
    // FUNCTION: GRACHTEN 0x004a6bb0
    // MEDX5::`scalar deleting destructor'
    virtual ~MEDX5();
    void FUN_004a6c30(); // 0x004a6c30, not decompiled yet
    bool FUN_004a8160(); // 0x004a8160, not decompiled yet
    bool VTable0x38();           // vtable+0x38, begins the scene
    bool VTable0x3c();           // vtable+0x3c, ends the scene
    bool VTable0x44(bool p_unk); // vtable+0x44
    CString GetName();                // vtable+0x04
    METexture* CreateTexture();       // vtable+0x34, name guessed
    void VTable0x74(bool p_a, bool p_b); // vtable+0x74, Z function and Z writes
    BOOL VTable0x60();                // vtable+0x60
    HDC GetDC();                      // vtable+0x6c, name guessed
    virtual void ReleaseDC(HDC p_dc); // vtable+0x70, name guessed
    void SetTexture(METexture* p_texture); // vtable+0x84, name guessed

    LPDIRECTDRAW m_ddraw;            // 0x47c, name guessed
    undefined m_unk0x480[0x04];      // 0x480
    LPDIRECTDRAWSURFACE m_surface;   // 0x484, name guessed. GetDC and ReleaseDC go to it; which surface it is (back buffer, primary) is not known yet
    undefined m_unk0x488[0x08];      // 0x488
    IMED3DDevice* m_device;          // 0x490, name guessed
    undefined m_unk0x494[0x7c];      // 0x494
    undefined4 m_unk0x510;           // 0x510, flags: slot 0x60 tests the low 3 bits
};

#endif // MEDX5_H
