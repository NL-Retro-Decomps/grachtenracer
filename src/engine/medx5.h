/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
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
    MEDebugPrint("DX5: Error %x in %s: %s\n", p_result, p_where, MEGetDirectXErrorText(p_result));
    return true;
}

// IDirect3DDevice2, the Direct3D device behind MEDX5. The slot names are those of
// Visual C++ 6.0's D3D.H; only the called ones have their arguments filled in.
struct IMEDX5Viewport;

struct IMEDX5Device : public IUnknown {
    virtual HRESULT __stdcall GetCaps(D3DDEVICEDESC* p_hardware, D3DDEVICEDESC* p_software) = 0; // vtable+0x0c
    virtual HRESULT __stdcall SwapTextureHandles() = 0;                           // vtable+0x10
    virtual HRESULT __stdcall GetStats() = 0;                                     // vtable+0x14
    virtual HRESULT __stdcall AddViewport(IMEDX5Viewport* p_viewport) = 0;        // vtable+0x18
    virtual HRESULT __stdcall DeleteViewport() = 0;                               // vtable+0x1c
    virtual HRESULT __stdcall NextViewport() = 0;                                 // vtable+0x20
    virtual HRESULT __stdcall EnumTextureFormats(HRESULT(WINAPI* p_callback)(DDSURFACEDESC*, void*), void* p_context) = 0; // vtable+0x24
    virtual HRESULT __stdcall BeginScene() = 0;                                   // vtable+0x28
    virtual HRESULT __stdcall EndScene() = 0;                                     // vtable+0x2c
    virtual HRESULT __stdcall GetDirect3D() = 0;                                  // vtable+0x30
    virtual HRESULT __stdcall SetCurrentViewport(IMEDX5Viewport* p_viewport) = 0; // vtable+0x34
    virtual HRESULT __stdcall GetCurrentViewport() = 0;                           // vtable+0x38
    virtual HRESULT __stdcall SetRenderTarget() = 0;                              // vtable+0x3c
    virtual HRESULT __stdcall GetRenderTarget() = 0;                              // vtable+0x40
    virtual HRESULT __stdcall Begin() = 0;                                        // vtable+0x44
    virtual HRESULT __stdcall BeginIndexed() = 0;                                 // vtable+0x48
    virtual HRESULT __stdcall Vertex() = 0;                                       // vtable+0x4c
    virtual HRESULT __stdcall Index() = 0;                                        // vtable+0x50
    virtual HRESULT __stdcall End() = 0;                                          // vtable+0x54
    virtual HRESULT __stdcall GetRenderState() = 0;                               // vtable+0x58
    virtual HRESULT __stdcall SetRenderState(undefined4 p_state, undefined4 p_value) = 0; // vtable+0x5c
    virtual HRESULT __stdcall GetLightState() = 0;                                // vtable+0x60
    virtual HRESULT __stdcall SetLightState() = 0;                                // vtable+0x64
    virtual HRESULT __stdcall SetTransform(D3DTRANSFORMSTATETYPE p_state, D3DMATRIX* p_matrix) = 0; // vtable+0x68
    virtual HRESULT __stdcall GetTransform() = 0;                                 // vtable+0x6c
    virtual HRESULT __stdcall MultiplyTransform() = 0;                            // vtable+0x70
    virtual HRESULT __stdcall DrawPrimitive(DWORD p_type, DWORD p_vertexType, void* p_vertices, DWORD p_count, DWORD p_flags) = 0; // vtable+0x74
};

// IDirect3DViewport2, MEDX5's viewport.
struct IMEDX5Viewport : public IUnknown {
    virtual HRESULT __stdcall Initialize() = 0;                       // vtable+0x0c
    virtual HRESULT __stdcall GetViewport() = 0;                      // vtable+0x10
    virtual HRESULT __stdcall SetViewport() = 0;                      // vtable+0x14
    virtual HRESULT __stdcall TransformVertices() = 0;                // vtable+0x18
    virtual HRESULT __stdcall LightElements() = 0;                    // vtable+0x1c
    virtual HRESULT __stdcall SetBackground() = 0;                    // vtable+0x20
    virtual HRESULT __stdcall GetBackground() = 0;                    // vtable+0x24
    virtual HRESULT __stdcall SetBackgroundDepth() = 0;               // vtable+0x28
    virtual HRESULT __stdcall GetBackgroundDepth() = 0;               // vtable+0x2c
    virtual HRESULT __stdcall Clear(DWORD p_count, RECT* p_rects, DWORD p_flags) = 0; // vtable+0x30
    virtual HRESULT __stdcall AddLight() = 0;                         // vtable+0x34
    virtual HRESULT __stdcall DeleteLight() = 0;                      // vtable+0x38
    virtual HRESULT __stdcall NextLight() = 0;                        // vtable+0x3c
    virtual HRESULT __stdcall GetViewport2() = 0;                     // vtable+0x40
    virtual HRESULT __stdcall SetViewport2(D3DVIEWPORT2* p_data) = 0; // vtable+0x44
};

