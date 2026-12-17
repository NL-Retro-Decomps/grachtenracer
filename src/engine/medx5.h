#ifndef MEDX5_H
#define MEDX5_H

#include <afx.h>
#include <ddraw.h> // after afx.h, which MFC wants first
#include <d3dtypes.h>
#include <d3dcaps.h>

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

// The Direct3D device behind MEDX5, called through its vtable. Only the called
// slots have their arguments filled in. name guessed
struct IMEDX5Viewport;

struct IMEDX5Device : public IUnknown {
    virtual HRESULT __stdcall GetCaps(D3DDEVICEDESC* p_hardware, D3DDEVICEDESC* p_software) = 0; // vtable+0x0c
    virtual HRESULT __stdcall VTable0x10() = 0; // vtable+0x10
    virtual HRESULT __stdcall VTable0x14() = 0; // vtable+0x14
    virtual HRESULT __stdcall AddViewport(IMEDX5Viewport* p_viewport) = 0; // vtable+0x18
    virtual HRESULT __stdcall VTable0x1c() = 0; // vtable+0x1c
    virtual HRESULT __stdcall VTable0x20() = 0; // vtable+0x20
    virtual HRESULT __stdcall EnumTextureFormats(HRESULT(WINAPI* p_callback)(DDSURFACEDESC*, void*), void* p_context) = 0; // vtable+0x24
    virtual HRESULT __stdcall VTable0x28() = 0; // vtable+0x28, begins the scene
    virtual HRESULT __stdcall VTable0x2c() = 0; // vtable+0x2c, ends the scene
    virtual HRESULT __stdcall VTable0x30() = 0; // vtable+0x30
    virtual HRESULT __stdcall SetCurrentViewport(IMEDX5Viewport* p_viewport) = 0; // vtable+0x34
    virtual HRESULT __stdcall VTable0x38() = 0; // vtable+0x38
    virtual HRESULT __stdcall VTable0x3c() = 0; // vtable+0x3c
    virtual HRESULT __stdcall VTable0x40() = 0; // vtable+0x40
    virtual HRESULT __stdcall VTable0x44() = 0; // vtable+0x44
    virtual HRESULT __stdcall VTable0x48() = 0; // vtable+0x48
    virtual HRESULT __stdcall VTable0x4c() = 0; // vtable+0x4c
    virtual HRESULT __stdcall VTable0x50() = 0; // vtable+0x50
    virtual HRESULT __stdcall VTable0x54() = 0; // vtable+0x54
    virtual HRESULT __stdcall VTable0x58() = 0; // vtable+0x58
    virtual HRESULT __stdcall VTable0x5c(undefined4 p_state, undefined4 p_value) = 0; // vtable+0x5c, sets a render state
    virtual HRESULT __stdcall VTable0x60() = 0; // vtable+0x60
    virtual HRESULT __stdcall VTable0x64() = 0; // vtable+0x64
    virtual HRESULT __stdcall SetTransform(D3DTRANSFORMSTATETYPE p_state, D3DMATRIX* p_matrix) = 0; // vtable+0x68
    virtual HRESULT __stdcall VTable0x6c() = 0; // vtable+0x6c
    virtual HRESULT __stdcall VTable0x70() = 0; // vtable+0x70
    virtual HRESULT __stdcall DrawPrimitive(DWORD p_type, DWORD p_vertexType, void* p_vertices, DWORD p_count, DWORD p_flags) = 0; // vtable+0x74
};

// MEDX5's viewport, called through its vtable. name guessed
struct IMEDX5Viewport : public IUnknown {
    virtual HRESULT __stdcall VTable0x0c() = 0; // vtable+0x0c
    virtual HRESULT __stdcall VTable0x10() = 0; // vtable+0x10
    virtual HRESULT __stdcall VTable0x14() = 0; // vtable+0x14
    virtual HRESULT __stdcall VTable0x18() = 0; // vtable+0x18
    virtual HRESULT __stdcall VTable0x1c() = 0; // vtable+0x1c
    virtual HRESULT __stdcall VTable0x20() = 0; // vtable+0x20
    virtual HRESULT __stdcall VTable0x24() = 0; // vtable+0x24
    virtual HRESULT __stdcall VTable0x28() = 0; // vtable+0x28
    virtual HRESULT __stdcall VTable0x2c() = 0; // vtable+0x2c
    virtual HRESULT __stdcall VTable0x30(DWORD p_count, RECT* p_rects, DWORD p_flags) = 0; // vtable+0x30, clears the rectangles
    virtual HRESULT __stdcall VTable0x34() = 0; // vtable+0x34
    virtual HRESULT __stdcall VTable0x38() = 0; // vtable+0x38
    virtual HRESULT __stdcall VTable0x3c() = 0; // vtable+0x3c
    virtual HRESULT __stdcall VTable0x40() = 0; // vtable+0x40
    virtual HRESULT __stdcall SetViewport2(D3DVIEWPORT2* p_data) = 0; // vtable+0x44
};

