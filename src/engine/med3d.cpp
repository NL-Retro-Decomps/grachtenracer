#include "engine/me3dapi.h"
#include "engine/mevertexbuffer.h"

// FUNCTION: GRACHTEN 0x0048fe90
CString MED3D::GetName()
{
    return "Direct3D";
}

// FUNCTION: GRACHTEN 0x0048fec0
BOOL MED3D::VTable0x60()
{
    return (m_unk0x4b0 & 7) != 0;
}

// FUNCTION: GRACHTEN 0x0048fed0
HDC MED3D::GetDC()
{
    HDC dc;
    m_surface->GetDC(&dc);
    return dc;
}

// FUNCTION: GRACHTEN 0x0048fef0
void MED3D::ReleaseDC(HDC p_dc)
{
    m_surface->ReleaseDC(p_dc);
}

// FUNCTION: GRACHTEN 0x0048ff30
MED3D::~MED3D()
{
    FUN_00478f60();
    FUN_0048ff90();
}

// FUNCTION: GRACHTEN 0x0048ff90
void MED3D::FUN_0048ff90()
{
    if (m_surface && m_zbuffer) {
        m_surface->DeleteAttachedSurface(0, m_zbuffer);
    }
    if (m_device) {
        m_device->VTable0x8c(0, 0);
    }
    if (m_ddraw) {
        m_ddraw->SetCooperativeLevel(NULL, DDSCL_NORMAL);
    }
    if (m_zbuffer) {
        m_zbuffer->Release();
        m_zbuffer = NULL;
    }
    if (m_device) {
        m_device->Release();
        m_device = NULL;
    }
    if (m_unk0x454) {
        m_unk0x454->Release();
        m_unk0x454 = NULL;
    }
    if (m_surface) {
        m_surface->Release();
        m_surface = NULL;
    }
    if (m_unk0x448) {
        m_unk0x448->Release();
        m_unk0x448 = NULL;
    }
    if (m_ddraw) {
        m_ddraw->Release();
        m_ddraw = NULL;
    }
    m_unk0x04 = false;
}

// DDRAW.H of Visual C++ 6.0 is DirectX 5's: it has neither DirectDraw 7's
// interface ID nor DirectDrawCreateEx.
// GLOBAL: GRACHTEN 0x004ef1f0
extern "C" const GUID IID_IDirectDraw7 = {0x15e65ec0, 0x3b9c, 0x11d2, {0xb9, 0x2f, 0x00, 0x60, 0x97, 0x97, 0xea, 0x5b}};

typedef HRESULT(WINAPI* DirectDrawCreateExFunc)(GUID*, LPVOID*, REFIID, IUnknown*); // name guessed

// FUNCTION: GRACHTEN 0x00490070
bool MED3D::IsDirectDraw7Available()
{
    HMODULE library = LoadLibrary("DDRAW.DLL");
    if (library == NULL) {
        return false;
    }

    DirectDrawCreateExFunc create = (DirectDrawCreateExFunc) GetProcAddress(library, "DirectDrawCreateEx");
    if (create == NULL) {
        FreeLibrary(library);
        return false;
    }

    IUnknown* directDraw;
    if (create(NULL, (LPVOID*) &directDraw, IID_IDirectDraw7, NULL) != DD_OK) {
        FreeLibrary(library);
        return false;
    }

    directDraw->Release();
    FreeLibrary(library);
    return true;
}

// STUB: GRACHTEN 0x00491f80
bool MED3D::FUN_00491f80()
{
    // TODO
    return false;
}

// FUNCTION: GRACHTEN 0x00492070
METexture* MED3D::CreateTexture()
{
    return new MED3DTexture(this);
}

// FUNCTION: GRACHTEN 0x004920d0
MEVertexBuffer* MED3D::CreateVertexBuffer(int p_count)
{
    return new MED3DVertexBuffer(this, p_count);
}

// FUNCTION: GRACHTEN 0x00492140
void MED3D::VTable0x68()
{
    m_unk0x548 = m_unk0x568;
}