// IDirect3D2, the Direct3D object behind MEDX5.
struct IMEDX5Direct3D : public IUnknown {
    virtual HRESULT __stdcall EnumDevices() = 0;    // vtable+0x0c
    virtual HRESULT __stdcall CreateLight() = 0;    // vtable+0x10
    virtual HRESULT __stdcall CreateMaterial() = 0; // vtable+0x14
    virtual HRESULT __stdcall CreateViewport(IMEDX5Viewport** p_viewport, IUnknown* p_outer) = 0; // vtable+0x18
    virtual HRESULT __stdcall FindDevice() = 0;     // vtable+0x1c
    virtual HRESULT __stdcall CreateDevice(REFCLSID p_class, LPDIRECTDRAWSURFACE p_surface, IMEDX5Device** p_device) = 0; // vtable+0x20
};

// VTABLE: GRACHTEN 0x004ef0f4
// SIZE 0x634
class MEDX5 : public ME3DSWAPI {
public:
    MEDX5(HWND p_hwnd, int p_width, int p_height, bool p_windowed, int p_depth, GUID* p_driver);
    bool CreateZBuffer();
    void ResetTransforms();
    // FUNCTION: GRACHTEN 0x004a6bb0
    // MEDX5::`scalar deleting destructor'
    virtual ~MEDX5();
    void ReleaseObjects();                 // releases the DirectDraw and Direct3D objects
    bool CreateDirectDraw(GUID* p_driver); // also sets the display mode when fullscreen
    bool RestoreSurfaces();                // after a lost surface
    void SetRenderStates();                // the defaults, with warnings for what the device lacks
    bool CreateDevice();                   // also prints the device's caps
    bool CreateViewport();
    bool CreateSurfaces();                        // the primary surface and the one drawn to
    void SetAlphaTest(bool p_on, float p_ref);    // vtable+0x7c, alpha test, or colour keying without it
    void ApplyFog(const MEFog& p_fog);            // vtable+0x88, empty in the exe
    void DrawPolygon(MEPolygon* p_polygon);       // vtable+0x94
    void DrawLine(MEVertex* p_vertices);          // vtable+0x98, empty in the exe
    bool FindTextureFormats();                    // asks the device and fills in the missing ones
    bool BeginScene();                            // vtable+0x38
    bool EndScene();                              // vtable+0x3c
    bool SetDialogMode(bool p_on);                // vtable+0x44
    void Clear(const MEColor& p_color);           // vtable+0x20, clears the screen; the colour is not used
    void ClearViewport(const MEColor& p_color);   // vtable+0x24, clears the viewport; the colour is not used
    void ClearDepth();                            // vtable+0x28
    CString GetName();                            // vtable+0x04
    METexture* CreateTexture();                   // vtable+0x34
    void SetDepthMode(bool p_test, bool p_write); // vtable+0x74
    void SetBlendMode(int p_mode);                // vtable+0x78
    void Flip();                                  // vtable+0x40
    bool HasAlphaTest();                          // vtable+0x60
    HDC GetDC();                                  // vtable+0x6c
    virtual void ReleaseDC(HDC p_dc);             // vtable+0x70
    void SetTexture(METexture* p_texture);        // vtable+0x84

    LPDIRECTDRAW m_ddraw;          // 0x47c
    LPDIRECTDRAWSURFACE m_primary; // 0x480, Flip flips it or blits to it; released by ReleaseObjects
    LPDIRECTDRAWSURFACE m_surface; // 0x484, name guessed. GetDC and ReleaseDC go to it; which surface it is (back buffer, primary) is not known yet
    LPDIRECTDRAWSURFACE m_zbuffer; // 0x488, ClearDepth needs it
    IMEDX5Direct3D* m_d3d;         // 0x48c, name guessed; released by ReleaseObjects
    IMEDX5Device* m_device;        // 0x490
    // The hardware caps CreateDevice asks for: bit 10 of dwDevCaps stands in for
    // an alpha test, HasAlphaTest tests the low 3 bits of the alpha compare caps.
    D3DDEVICEDESC m_deviceDesc;    // 0x494
    IMEDX5Viewport* m_d3dViewport; // 0x560
    // The texture formats FindTextureFormats picks.
    DDPIXELFORMAT m_rgb8;       // 0x564
    DDPIXELFORMAT m_rgb16;      // 0x584
    DDPIXELFORMAT m_rgba16;     // 0x5a4
    DDPIXELFORMAT m_rgb32;      // 0x5c4, 24 or 32 bits
    DDPIXELFORMAT m_rgba32;     // 0x5e4
    undefined m_unk0x604[0x30]; // 0x604, not known yet: MEDisplayConfig::CreateAPI news 0x634 bytes
};

#endif // MEDX5_H