// The Direct3D object behind MEDX5. name guessed
struct IMEDX5Direct3D : public IUnknown {
    virtual HRESULT __stdcall VTable0x0c() = 0; // vtable+0x0c
    virtual HRESULT __stdcall VTable0x10() = 0; // vtable+0x10
    virtual HRESULT __stdcall VTable0x14() = 0; // vtable+0x14
    virtual HRESULT __stdcall CreateViewport(IMEDX5Viewport** p_viewport, IUnknown* p_outer) = 0; // vtable+0x18
    virtual HRESULT __stdcall VTable0x1c() = 0; // vtable+0x1c
    virtual HRESULT __stdcall CreateDevice(REFCLSID p_class, LPDIRECTDRAWSURFACE p_surface, IMEDX5Device** p_device) = 0; // vtable+0x20
};

// VTABLE: GRACHTEN 0x004ef0f4
// SIZE 0x634
class MEDX5 : public ME3DSWAPI {
public:
    MEDX5(HWND p_hwnd, int p_width, int p_height, bool p_windowed, int p_depth, GUID* p_driver); // names guessed
    bool CreateZBuffer(); // name guessed
    void ResetTransforms(); // name guessed
    // FUNCTION: GRACHTEN 0x004a6bb0
    // MEDX5::`scalar deleting destructor'
    virtual ~MEDX5();
    void FUN_004a6c30(); // releases the DirectDraw and Direct3D objects
    bool CreateDirectDraw(GUID* p_driver); // name guessed: also sets the display mode when fullscreen
    bool RestoreSurfaces(); // name guessed: after a lost surface
    void SetRenderStates(); // name guessed: the defaults, with warnings for what the device lacks
    bool CreateDevice();    // name guessed: also prints the device's caps
    bool CreateViewport();  // name guessed
    bool CreateSurfaces();  // name guessed: the primary surface and the one drawn to
    void VTable0x7c(bool p_on, float p_ref); // vtable+0x7c, alpha test, or colour keying without it
    void VTable0x80(int p_mode);              // vtable+0x80, not decompiled yet
    void VTable0x88(const MEWorldUnk0xb0& p_fog); // vtable+0x88, not decompiled yet
    void DrawPolygon(MEPolygon* p_polygon);   // vtable+0x94
    void DrawLine(MEVertex* p_vertices);      // vtable+0x98, not decompiled yet
    bool FindTextureFormats(); // name guessed: asks the device and fills in the missing ones
    bool VTable0x38();           // vtable+0x38, begins the scene
    bool VTable0x3c();           // vtable+0x3c, ends the scene
    bool VTable0x44(bool p_unk); // vtable+0x44
    void VTable0x20(const MEColor& p_color); // vtable+0x20, clears the screen; the colour is not used
    void VTable0x24(const MEColor& p_color); // vtable+0x24, clears the viewport; the colour is not used
    void VTable0x28();                       // vtable+0x28, clears the depth buffer
    CString GetName();                // vtable+0x04
    METexture* CreateTexture();       // vtable+0x34, name guessed
    void VTable0x74(bool p_a, bool p_b); // vtable+0x74, Z function and Z writes
    void VTable0x78(int p_mode);         // vtable+0x78, blend mode
    void VTable0x40();                // vtable+0x40, shows the back buffer
    bool VTable0x60();                // vtable+0x60
    HDC GetDC();                      // vtable+0x6c, name guessed
    virtual void ReleaseDC(HDC p_dc); // vtable+0x70, name guessed
    void SetTexture(METexture* p_texture); // vtable+0x84, name guessed

    LPDIRECTDRAW m_ddraw;            // 0x47c, name guessed
    LPDIRECTDRAWSURFACE m_primary;   // 0x480, name guessed: slot 0x40 flips it or blits to it; released by FUN_004a6c30
    LPDIRECTDRAWSURFACE m_surface;   // 0x484, name guessed. GetDC and ReleaseDC go to it; which surface it is (back buffer, primary) is not known yet
    LPDIRECTDRAWSURFACE m_zbuffer;   // 0x488, name guessed: slot 0x28 needs it
    IMEDX5Direct3D* m_d3d;           // 0x48c, name guessed; released by FUN_004a6c30
    IMEDX5Device* m_device;          // 0x490, name guessed
    // The hardware caps CreateDevice asks for: bit 10 of dwDevCaps stands in for
    // an alpha test, slot 0x60 tests the low 3 bits of the alpha compare caps.
    D3DDEVICEDESC m_deviceDesc;      // 0x494, name guessed
    IMEDX5Viewport* m_d3dViewport;   // 0x560, name guessed
    // The texture formats FindTextureFormats picks. names guessed
    DDPIXELFORMAT m_rgb8;            // 0x564
    DDPIXELFORMAT m_rgb16;           // 0x584
    DDPIXELFORMAT m_rgba16;          // 0x5a4
    DDPIXELFORMAT m_rgb32;           // 0x5c4, 24 or 32 bits
    DDPIXELFORMAT m_rgba32;          // 0x5e4
    undefined m_unk0x604[0x30];      // 0x604, not known yet: MEDisplayConfig::CreateAPI news 0x634 bytes
};

#endif // MEDX5_H