// FUNCTION: GRACHTEN 0x00492160
void MED3D::VTable0x08(undefined4 p_unk)
{
    ME3DAPI::VTable0x08(p_unk);
    MED3DViewport viewport;
    viewport.m_x = m_viewport.left;
    viewport.m_y = m_viewport.top;
    viewport.m_width = m_viewport.right - m_viewport.left;
    viewport.m_height = m_viewport.bottom - m_viewport.top;
    viewport.m_minZ = 0.0f;
    viewport.m_maxZ = 1.0f;
    MEDXFailed(m_device->VTable0x34(&viewport), "SetViewPort");
}

// STUB: GRACHTEN 0x004921e0
void MED3D::FUN_004921e0(const METransform& p_transform, float* p_matrix)
{
    // TODO
}

// FUNCTION: GRACHTEN 0x00492360
void MED3D::VTable0x10(float p_near, float p_far, undefined4 p_c)
{
    ME3DAPI::VTable0x10(p_near, p_far, p_c);
    float matrix[4][4];
    matrix[0][0] = 1.0f / m_unk0x40;
    matrix[0][1] = 0.0f;
    matrix[0][2] = 0.0f;
    matrix[0][3] = 0.0f;
    matrix[1][0] = 0.0f;
    matrix[1][1] = 1.0f / m_unk0x44;
    matrix[1][2] = 0.0f;
    matrix[1][3] = 0.0f;
    matrix[2][0] = 0.0f;
    matrix[2][1] = 0.0f;
    float depth = p_far - p_near;
    matrix[2][2] = 1.0f / depth;
    matrix[2][3] = 0.0f;
    matrix[3][0] = 0.0f;
    matrix[3][1] = 0.0f;
    matrix[3][2] = -(p_near / depth);
    matrix[3][3] = 1.0f;
    m_device->VTable0x2c(3, &matrix[0][0]);
}

// FUNCTION: GRACHTEN 0x00492440
void MED3D::VTable0x14(const METransform& p_view)
{
    SetView(p_view);
    float matrix[16];
    FUN_004921e0(p_view, matrix);
    m_device->VTable0x2c(2, matrix); // D3DTRANSFORMSTATE_VIEW
}

// FUNCTION: GRACHTEN 0x004924d0
void MED3D::VTable0x18(const METransform& p_transform)
{
    ME3DAPI::VTable0x18(p_transform);
    float matrix[16];
    FUN_004921e0(p_transform, matrix);
    m_device->VTable0x2c(1, matrix); // D3DTRANSFORMSTATE_WORLD
}

// FUNCTION: GRACHTEN 0x00492530
void MED3D::VTable0x28()
{
    if (m_zbuffer) {
        RECT rect;
        rect.left = m_viewport.left;
        rect.top = m_viewport.top;
        rect.right = m_viewport.right;
        rect.bottom = m_viewport.bottom;
        MEDXFailed(m_device->VTable0x28(1, &rect, 2, 0, 1.0f, 0), "Clearing Z-Buffer"); // D3DCLEAR_ZBUFFER
    }
}

// FUNCTION: GRACHTEN 0x004925a0
void MED3D::VTable0x20(const MEColor& p_color)
{
    if (m_surface) {
        RECT rect;
        rect.left = 0;
        rect.top = 0;
        rect.right = m_width;
        rect.bottom = m_height;
        DWORD color = *(const DWORD*) &p_color;
        // D3DCLEAR_TARGET | D3DCLEAR_ZBUFFER
        MEDXFailed(m_device->VTable0x28(1, &rect, 3, color, 1.0f, 0), "Clearing Screen");
    }
}

// FUNCTION: GRACHTEN 0x00492620
void MED3D::VTable0x24(const MEColor& p_color)
{
    if (m_surface) {
        RECT rect;
        rect.left = m_viewport.left;
        rect.top = m_viewport.top;
        rect.right = m_viewport.right;
        rect.bottom = m_viewport.bottom;
        DWORD color = *(const DWORD*) &p_color;
        // D3DCLEAR_TARGET | D3DCLEAR_ZBUFFER
        MEDXFailed(m_device->VTable0x28(1, &rect, 3, color, 1.0f, 0), "Clearing Viewport");
    }
}

// FUNCTION: GRACHTEN 0x004926a0
bool MED3D::VTable0x44(bool p_unk)
{
    if (m_unk0x18) {
        return true;
    }
    if (p_unk) {
        MEDXFailed(m_ddraw->FlipToGDISurface(), "FlipToGDISurface");
        return true;
    }
    return FUN_00491f80();
}

// FUNCTION: GRACHTEN 0x00492700
bool MED3D::VTable0x38()
{
    ME3DAPI::VTable0x38();
    if (FAILED(m_device->VTable0x14())) {
        if (!FUN_00491f80()) {
            return false;
        }
        if (MEDXFailed(m_device->VTable0x14(), "BeginScene")) {
            return false;
        }
    }
    return true;
}

// FUNCTION: GRACHTEN 0x00492760
bool MED3D::VTable0x3c()
{
    ME3DAPI::VTable0x3c();
    return !MEDXFailed(m_device->VTable0x18(), "EndScene");
}

// FUNCTION: GRACHTEN 0x00492970
void MED3D::DrawLines(MEVertexBuffer* p_buffer, MEIndexList* p_list, int p_firstVertex, int p_vertexCount, int p_firstIndex, int p_indexCount)
{
    m_device->VTable0x80(
        2, // D3DPT_LINELIST
        ((MED3DVertexBuffer*) p_buffer)->m_buffer,
        p_firstVertex,
        p_vertexCount,
        p_list->m_indices + p_firstIndex,
        p_indexCount,
        0
    );
}

// FUNCTION: GRACHTEN 0x004929b0
void MED3D::DrawTriangles(MEVertexBuffer* p_buffer, MEIndexList* p_list, int p_firstVertex, int p_vertexCount, int p_firstIndex, int p_indexCount)
{
    m_device->VTable0x80(
        4, // D3DPT_TRIANGLELIST
        ((MED3DVertexBuffer*) p_buffer)->m_buffer,
        p_firstVertex,
        p_vertexCount,
        p_list->m_indices + p_firstIndex,
        p_indexCount,
        0
    );
}

// Prints a failed DirectX call. Probably a static function of this file in
// the original (medx5.cpp has its own copy); it is not static here because
// nothing in our source calls it yet. Name guessed.
// FUNCTION: GRACHTEN 0x004929f0
bool MED3DCheckResult(HRESULT p_result, const char* p_function)
{
    if (p_result == DD_OK) {
        return false;
    }
    MEDebugPrint("DIRECTX: Error %x in %s: %s\n", p_result, p_function, FUN_004af0f0(p_result));
    return true;
}

// FUNCTION: GRACHTEN 0x00492a20
void MED3D::SetTexture(METexture* p_texture)
{
    if (p_texture) {
        m_device->VTable0x8c(0, p_texture->m_handle);
    }
    else {
        m_device->VTable0x8c(0, 0);
    }
}

// FUNCTION: GRACHTEN 0x00492a60
void MED3D::VTable0x74(bool p_a, bool p_b)
{
    m_device->VTable0x50(0x17, p_a ? 4 : 8); // D3DRENDERSTATE_ZFUNC: D3DCMP_LESSEQUAL or D3DCMP_ALWAYS
    m_device->VTable0x50(0x0e, p_b);         // D3DRENDERSTATE_ZWRITEENABLE
}

// FUNCTION: GRACHTEN 0x00492aa0
void MED3D::VTable0x78(int p_mode)
{
    // D3DRENDERSTATE_SRCBLEND and D3DRENDERSTATE_DESTBLEND
    switch (p_mode) {
    case 1:
        m_device->VTable0x50(0x13, 2); // D3DBLEND_ONE
        m_device->VTable0x50(0x14, 2); // D3DBLEND_ONE
        break;
    case 2:
        m_device->VTable0x50(0x13, 1); // D3DBLEND_ZERO
        m_device->VTable0x50(0x14, 4); // D3DBLEND_INVSRCCOLOR
        break;
    default:
        m_device->VTable0x50(0x13, 5); // D3DBLEND_SRCALPHA
        m_device->VTable0x50(0x14, 6); // D3DBLEND_INVSRCALPHA
        break;
    }
}

// FUNCTION: GRACHTEN 0x00492b20
void MED3D::VTable0x80(int p_mode)
{
    // D3DRENDERSTATE_CULLMODE: D3DCULL_NONE, D3DCULL_CCW, D3DCULL_CW
    switch (p_mode) {
    case 0:
        m_device->VTable0x50(0x16, 1);
        break;
    case 1:
        m_device->VTable0x50(0x16, 3);
        break;
    case 2:
        m_device->VTable0x50(0x16, 2);
        break;
    }
}
