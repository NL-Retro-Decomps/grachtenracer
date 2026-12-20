#ifndef ME3DAPI_H
#define ME3DAPI_H

#include <afx.h>
#include <ddraw.h> // after afx.h, which MFC wants first
#include <vector>

#include "decomp.h"
#include "engine/metransform.h"
#include "engine/mereferencable.h"
#include "engine/mevertexindexbuffer.h"
#include "engine/meutil.h"

// The 3D APIs the engine can draw with. The class chain comes from the RTTI:
// ME3DSWAPI sits between ME3DAPI and the ones that draw through a surface
// (GDI, Genesis, DirectX 5). Only the matched slots are declared.

class MED3D;
class MEGenesis;
class MEDX5;

// The depth MEDX5 and ME3DSWAPI scale the vertices into. name guessed
extern const float g_maxDepth;

// Direct3D's device GUIDs, which MED3D, its device list and
// MEDisplayConfig::CreateAPI compare with (engine/med3denum.cpp and dxguid).
// The reference and null devices only the device list uses, so they are
// declared there.
extern "C" const GUID IID_IDirect3DRGBDevice;
extern "C" const GUID IID_IDirect3DHALDevice;
extern "C" const GUID IID_IDirect3DTnLHalDevice;

// Name guessed. The text of a DirectX error code.
const char* FUN_004af0f0(HRESULT p_result);

// Prints a failed DirectX call. Name guessed; the shape comes from the copies
// inlined in the scene slots of MED3D and MEDX5.
inline bool MEDXFailed(HRESULT p_result, const char* p_where)
{
    if (p_result == DD_OK) {
        return false;
    }
    MEDebugPrint("DIRECTX: Error %x in %s: %s\n", p_result, p_where, FUN_004af0f0(p_result));
    return true;
}

class MEImage;
struct IDirectDrawSurface;

// What a texture is made with; only the mipmap flag is known. name guessed
struct METextureOptions {
    undefined m_unk0x00[0x28]; // 0x00
    int m_unk0x28;             // 0x28, MEGenesisTexture puts the blue channel in alpha when it is 2
    undefined m_unk0x2c[0x04]; // 0x2c
    bool m_mipmaps;            // 0x30, name guessed: every image becomes a level
    undefined m_unk0x31[0x0a]; // 0x31
    bool m_colorKey;           // 0x3b, name guessed: MEDX5Texture gives the surface a source colour key
};

// The texture the 3D APIs pass to slot 0x84. The class chain comes from the
// RTTI. Each renderer binds the texture type returned by its CreateTexture.
// The split at 0x14 is inferred from the OpenGL and Direct3D constructors.
// VTABLE: GRACHTEN 0x004ef8d8
class METexture : public MEReferencable { // SIZE 0x14
public:
    // FUNCTION: GRACHTEN 0x004b62d0
    // METexture::`scalar deleting destructor'
    virtual ~METexture();
    // Makes the texture from p_images: the first one, or all of them as mipmap levels.
    virtual bool VTable0x04(std::vector<MEImage*>& p_images, const METextureOptions& p_options) = 0; // vtable+0x04

    METexture();

    int m_unk0x08;        // 0x08, the width
    int m_unk0x0c;        // 0x0c, the height
    undefined4 m_unk0x10; // 0x10, the memory used
};

// VTABLE: GRACHTEN 0x004ef7b8
class MED3DTexture : public METexture { // SIZE 0x1c
public:
    MED3DTexture(MED3D* p_api);
    bool VTable0x04(std::vector<MEImage*>& p_images, const METextureOptions& p_options); // vtable+0x04, 0x004af920
    // FUNCTION: GRACHTEN 0x004af8a0
    // MED3DTexture::`scalar deleting destructor'
    virtual ~MED3DTexture();

    undefined4 m_handle; // 0x14, name guessed

    // Copies one image into one level of the surface. p_level is not used. name guessed
    bool CopyLevel(MEImage* p_image, int p_level, IDirectDrawSurface* p_surface);

    MED3D* m_api; // 0x18, name guessed
};

// VTABLE: GRACHTEN 0x004ef89c
class MEGenesisTexture : public METexture { // SIZE 0x20
public:
    MEGenesisTexture(MEGenesis* p_api);
    bool VTable0x04(std::vector<MEImage*>& p_images, const METextureOptions& p_options); // vtable+0x04, 0x004b2280
    // FUNCTION: GRACHTEN 0x004b21f0
    // MEGenesisTexture::`scalar deleting destructor'
    virtual ~MEGenesisTexture();

    undefined4 m_handle; // 0x14, name guessed

    undefined4 m_unk0x18; // 0x18
    MEGenesis* m_api;     // 0x1c, name guessed
};

// VTABLE: GRACHTEN 0x004ef8a8
class MEOpenGLTexture : public METexture { // SIZE 0x18
public:
    MEOpenGLTexture(); // 0x004b5910
    bool VTable0x04(std::vector<MEImage*>& p_images, const METextureOptions& p_options); // vtable+0x04, 0x004b59b0
    // FUNCTION: GRACHTEN 0x004b5930
    // MEOpenGLTexture::`scalar deleting destructor'
    virtual ~MEOpenGLTexture();

    undefined4 m_handle; // 0x14, name guessed
};

// VTABLE: GRACHTEN 0x004ef8cc
class MEDX5Texture : public METexture { // SIZE 0x20
public:
    MEDX5Texture(MEDX5* p_api);
    bool VTable0x04(std::vector<MEImage*>& p_images, const METextureOptions& p_options); // vtable+0x04, 0x004b5d30
    // FUNCTION: GRACHTEN 0x004b5cb0
    // MEDX5Texture::`scalar deleting destructor'
    virtual ~MEDX5Texture();

    undefined4 m_handle; // 0x14, name guessed

    IDirectDrawSurface* m_unk0x18; // 0x18, released by the destructor
    MEDX5* m_api;         // 0x1c, name guessed
};

class MEVertexBuffer;
struct MEVertex;
struct MEPolygon;
struct IMED3DVertexBuffer;

// The index list slots 0x8c and 0x90 draw from. name guessed
class MEIndexList {
public:
    undefined m_unk0x00[0x0c]; // 0x00
    WORD* m_indices;           // 0x0c, name guessed
};

// The Direct3D 7 viewport, D3DVIEWPORT7.
struct MED3DViewport {
    DWORD m_x;      // 0x00
    DWORD m_y;      // 0x04
    DWORD m_width;  // 0x08
    DWORD m_height; // 0x0c
    float m_minZ;   // 0x10
    float m_maxZ;   // 0x14
};

// The callback of EnumTextureFormats; DirectX 6 and later have it as
// LPD3DENUMPIXELFORMATSCALLBACK.
typedef HRESULT(CALLBACK* MEEnumPixelFormatsCallback)(DDPIXELFORMAT* p_format, void* p_context);

// The DirectDraw 7 object behind MED3D. DDRAW.H of Visual C++ 6.0 is DirectX
// 5's; DirectDraw 7 keeps IDirectDraw2's slots and adds these after them.
struct IMEDirectDraw7 : public IDirectDraw2 { // name guessed
    virtual HRESULT __stdcall GetSurfaceFromDC(HDC p_dc, void** p_surface) = 0; // vtable+0x60
    virtual HRESULT __stdcall RestoreAllSurfaces() = 0;                         // vtable+0x64
    virtual HRESULT __stdcall TestCooperativeLevel() = 0;                       // vtable+0x68
    virtual HRESULT __stdcall GetDeviceIdentifier(void* p_identifier, DWORD p_flags) = 0; // vtable+0x6c
};

// DDSURFACEDESC2 and DDSCAPS2 of DirectX 7, which the DDRAW.H of Visual C++ 6.0
// does not have. names guessed
struct MEDDSCaps2 {
    DWORD dwCaps;  // 0x00
    DWORD dwCaps2; // 0x04
    DWORD dwCaps3; // 0x08
    DWORD dwCaps4; // 0x0c
};

struct MEDDSurfaceDesc2 { // SIZE 0x7c
    DWORD dwSize;                 // 0x00
    DWORD dwFlags;                // 0x04
    DWORD dwHeight;               // 0x08
    DWORD dwWidth;                // 0x0c
    LONG lPitch;                  // 0x10
    DWORD dwBackBufferCount;      // 0x14
    DWORD dwMipMapCount;          // 0x18
    DWORD dwAlphaBitDepth;        // 0x1c
    DWORD dwReserved;             // 0x20
    LPVOID lpSurface;             // 0x24
    DDCOLORKEY ddckCKDestOverlay; // 0x28
    DDCOLORKEY ddckCKDestBlt;     // 0x30
    DDCOLORKEY ddckCKSrcOverlay;  // 0x38
    DDCOLORKEY ddckCKSrcBlt;      // 0x40
    DDPIXELFORMAT ddpfPixelFormat; // 0x48
    MEDDSCaps2 ddsCaps;           // 0x68
    DWORD dwTextureStage;         // 0x78
};

// D3DVERTEXBUFFERDESC of DirectX 7. name guessed
struct MED3DVertexBufferDesc {
    DWORD m_size;     // 0x00
    DWORD m_caps;     // 0x04
    DWORD m_fvf;      // 0x08
    DWORD m_count;    // 0x0c
};

// D3DPRIMCAPS, the same in DirectX 5 and 7.
struct MED3DPrimCaps { // SIZE 0x38
    DWORD dwSize;               // 0x00
    DWORD dwMiscCaps;           // 0x04
    DWORD dwRasterCaps;         // 0x08
    DWORD dwZCmpCaps;           // 0x0c
    DWORD dwSrcBlendCaps;       // 0x10
    DWORD dwDestBlendCaps;      // 0x14
    DWORD dwAlphaCmpCaps;       // 0x18
    DWORD dwShadeCaps;          // 0x1c
    DWORD dwTextureCaps;        // 0x20
    DWORD dwTextureFilterCaps;  // 0x24
    DWORD dwTextureBlendCaps;   // 0x28
    DWORD dwTextureAddressCaps; // 0x2c
    DWORD dwStippleWidth;       // 0x30
    DWORD dwStippleHeight;      // 0x34
};

// D3DDEVICEDESC7 of DirectX 7, which the headers of Visual C++ 6.0 do not have.
struct MED3DDeviceDesc7 { // SIZE 0xec
    DWORD dwDevCaps;                 // 0x00
    MED3DPrimCaps dpcLineCaps;       // 0x04
    MED3DPrimCaps dpcTriCaps;        // 0x3c
    DWORD dwDeviceRenderBitDepth;    // 0x74, the DDBD_* depths it can draw to
    DWORD dwDeviceZBufferBitDepth;   // 0x78
    DWORD dwMinTextureWidth;         // 0x7c
    DWORD dwMinTextureHeight;        // 0x80
    DWORD dwMaxTextureWidth;         // 0x84
    DWORD dwMaxTextureHeight;        // 0x88
    DWORD dwMaxTextureRepeat;        // 0x8c
    DWORD dwMaxTextureAspectRatio;   // 0x90
    DWORD dwMaxAnisotropy;           // 0x94
    float dvGuardBandLeft;           // 0x98
    float dvGuardBandTop;            // 0x9c
    float dvGuardBandRight;          // 0xa0
    float dvGuardBandBottom;         // 0xa4
    float dvExtentsAdjust;           // 0xa8
    DWORD dwStencilCaps;             // 0xac
    DWORD dwFVFCaps;                 // 0xb0
    DWORD dwTextureOpCaps;           // 0xb4
    WORD wMaxTextureBlendStages;     // 0xb8
    WORD wMaxSimultaneousTextures;   // 0xba
    DWORD dwMaxActiveLights;         // 0xbc
    float dvMaxVertexW;              // 0xc0
    GUID deviceGUID;                 // 0xc4
    WORD wMaxUserClipPlanes;         // 0xd4
    WORD wMaxVertexBlendMatrices;    // 0xd6
    DWORD dwVertexProcessingCaps;    // 0xd8
    DWORD dwReserved1;               // 0xdc
    DWORD dwReserved2;               // 0xe0
    DWORD dwReserved3;               // 0xe4
    DWORD dwReserved4;               // 0xe8
};

struct IMED3DDevice;

// The Direct3D 7 object behind MED3D (IDirect3D7). Only the called slots have
// their arguments filled in. name guessed
struct IMED3D7 : public IUnknown {
    virtual HRESULT __stdcall VTable0x0c() = 0; // vtable+0x0c
    virtual HRESULT __stdcall CreateDevice(REFCLSID p_device, LPDIRECTDRAWSURFACE p_surface, IMED3DDevice** p_out) = 0; // vtable+0x10
    virtual HRESULT __stdcall CreateVertexBuffer(MED3DVertexBufferDesc* p_desc, IMED3DVertexBuffer** p_buffer, DWORD p_flags) = 0; // vtable+0x14
    virtual HRESULT __stdcall EnumZBufferFormats(REFCLSID p_device, MEEnumPixelFormatsCallback p_callback, void* p_context) = 0; // vtable+0x18
};

// The Direct3D device behind MED3D, called through its vtable. Only the called
// slots have their arguments filled in.
struct IMED3DDevice : public IUnknown { // name guessed
    virtual HRESULT __stdcall GetCaps(MED3DDeviceDesc7* p_desc) = 0; // vtable+0x0c
    virtual HRESULT __stdcall EnumTextureFormats(MEEnumPixelFormatsCallback p_callback, void* p_context) = 0; // vtable+0x10
    virtual HRESULT __stdcall VTable0x14() = 0; // vtable+0x14
    virtual HRESULT __stdcall VTable0x18() = 0; // vtable+0x18
    virtual HRESULT __stdcall VTable0x1c() = 0; // vtable+0x1c
    virtual HRESULT __stdcall SetRenderTarget(LPDIRECTDRAWSURFACE p_surface, DWORD p_flags) = 0; // vtable+0x20
    virtual HRESULT __stdcall VTable0x24() = 0; // vtable+0x24
    virtual HRESULT __stdcall VTable0x28( // vtable+0x28, clears the rectangles
        DWORD p_count,
        RECT* p_rects,
        DWORD p_flags,
        DWORD p_color,
        float p_z,
        DWORD p_stencil
    ) = 0;
    virtual HRESULT __stdcall VTable0x2c(DWORD p_state, float* p_matrix) = 0; // vtable+0x2c, sets a transform
    virtual HRESULT __stdcall VTable0x30() = 0; // vtable+0x30
    virtual HRESULT __stdcall VTable0x34(MED3DViewport* p_viewport) = 0; // vtable+0x34, sets the viewport
    virtual HRESULT __stdcall VTable0x38() = 0; // vtable+0x38
    virtual HRESULT __stdcall VTable0x3c() = 0; // vtable+0x3c
    virtual HRESULT __stdcall VTable0x40() = 0; // vtable+0x40
    virtual HRESULT __stdcall VTable0x44() = 0; // vtable+0x44
    virtual HRESULT __stdcall VTable0x48() = 0; // vtable+0x48
    virtual HRESULT __stdcall VTable0x4c() = 0; // vtable+0x4c
    virtual HRESULT __stdcall VTable0x50(undefined4 p_state, undefined4 p_value) = 0; // vtable+0x50, sets a render state
    virtual HRESULT __stdcall VTable0x54() = 0; // vtable+0x54
    virtual HRESULT __stdcall VTable0x58() = 0; // vtable+0x58
    virtual HRESULT __stdcall VTable0x5c() = 0; // vtable+0x5c
    virtual HRESULT __stdcall VTable0x60() = 0; // vtable+0x60
    virtual HRESULT __stdcall VTable0x64() = 0; // vtable+0x64
    virtual HRESULT __stdcall VTable0x68() = 0; // vtable+0x68
    virtual HRESULT __stdcall VTable0x6c() = 0; // vtable+0x6c
    virtual HRESULT __stdcall VTable0x70() = 0; // vtable+0x70
    virtual HRESULT __stdcall VTable0x74() = 0; // vtable+0x74
    virtual HRESULT __stdcall VTable0x78() = 0; // vtable+0x78
    virtual HRESULT __stdcall VTable0x7c() = 0; // vtable+0x7c
    virtual HRESULT __stdcall VTable0x80( // vtable+0x80, MED3D draws indexed primitives with it
        undefined4 p_type,
        IMED3DVertexBuffer* p_buffer,
        undefined4 p_firstVertex,
        undefined4 p_vertexCount,
        WORD* p_indices,
        undefined4 p_indexCount,
        undefined4 p_flags
    ) = 0;
    virtual HRESULT __stdcall VTable0x84() = 0; // vtable+0x84
    virtual HRESULT __stdcall VTable0x88() = 0; // vtable+0x88
    virtual HRESULT __stdcall VTable0x8c(undefined4 p_stage, undefined4 p_texture) = 0; // vtable+0x8c, sets a texture
    virtual HRESULT __stdcall VTable0x90() = 0; // vtable+0x90
    virtual HRESULT __stdcall VTable0x94(undefined4 p_stage, undefined4 p_state, undefined4 p_value) = 0; // vtable+0x94, sets a texture stage state
};

struct MESize2;

// A screen position of the 2D drawing slots. name guessed
struct MEVector2 { // SIZE 0x08
    MEVector2() {}
    MEVector2(float p_x, float p_y) : m_x(p_x), m_y(p_y) {}
    explicit inline MEVector2(const MESize2& p_size); // see game/hudstyle.h, name guessed

    // Out of line in the exe (engine/mevector2.cpp), called from all over.
    MEVector2 operator+(const MEVector2& p_other) const;
    MEVector2 operator*(float p_scale) const;
    MEVector2 operator/(float p_divisor) const; // 0x0042c750

    MEVector2 operator-(const MEVector2& p_other) const
    {
        MEVector2 result;
        result.m_x = m_x - p_other.m_x;
        result.m_y = m_y - p_other.m_y;
        return result;
    }
    // Inline; the bridge span's sphere test builds its push-out normal with it.
    // name guessed
    MEVector2 operator-() const
    {
        MEVector2 result;
        result.m_x = -m_x;
        result.m_y = -m_y;
        return result;
    }
    float LengthSquared() const; // 0x0042c770, out of line too, name guessed
    float Dot(const MEVector2& p_other) const { return m_x * p_other.m_x + m_y * p_other.m_y; } // name guessed
    float Length() const { return sqrt(m_x * m_x + m_y * m_y); } // name guessed
    // Out of line in the exe, far from the other operators; the unit vector
    // of this one, by value. name guessed
    MEVector2 Normalized() const; // 0x0045d480, name guessed

    float m_x; // 0x00
    float m_y; // 0x04
};

// Scale first, unlike the out-of-line member operator*; inline. The bridge
// span's sphere test scales the edge normal with it. name guessed
inline MEVector2 operator*(float p_scale, const MEVector2& p_vector)
{
    MEVector2 result;
    result.m_x = p_scale * p_vector.m_x;
    result.m_y = p_scale * p_vector.m_y;
    return result;
}

// A colour as the 2D drawing slots pass it: blue, green, red, alpha, the byte
// order of a Windows RGBQUAD. name guessed
class MEColor { // SIZE 0x04
public:
    // Opaque black; MEImage::ToRGBA's new[] shows the four stores. The exe
    // keeps this constructor out of line (0x0043ad70); the holder in
    // mecolor.cpp keeps the build emitting that copy.
    // FUNCTION: GRACHTEN 0x0043ad70
    MEColor()
    {
        m_red = 0;
        m_green = 0;
        m_blue = 0;
        m_alpha = 0xff;
    }
    // The exe keeps one out-of-line copy of this constructor (the level editor
    // builds colours with it); the stores land blue, green, red, alpha.
    // FUNCTION: GRACHTEN 0x0042c840
    MEColor(BYTE p_red, BYTE p_green, BYTE p_blue, BYTE p_alpha = 0xff)
    {
        m_red = p_red;
        m_green = p_green;
        m_blue = p_blue;
        m_alpha = p_alpha;
    }

    // Compares all four bytes at once, as MEImage::SetColorKey does.
    bool operator==(const MEColor& p_other) const { return *(const DWORD*) this == *(const DWORD*) &p_other; }

    void Add(const MEColor& p_other);                // name guessed: adds each channel, at most 255
    void Lerp(const MEColor& p_to, float p_amount);  // name guessed: moves red, green and blue towards p_to
    MEColor Scaled(float p_scale) const;             // name guessed: red, green and blue times p_scale, opaque; in game/watercontrol.cpp

    BYTE m_blue;  // 0x00
    BYTE m_green; // 0x01
    BYTE m_red;   // 0x02
    BYTE m_alpha; // 0x03
};

// The fog settings the world keeps at 0xb0. Slot 0x30 of the 3D APIs takes
// them; MEOpenGL's slot 0x88 hands them to OpenGL.
struct MEWorldUnk0xb0 { // name guessed
    // MEWorld's constructor shows these defaults: exponential fog in a light
    // blue. The colour is built on the stack and copied in as one dword,
    // which a by-value default argument gives and an initializer does not.
    // ME3DAPI's member at 0x3a4 starts with them too. names guessed
    // The out-of-line copy of the default constructor, called by the level
    // editor with its own five arguments.
    // FUNCTION: GRACHTEN 0x0042c870
    MEWorldUnk0xb0(
        int p_mode = 2,
        MEColor p_color = MEColor(0x90, 0x9f, 0xdf),
        float p_start = 0.0f,
        float p_end = 1.0f,
        float p_density = 0.0001f
    ) :
        m_mode(p_mode), m_color(p_color), m_start(p_start), m_end(p_end), m_density(p_density)
    {
    }

    int m_mode;           // 0x00, name guessed: 0 off, 1 linear, 2 and 3 exponential
    MEColor m_color;      // 0x04, name guessed
    float m_start;        // 0x08, name guessed: ME3DAPI::VTable0x30 keeps it from 0.01 to 0.99, and below m_end
    float m_end;          // 0x0c, name guessed
    float m_density;      // 0x10, name guessed
};

// The colour constants of engine/mecolor.cpp that other files use (blue,
// yellow and magenta are only used there). All names guessed.
extern MEColor g_colorBlack;
extern MEColor g_colorWhite;
extern MEColor g_colorRed;
extern MEColor g_colorGreen;
extern MEColor g_colorCyan;
// The colour the texture loaders read (engine/meutil.cpp). Name not known.
extern MEColor g_unk0x522d50;

// Up to 20 planes; ME3DAPI keeps two of them, probably the view frustum before
// and after the camera transform. Name guessed.
// The functions are in engine/meplanelist.cpp.
// What ME3DAPI::DrawFace draws; the sky box keeps one per side. name guessed
struct MEModelPartUnk0x10;
class MEBoundingBox;
struct MEFace { // SIZE 0x30
    MEFace();
    ~MEFace();
    // The original's is the compiler's: member by member (0x0047a320).
    MEFace& operator=(const MEFace& p_other);

    // The number of indices it draws: the count when one is set, else the
    // rest of the index buffer from the start. Only GetWireLines
    // (engine/meface.cpp) keeps a call to it. name guessed
    // FUNCTION: GRACHTEN 0x00496730
    int GetIndexCount() const { return m_count > 0 ? m_count : m_indices->m_count - m_start; }

    MEBoundingBox GetBox() const; // name guessed: around the vertices it draws; in engine/meface.cpp
    int GetVertexCount() const;   // name guessed: as GetIndexCount; inline, defined after MEVertexBuffer
    void FlipWinding();           // name guessed: swaps the first and last index of each triangle
    const MEVector3& GetCenter(); // name guessed: the average of the vertices it draws, worked out once
    // Gives every vertex of the face a texture coordinate worked out from
    // p_position and an opaque black colour. name guessed
    void FUN_00495f00(const MEVector3& p_position); // name guessed
    void Light(undefined4 p_unk); // name guessed: sets the vertex colours from the world's lights
    MEPolygon GetTriangle(int p_index) const; // name guessed: the three corners of one triangle
    MEFace GetNormalLines() const;           // name guessed: lines from each vertex along its normal
    MEFace GetWireLines() const;             // 0x00496430, name guessed: the edges of its triangles as lines

    bool m_unk0x00;                            // 0x00
    MERefPtr<MEModelPartUnk0x10> m_unk0x04;    // 0x04, nothing is drawn without it; MEModelControl::VTable0x34 passes it to the callback
    MERefPtr<MEVertexBuffer> m_vertices;       // 0x08, name guessed
    int m_vertexStart;                         // 0x0c, name guessed
    int m_vertexCount;                         // 0x10, name guessed: as m_count, 0 or less means the rest of the buffer
    MERefPtr<MEVertexIndexBuffer> m_indices;   // 0x14, name guessed
    int m_start;                               // 0x18, name guessed
    int m_count;                               // 0x1c, name guessed
    bool m_unk0x20;                            // 0x20, set once GetCenter has filled m_unk0x24
    MEVector3 m_unk0x24;                       // 0x24, the centre GetCenter keeps
};

// GetAllFaces's static set (engine/meface.cpp), its guard, and the members of
// the set the exe has out of line. names guessed

// GLOBAL: GRACHTEN 0x00527840
// ?s_faces@?1??GetAllFaces@@YAAAV?$set@PAUMEFace@@U?$less@PAUMEFace@@@std@@V?$allocator@PAUMEFace@@@3@@std@@XZ@4V23@A

// GLOBAL: GRACHTEN 0x00527839
// ??_B?1??GetAllFaces@@YAAAV?$set@PAUMEFace@@U?$less@PAUMEFace@@@std@@V?$allocator@PAUMEFace@@@3@@std@@XZ@51

// The compiler's copy constructor, member by member: MEFace::GetNormalLines
// (engine/meface.cpp) inlines it, so the original declared none.
// SYNTHETIC: GRACHTEN 0x00496750
// ??0MEFace@@QAE@ABU0@@Z

// GetAllFaces registers this cleanup with atexit to destroy s_faces.
// SYNTHETIC: GRACHTEN 0x00495850
// ?s_faces@?1??GetAllFaces@@YAAAV?$set@PAUMEFace@@U?$less@PAUMEFace@@@std@@V?$allocator@PAUMEFace@@@3@@std@@XZ@$AV12@A

// The set constructor the out-of-line GetAllFaces calls; the exe shares it
// with the constructor of the set the path graph builds at 0x00522260.
// TEMPLATE: GRACHTEN 0x00496a50
// ??0?$set@PAUMEFace@@U?$less@PAUMEFace@@@std@@V?$allocator@PAUMEFace@@@3@@std@@QAE@ABU?$less@PAUMEFace@@@1@ABV?$allocator@PAUMEFace@@@1@@Z

// The set's insert, which the code around 0x00496070 and 0x00496430 calls;
// MEFace's constructor inlines it. The name is cut in the PDB, so the hash
// ends it.
// TEMPLATE: GRACHTEN 0x00496ac0
// ?insert@?$set@PAUMEFace@@U?$less@PAUMEFace@@@std@@V?$allocator@PAUMEFace@@@3@@std@@QAE?AU?$pair@Viterator@?$_Tree@PAUMEFace@@PAU1@U_Kfn@?$set@PAUMEFace@@U?$less@PAUMEFace@@@std@@V?$allocator@PAUMEFace@@@3@@std@@U?$less@PAUMEFace@@@4@V?$allocator@P854453a2

// _Init, shared with set<int>
// TEMPLATE: GRACHTEN 0x0044b590
// ?_Init@?$_Tree@PAUMEFace@@PAU1@U_Kfn@?$set@PAUMEFace@@U?$less@PAUMEFace@@@std@@V?$allocator@PAUMEFace@@@3@@std@@U?$less@PAUMEFace@@@4@V?$allocator@PAUMEFace@@@4@@std@@IAEXXZ

// erase(first, last)
// TEMPLATE: GRACHTEN 0x00496bb0
// ?erase@?$_Tree@PAUMEFace@@PAU1@U_Kfn@?$set@PAUMEFace@@U?$less@PAUMEFace@@@std@@V?$allocator@PAUMEFace@@@3@@std@@U?$less@PAUMEFace@@@4@V?$allocator@PAUMEFace@@@4@@std@@QAE?AViterator@12@V312@0@Z

// erase(key) when a temporary face leaves the set in GetNormalLines
// and GetWireLines.
// TEMPLATE: GRACHTEN 0x00496c60
// ?erase@?$_Tree@PAUMEFace@@PAU1@U_Kfn@?$set@PAUMEFace@@U?$less@PAUMEFace@@@std@@V?$allocator@PAUMEFace@@@3@@std@@U?$less@PAUMEFace@@@4@V?$allocator@PAUMEFace@@@4@@std@@QAEIABQAUMEFace@@@Z

// The erase the set's destructor and erase call out of line.
// TEMPLATE: GRACHTEN 0x00496db0
// ?_Erase@?$_Tree@PAUMEFace@@PAU1@U_Kfn@?$set@PAUMEFace@@U?$less@PAUMEFace@@@std@@V?$allocator@PAUMEFace@@@3@@std@@U?$less@PAUMEFace@@@4@V?$allocator@PAUMEFace@@@4@@std@@IAEXPAU_Node@12@@Z

// the pair insert returns
// TEMPLATE: GRACHTEN 0x00496d90
// ??0?$pair@Viterator@?$_Tree@PAUMEFace@@PAU1@U_Kfn@?$set@PAUMEFace@@U?$less@PAUMEFace@@@std@@V?$allocator@PAUMEFace@@@3@@std@@U?$less@PAUMEFace@@@4@V?$allocator@PAUMEFace@@@4@@std@@_N@std@@QAE@ABViterator@?$_Tree@PAUMEFace@@PAU1@U_Kfn@?$set@PAUMEFafa43d610

// _Insert, shared with other sets of pointers
// TEMPLATE: GRACHTEN 0x00496df0
// ?_Insert@?$_Tree@PAUMEFace@@PAU1@U_Kfn@?$set@PAUMEFace@@U?$less@PAUMEFace@@@std@@V?$allocator@PAUMEFace@@@3@@std@@U?$less@PAUMEFace@@@4@V?$allocator@PAUMEFace@@@4@@std@@IAE?AViterator@12@PAU_Node@12@0ABQAUMEFace@@@Z

// lower_bound
// TEMPLATE: GRACHTEN 0x00497040
// ?lower_bound@?$_Tree@PAUMEFace@@PAU1@U_Kfn@?$set@PAUMEFace@@U?$less@PAUMEFace@@@std@@V?$allocator@PAUMEFace@@@3@@std@@U?$less@PAUMEFace@@@4@V?$allocator@PAUMEFace@@@4@@std@@QAE?AViterator@12@ABQAUMEFace@@@Z

// upper_bound
// TEMPLATE: GRACHTEN 0x00497080
// ?upper_bound@?$_Tree@PAUMEFace@@PAU1@U_Kfn@?$set@PAUMEFace@@U?$less@PAUMEFace@@@std@@V?$allocator@PAUMEFace@@@3@@std@@U?$less@PAUMEFace@@@4@V?$allocator@PAUMEFace@@@4@@std@@QAE?AViterator@12@ABQAUMEFace@@@Z

// _Distance
// TEMPLATE: GRACHTEN 0x004970f0
// ?_Distance@std@@YAXViterator@?$_Tree@PAUMEFace@@PAU1@U_Kfn@?$set@PAUMEFace@@U?$less@PAUMEFace@@@std@@V?$allocator@PAUMEFace@@@3@@std@@U?$less@PAUMEFace@@@4@V?$allocator@PAUMEFace@@@4@@1@0AAIUbidirectional_iterator_tag@1@@Z

// The readers of a MESH chunk and the chunks in it. names guessed
class CGameInfoParams;
class CGameInfoFile;
class MEVertexIndexBuffer;
void ReadMaterial(CGameInfoParams& p_params, CGameInfoFile& p_file, MERefPtr<MEModelPartUnk0x10>* p_material); // in engine/iffids/ids_004751f0.cpp
void ReadVertexBuffer(CGameInfoParams& p_params, CGameInfoFile& p_file, MERefPtr<MEVertexBuffer>* p_buffer); // in engine/iffids/ids_00497170.cpp
void ReadIndexBuffer(CGameInfoParams& p_params, CGameInfoFile& p_file, MERefPtr<MEVertexIndexBuffer>* p_buffer); // in engine/iffids/ids_00497170.cpp
void ReadFace(CGameInfoParams& p_params, CGameInfoFile& p_file, MEFace* p_face); // in engine/iffids/ids_00495200.cpp
struct MEModelPart;
void ReadModelPart(CGameInfoParams& p_params, CGameInfoFile& p_file, MEModelPart* p_part); // in engine/iffids/ids_004989e0.cpp

struct MEPlaneList { // SIZE 0x144
    MEPlaneList() { m_count = 0; }
    // The side planes of a polygon seen from the eye (0, 0, 0) or, without
    // p_fromEye, from 100 behind each corner. names guessed
    MEPlaneList(const MEPolygon& p_polygon, bool p_fromEye);
    void Add(const MEPlane& p_plane);            // name guessed
    void Transform(const METransform& p_matrix); // name guessed: turns every plane

    int m_count;           // 0x00
    MEPlane m_planes[20];  // 0x04
};

// The transform arrays a 3D API draws through; see ME3DAPI::m_matrixSet.
// names guessed
struct ME3DMatrixSet { // SIZE 0x14
    ME3DMatrixSet()
        : m_allocator(std::allocator<void>()), m_arrays(NULL), m_count(0), m_unk0x0c(0), m_unk0x10(0)
    {
    }

    ~ME3DMatrixSet();

    // Frees every transform array and the pointer array itself, and resets
    // the count. name guessed
    void FreeArrays(); // 0x0047b4f0, name guessed

    // Adds p_transform at the end of the set, as the game's newer
    // std::deque<METransform>::push_back: the set is that deque. name guessed
    void FUN_0047aee0(METransform& p_transform); // 0x0047aee0, name guessed

    // The three sets copy an empty allocator byte. The element type of
    // the third set differs from the first two (see METransformQuery).
    std::allocator<void> m_allocator;       // 0x00, name and type guessed
    METransform** m_arrays;                 // 0x04, name guessed: each array holds 85 transforms; ~ME3DAPI deletes them, so not const
    unsigned int m_count;                  // 0x08, name guessed
    unsigned int m_unk0x0c;                // 0x0c
    unsigned int m_unk0x10;                // 0x10
};

// A transform number together with the set it is picked from; FUN_00478ce0
// builds one on the stack and calls Get through it. names guessed
struct METransformQuery { // SIZE 0x08, name guessed
    unsigned int m_index;             // 0x00, name guessed
    ME3DMatrixSet* m_set;             // 0x04, name guessed

    // The transform of m_index in the set, wrapping the array number by the
    // set's count once. name guessed
    const METransform* Get() const;   // 0x0047b530, name guessed

    // The same query for sets whose arrays hold 256 entries of 16 bytes
    // each: the array number is the index's high byte and the entry the low
    // byte, wrapping the array number by the set's count once. name guessed
    const char* GetEntry() const;     // 0x0047b570, name guessed
};

// One of the entries ME3DAPI keeps at 0x3fc: a face to draw with its
// transform, sorted by the position. names guessed
struct MEDrawEntry { // SIZE 0x6c
    ~MEDrawEntry();                                     // 0x0047a310
    MEDrawEntry& operator=(const MEDrawEntry& p_other); // 0x0047bf00, member by member

    // FUNCTION: GRACHTEN 0x0047c010
    // MEDrawEntry::`scalar deleting destructor'

    MEFace m_face;           // 0x00, name guessed
    METransform m_transform; // 0x30, name guessed
    MEVector3 m_position;    // 0x60, name guessed
};

// The insert into ME3DAPI's draw list and the entry's copy it calls; see the
// holder at the end of me3dapi.cpp. names guessed
// TEMPLATE: GRACHTEN 0x0047b5c0
// ?insert@?$vector@UMEDrawEntry@@V?$allocator@UMEDrawEntry@@@std@@@std@@QAEXPAUMEDrawEntry@@IABU3@@Z

// 15.73%: the original inlines MEFace's copy constructor here, where ours
// calls it (0x00496750, matched at its own address).
// TEMPLATE: GRACHTEN 0x0047be40
// ?_Construct@std@@YAXPAUMEDrawEntry@@ABU2@@Z

// The exception cleanup in ~ME3DAPI uses this out-of-line destructor.
// TEMPLATE: GRACHTEN 0x0047ae60
// ??1?$vector@UMEDrawEntry@@V?$allocator@UMEDrawEntry@@@std@@@std@@QAE@XZ

// One of the 8-byte entries ME3DAPI's destructor frees at 0x410: a reference
// and one unknown dword. The class and both names are guesses.
struct MERefEntry { // SIZE 0x08, name guessed
    // Destroys the entry and frees it when p_flags says so; every caller in
    // the exe passes 0. The shape is the one MEAudioSetting::Delete
    // (0x0041c420) has. name guessed
    void* Delete(int p_flags); // 0x0047c030, name guessed

    MERefPtr<MEReferencable> m_unk0x00; // 0x00, name guessed
    int m_unk0x04;                      // 0x04, name guessed
};

// The entries of ME3DAPI's list at 0x41c: the same layout as MERefEntry, but
// a type of its own, as the draw sort (0x0047a9d0) swaps them with a second
// std::swap (0x0047c2a0). That one differs from MERefEntry's only by its
// exception data; the linker folded the rest of the two types' code. The
// class and both names are guesses.
struct MERefEntry2 { // SIZE 0x08, name guessed
    MERefPtr<MEReferencable> m_unk0x00; // 0x00, name guessed
    int m_unk0x04;                      // 0x04, name guessed
};

// std::swap of two entries of the list at 0x41c, which the draw sort
// (0x0047a9d0) calls; kept out of line by the holder at the end of
// me3dapi.cpp.
// TEMPLATE: GRACHTEN 0x0047c2a0
// ?swap@std@@YAXAAUMERefEntry2@@0@Z

// std::swap of two entries, which the draw sort (0x0047a9d0) calls; kept out
// of line by the holder at the end of me3dapi.cpp.
// TEMPLATE: GRACHTEN 0x0047c380
// ?swap@std@@YAXAAUMERefEntry@@0@Z

// The exception cleanup in ~ME3DAPI uses this out-of-line destructor.
// TEMPLATE: GRACHTEN 0x0047aea0
// ??1?$vector@UMERefEntry@@V?$allocator@UMERefEntry@@@std@@@std@@QAE@XZ

// The element's construct, which the vector's insert, erase, _Ucopy and
// _Ufill call per element; kept out of line by the holder at the end of
// me3dapi.cpp.
// TEMPLATE: GRACHTEN 0x0047bed0
// ?_Construct@std@@YAXPAUMERefEntry@@ABU2@@Z

// The list's _Ucopy, which the insert and the erase call per range; kept out
// of line by the holder at the end of me3dapi.cpp.
// TEMPLATE: GRACHTEN 0x0047bc00
// ?_Ucopy@?$vector@UMERefEntry@@V?$allocator@UMERefEntry@@@std@@@std@@IAEPAUMERefEntry@@PBU3@0PAU3@@Z

// The list's insert, which FUN_0047a9d0 (a stub so far) calls per entry; kept
// out of line by the holder at the end of me3dapi.cpp.
// TEMPLATE: GRACHTEN 0x0047b950
// ?insert@?$vector@UMERefEntry@@V?$allocator@UMERefEntry@@@std@@@std@@QAEXPAUMERefEntry@@IABU3@@Z

// TEMPLATE: GRACHTEN 0x0047bc40
// ?_Ufill@?$vector@UMERefEntry@@V?$allocator@UMERefEntry@@@std@@@std@@IAEXPAUMERefEntry@@IABU3@@Z

// The list's _Destroy, which the inserts call on the old entries.
// TEMPLATE: GRACHTEN 0x0047b4c0
// ?_Destroy@?$vector@UMERefEntry@@V?$allocator@UMERefEntry@@@std@@@std@@IAEXPAUMERefEntry@@0@Z

// The single-entry insert, which 0x00478ce0 (a stub so far) calls; the same
// holder keeps it out of line.
// TEMPLATE: GRACHTEN 0x0047b330
// ?insert@?$vector@UMERefEntry@@V?$allocator@UMERefEntry@@@std@@@std@@QAEPAUMERefEntry@@PAU3@ABU3@@Z

// VTABLE: GRACHTEN 0x004ee4d0
class ME3DAPI {
public:
    ME3DAPI(HWND p_hwnd, int p_width, int p_height, bool p_unk0x18, int p_depth); // 0x004784a0, names guessed
    // FUNCTION: GRACHTEN 0x00478960
    // ME3DAPI::`scalar deleting destructor'
    virtual ~ME3DAPI();
    virtual CString GetName() = 0;                        // vtable+0x04, name guessed
    virtual void VTable0x08(const RECT* p_viewport);      // vtable+0x08, draws the queued entries and sets the viewport; p_viewport name guessed
    virtual void VTable0x0c(float p_near, float p_far, float p_c); // vtable+0x0c
    virtual void VTable0x10(float p_near, float p_far, float p_c); // vtable+0x10, p_near and p_far names guessed
    virtual void VTable0x14(const METransform& p_view);   // vtable+0x14, name guessed: takes the inverted camera matrix
    // The subclasses' overrides inline this one.
    // FUNCTION: GRACHTEN 0x00478910
    virtual void VTable0x18(const METransform& p_transform) // vtable+0x18
    {
        m_unk0x330 = p_transform;
        m_unk0x360 = p_transform;
        m_unk0x360.FUN_0046a9b0();
    }
    virtual void VTable0x1c();                            // vtable+0x1c, runs 0x38, 0x20, 0x3c and 0x40 twice
    virtual void VTable0x20(const MEColor& p_color) = 0;  // vtable+0x20, clears the screen to the colour
    virtual void VTable0x24(const MEColor& p_color) = 0;  // vtable+0x24, clears the viewport
    virtual void VTable0x28() = 0;                        // vtable+0x28, clears the depth buffer
    virtual void VTable0x2c(HDC p_dc);                    // vtable+0x2c
    virtual void VTable0x30(const MEWorldUnk0xb0& p_value); // vtable+0x30
    virtual METexture* CreateTexture();                   // vtable+0x34, name guessed
    virtual bool VTable0x38();                            // vtable+0x38
    virtual bool VTable0x3c();                            // vtable+0x3c
    virtual void VTable0x40() = 0;                        // vtable+0x40, OpenGL swaps the buffers here

    // Out-of-line accessors of the members below; CLevelEditor calls them.
    MEVector2* GetViewportCenter(MEVector2* p_out); // 0x0042c8a0, name guessed: writes the viewport's centre to p_out and returns it
    METransform* GetCameraTransform();   // 0x0042c8e0, name guessed
    MEWorldUnk0xb0* GetUnk0x3a4Ptr();    // 0x0042c8f0, name guessed
    MEVector3 GetCameraPosition();       // 0x004580f0, name guessed: the position of m_unk0x300, the camera's
    virtual bool VTable0x44(bool p_unk);                  // vtable+0x44
    virtual void SetPixel(const MEVector2& p_pos, const MEColor& p_color); // vtable+0x48, name guessed
    virtual void DrawLine(const MEVector2& p_from, const MEVector2& p_to, const MEColor& p_color); // vtable+0x4c, name guessed
    virtual void VTable0x50(const MEVector2& p_min, const MEVector2& p_max, const MEColor& p_color); // vtable+0x50, fills a rectangle
    virtual void DrawString(const MEVector2& p_pos, const char* p_text, const MEColor& p_color); // vtable+0x54, name guessed
    virtual MEColor GetPixel(int p_x, int p_y);           // vtable+0x58, name guessed
    virtual void VTable0x5c();                            // vtable+0x5c, reads the window size
    virtual bool VTable0x60();                            // vtable+0x60
    virtual MEVertexBuffer* CreateVertexBuffer(int p_count) = 0; // vtable+0x64, name guessed
    virtual void VTable0x68();                            // vtable+0x68
    virtual HDC GetDC() = 0;                              // vtable+0x6c, name guessed
    virtual void ReleaseDC(HDC p_dc);                     // vtable+0x70, name guessed
    virtual void VTable0x74(bool p_a, bool p_b) = 0;      // vtable+0x74
    virtual void VTable0x78(int p_mode) = 0;              // vtable+0x78
    virtual void VTable0x7c(bool p_on, float p_ref) = 0;  // vtable+0x7c, alpha test
    virtual void VTable0x80(int p_mode) = 0;              // vtable+0x80
    virtual void SetTexture(METexture* p_texture) = 0;    // vtable+0x84, name guessed
    virtual void VTable0x88(const MEWorldUnk0xb0& p_fog) = 0; // vtable+0x88, sets the fog
    virtual void DrawLines(MEVertexBuffer* p_buffer, MEIndexList* p_list, int p_firstVertex, int p_vertexCount, int p_firstIndex, int p_indexCount) = 0;     // vtable+0x8c, name guessed
    virtual void DrawTriangles(MEVertexBuffer* p_buffer, MEIndexList* p_list, int p_firstVertex, int p_vertexCount, int p_firstIndex, int p_indexCount) = 0; // vtable+0x90, name guessed

    // Switches drawing to the screen's own space, flat and from 0 to 1, and
    // back: p_on keeps the projection and both matrices and sets the flat
    // ones; off puts them back. p_aspect keeps the window's aspect. names
    // guessed. FUN_00479090 (not decompiled yet) puts the projection kept in
    // m_unk0x3e4 back.
    void FUN_00478ce0(bool p_on, bool p_aspect);
    void FUN_00479090();
    void FUN_0047a7d0();

    // Name guessed. The overrides of slot 0x14 start with it.
    void SetView(const METransform& p_view)
    {
        FUN_0047a7d0();
        m_unk0x2d0 = p_view;
        m_unk0x300 = p_view;
        m_unk0x300.FUN_0046a9b0();
        m_unk0x18c = m_unk0x48;
        m_unk0x18c.Transform(m_unk0x300);
    }
    void FUN_00478f30(); // 0x00478f30, the subclasses call it when they are set up
    void FUN_0047a410(MEFace* p_face);   // name guessed: DrawFace, sets the material state and draws the face
    void UpdateClipPlanes();              // 0x004798f0, name guessed: the frustum planes from the projection
    void FUN_00478f60(); // 0x00478f60, the subclasses call it when they are destroyed
    void FUN_00479850(); // 0x00479850
    MEVector2 Project(const MEVector3& p_point); // name guessed: a point in camera space to the screen
    MELine Unproject(int p_x, int p_y);          // name guessed: a point on the screen to a line in camera space
    void FUN_00479870(); // 0x00479870
    void DrawFace(MEFace* p_face); // name guessed
    void DrawFaceOnce(MEFace* p_face); // name guessed: draws it, then drops its buffers
    // Gives the face a vertex buffer room for p_vertexCount vertices and an
    // index buffer room for p_indexCount indices, and points the face at the
    // space it took. name guessed
    void FUN_0047a9d0(MEFace* p_face, int p_vertexCount, int p_indexCount, undefined4 p_unk); // 0x0047a9d0, name guessed

    // The out-of-line destroys of the queued entries and of the reference
    // entries: the original's newer STL keeps those loops out of line, where
    // VC6 SP4's inlines them into clear() and ~vector(). names guessed
    void DestroyDrawEntries(MEDrawEntry* p_first, MEDrawEntry* p_last); // 0x0047b300, name guessed

    bool m_unk0x04;             // 0x04, slot 0x40 of MEGDI keeps whether the copy worked
    undefined m_unk0x05[0x03];  // 0x05
    HWND m_hwnd;                // 0x08, name guessed: GetClientRect reads it
    int m_width;                // 0x0c, name guessed
    int m_height;               // 0x10, name guessed
    undefined4 m_unk0x14;       // 0x14
    bool m_unk0x18;             // 0x18, slot 0x5c reads the window size only when set
    RECT m_viewport;            // 0x1c, name guessed: OpenGL's glViewport uses it
    int m_projection;           // 0x2c, name guessed: 1 perspective, else orthographic
    float m_near;               // 0x30, name guessed: of the last projection
    float m_far;                // 0x34, name guessed
    float m_fovX;               // 0x38, name guessed: MED3D's projection takes the tangent of half of it
    float m_fovY;               // 0x3c, name guessed
    float m_unk0x40;            // 0x40, MED3D's projection divides 1 by it
    float m_unk0x44;            // 0x44
    MEPlaneList m_unk0x48;      // 0x48
    MEPlaneList m_unk0x18c;     // 0x18c, m_unk0x48 turned by the camera; slot 0x14 sets it
    METransform m_unk0x2d0;     // 0x2d0, ME3DSWAPI's slot 0x18 multiplies by it
    METransform m_unk0x300;     // 0x300, its position is the camera's (MEDirectionalLightControl::VTable0x44)
    METransform m_unk0x330;     // 0x330
    METransform m_unk0x360;     // 0x360
    int m_unk0x390;             // 0x390, MED3D copies its 0x4e0 here; OpenGL's largest texture size
    int m_unk0x394;             // 0x394, MED3D copies its 0x4e4 here; OpenGL's largest texture size
    HDC m_unk0x398;             // 0x398, set by slot 0x2c; OpenGL prefers it to m_hdc
    HDC m_hdc;                  // 0x39c, name guessed
    undefined4 m_unk0x3a0;      // 0x3a0
    MEWorldUnk0xb0 m_unk0x3a4;  // 0x3a4, set by slot 0x30
    bool m_unk0x3b8;            // 0x3b8, when set a texture gets its first image only

    // What FUN_00479870 picks a transform from: m_arrays points at m_count
    // arrays of 85 transforms each, and the two counters at 0x0c and 0x10 say
    // which of them is next. All names guessed.
    ME3DMatrixSet m_matrixSet;  // 0x3bc, name guessed
    ME3DMatrixSet m_unk0x3d0;   // 0x3d0, name guessed: two more sets like 0x3bc; ~ME3DAPI frees them
    ME3DMatrixSet m_unk0x3e4;   // 0x3e4
    bool m_unk0x3f8;            // 0x3f8, name guessed: slot FUN_0047a410 also draws the normals when set
    undefined m_unk0x3f9[0x03]; // 0x3f9
    std::vector<MEDrawEntry> m_drawList; // 0x3fc, name guessed: slot 0x08 draws them far to near

    // FUN_00478f60 empties the two entry lists and ~ME3DAPI (0x00478980)
    // frees them. A VC6 vector is 16 bytes, so the first entry of the
    // list at 0x40c sits at 0x410 and the one at 0x41c at 0x420. Names guessed.
    std::vector<MERefEntry> m_unk0x40c; // 0x40c, name guessed
    std::vector<MERefEntry2> m_unk0x41c; // 0x41c, name guessed
};

// VTABLE: GRACHTEN 0x004ef7fc
class ME3DSWAPI : public ME3DAPI {
public:
    ME3DSWAPI(HWND p_hwnd, int p_width, int p_height, bool p_unk0x18, int p_depth);
    // FUNCTION: GRACHTEN 0x004b1b70
    // ME3DSWAPI::`scalar deleting destructor'
    virtual ~ME3DSWAPI();
    void VTable0x0c(float p_near, float p_far, float p_c); // vtable+0x0c
    void VTable0x10(float p_near, float p_far, float p_c); // vtable+0x10
    MEVertexBuffer* CreateVertexBuffer(int p_count); // vtable+0x64, name guessed
    void VTable0x14(const METransform& p_view);       // vtable+0x14
    void VTable0x18(const METransform& p_transform);  // vtable+0x18
    void DrawLines(MEVertexBuffer* p_buffer, MEIndexList* p_list, int p_firstVertex, int p_vertexCount, int p_firstIndex, int p_indexCount); // vtable+0x8c, does nothing here
    void DrawTriangles(MEVertexBuffer* p_buffer, MEIndexList* p_list, int p_firstVertex, int p_vertexCount, int p_firstIndex, int p_indexCount); // vtable+0x90, name guessed
    virtual void DrawPolygon(MEPolygon* p_polygon) = 0;   // vtable+0x94, name guessed: fills it
    virtual void DrawLine(MEVertex* p_vertices) = 0;      // vtable+0x98, name guessed: from the first vertex to the second

    void SetProjection(); // name guessed: fills m_scaleX to m_depthOffset from the projection

    METransform m_unk0x42c;     // 0x42c, m_unk0x2d0 times the transform
    float m_scaleX;             // 0x45c, name guessed
    float m_centerX;            // 0x460, name guessed
    float m_scaleY;             // 0x464, name guessed: negative, the screen's y goes down
    float m_centerY;            // 0x468, name guessed
    float m_depthScale;         // 0x46c, name guessed: the far plane lands at g_maxDepth
    float m_depthOffset;        // 0x470, name guessed
    int m_unk0x474;             // 0x474, name guessed: how many m_unk0x478 has room for
    MEVector3* m_unk0x478;      // 0x478, name guessed: the vertices DrawTriangles has moved by m_unk0x42c; deleted by the destructor
};

// VTABLE: GRACHTEN 0x004eea5c
class MED3D : public ME3DAPI {
public:
    MED3D(HWND p_hwnd, int p_width, int p_height, bool p_unk0x18, int p_depth, GUID* p_driver, GUID* p_device); // names guessed
    // FUNCTION: GRACHTEN 0x0048ff10
    // MED3D::`scalar deleting destructor'
    virtual ~MED3D();
    void FUN_0048ff90(); // releases the DirectDraw and Direct3D objects
    static bool IsDirectDraw7Available(); // name guessed
    bool CreateDirectDraw(GUID* p_driver); // name guessed: also sets the window's cooperative level and the display mode
    bool CreateSurfaces();                // name guessed: the primary surface and the one drawn to
    bool CreateDevice(GUID* p_device);   // name guessed: also prints the device caps
    bool CreateZBuffer();                // name guessed
    bool RestoreSurfaces(); // name guessed: after a lost surface
    void FUN_004921e0(const METransform& p_transform, float* p_matrix); // not decompiled yet; makes a 4x4 Direct3D matrix
    void VTable0x0c(float p_near, float p_far, float p_c); // vtable+0x0c, also sets the projection
    void VTable0x10(float p_near, float p_far, float p_c); // vtable+0x10, also sets the projection
    void VTable0x7c(bool p_on, float p_ref); // vtable+0x7c, alpha test, or colour keying without it
    void VTable0x40(); // vtable+0x40, shows the back buffer
    void VTable0x88(const MEWorldUnk0xb0& p_fog); // vtable+0x88, sets the fog
    bool VTable0x38();          // vtable+0x38, begins the scene
    bool VTable0x3c();          // vtable+0x3c, ends the scene
    bool VTable0x44(bool p_unk); // vtable+0x44
    CString GetName();         // vtable+0x04
    METexture* CreateTexture(); // vtable+0x34, name guessed
    bool VTable0x60();         // vtable+0x60
    void SetDefaultStates();   // 0x00491bb0, name guessed: the constructor's render and texture stage states
    MEVertexBuffer* CreateVertexBuffer(int p_count); // vtable+0x64, name guessed
    HDC GetDC();               // vtable+0x6c, name guessed
    void ReleaseDC(HDC p_dc);  // vtable+0x70, name guessed
    void SetTexture(METexture* p_texture); // vtable+0x84, name guessed
    void VTable0x68();         // vtable+0x68
    bool FindTextureFormats(); // name guessed: asks the device and fills in the missing ones
    void VTable0x08(const RECT* p_viewport);         // vtable+0x08, also sets the viewport
    void VTable0x14(const METransform& p_view);      // vtable+0x14
    void VTable0x18(const METransform& p_transform); // vtable+0x18, also hands it to the device
    void VTable0x20(const MEColor& p_color);         // vtable+0x20, clears the screen to the colour
    void VTable0x24(const MEColor& p_color); // vtable+0x24, clears the viewport to the colour
    void VTable0x28();                   // vtable+0x28, clears the depth buffer
    void VTable0x74(bool p_a, bool p_b); // vtable+0x74, Z function and Z writes
    void VTable0x78(int p_mode);         // vtable+0x78, blend mode
    void VTable0x80(int p_mode);         // vtable+0x80, cull mode
    void DrawLines(MEVertexBuffer* p_buffer, MEIndexList* p_list, int p_firstVertex, int p_vertexCount, int p_firstIndex, int p_indexCount);     // vtable+0x8c, name guessed
    void DrawTriangles(MEVertexBuffer* p_buffer, MEIndexList* p_list, int p_firstVertex, int p_vertexCount, int p_firstIndex, int p_indexCount); // vtable+0x90, name guessed

    bool m_unk0x42c;               // 0x42c, CMovieModule keeps the API only when set
    undefined m_unk0x42d[0x03];    // 0x42d
    GUID m_deviceGuid;             // 0x430, name guessed: the Direct3D device CreateDevice made
    bool m_videoTextures;          // 0x440, name guessed: textures go to video memory and are managed
    bool m_hardware;               // 0x441, name guessed: vertex buffers go to system memory without it
    undefined m_unk0x442[0x02];    // 0x442
    IMEDirectDraw7* m_ddraw;       // 0x444, name guessed
    LPDIRECTDRAWSURFACE m_primary; // 0x448, name guessed: slot 0x40 flips it or blits to it; released by FUN_0048ff90
    LPDIRECTDRAWSURFACE m_surface; // 0x44c, name guessed: GetDC and ReleaseDC go to it
    LPDIRECTDRAWSURFACE m_zbuffer; // 0x450, name guessed: slot 0x28 needs it
    IMED3D7* m_d3d;                // 0x454, name guessed; released by FUN_0048ff90
    IMED3DDevice* m_device;        // 0x458, name guessed
    MED3DDeviceDesc7 m_caps;       // 0x45c, name guessed: what the device can do
    // The texture formats FindTextureFormats picks. names guessed
    DDPIXELFORMAT m_rgb8;          // 0x548, slot 0x68 copies m_rgb16 here
    DDPIXELFORMAT m_rgb16;         // 0x568
    DDPIXELFORMAT m_rgba16;        // 0x588
    DDPIXELFORMAT m_rgb32;         // 0x5a8, 24 or 32 bits
    DDPIXELFORMAT m_rgba32;        // 0x5c8
};

// VTABLE: GRACHTEN 0x004eef10
class MEGDI : public ME3DSWAPI {
public:
    MEGDI(HWND p_hwnd);
    // FUNCTION: GRACHTEN 0x004a4d50
    // MEGDI::`scalar deleting destructor'
    virtual ~MEGDI();
    CString GetName(); // vtable+0x04
    void VTable0x20(const MEColor& p_color); // vtable+0x20, fills the back buffer with the colour
    void VTable0x24(const MEColor& p_color); // vtable+0x24, fills the viewport with the colour
    void VTable0x40(); // vtable+0x40, copies the back buffer to the window
    void VTable0x5c(); // vtable+0x5c, also makes a new back buffer of the window's size
    void VTable0x28(); // vtable+0x28, not decompiled yet
    void VTable0x74(bool p_a, bool p_b); // vtable+0x74, not decompiled yet
    void VTable0x78(int p_mode); // vtable+0x78, not decompiled yet
    void VTable0x7c(bool p_on, float p_ref); // vtable+0x7c, not decompiled yet
    void VTable0x80(int p_mode); // vtable+0x80, not decompiled yet
    void SetTexture(METexture* p_texture); // vtable+0x84, not decompiled yet
    void VTable0x88(const MEWorldUnk0xb0& p_fog); // vtable+0x88, not decompiled yet
    void DrawPolygon(MEPolygon* p_polygon); // vtable+0x94
    void DrawLine(MEVertex* p_vertices);   // vtable+0x98
    HDC GetDC();       // vtable+0x6c, name guessed

    HDC m_dc;               // 0x47c, name guessed
    HBITMAP m_bitmap;       // 0x480, name guessed: the back buffer
    HGDIOBJ m_oldBitmap;    // 0x484, name guessed: what m_dc had selected before
};

// The pixel format MEGenesisDriver's slot 0x34 takes. names guessed
struct MEGenesisPixelFormat {
    int m_format; // 0x00, 7 (16-bit), 1 (8-bit with palette) or 0xf (the palette)
    int m_flags;  // 0x04
};

// The table of functions at 0x480 of MEGenesis, probably the Genesis
// driver. Plain function pointers: slot 0x40 jumps through one without
// passing an object. name guessed
// A corner as the Genesis driver draws it: screen position, texture
// coordinates and colour, each channel 0 to 255. names follow the Genesis3D
// SDK's DRV_TLVertex and are guessed
struct GE_TLVertex { // SIZE 0x24
    float x, y, z; // 0x00
    float u, v;    // 0x0c
    float r, g, b; // 0x14
    float a;       // 0x20
};

struct MEGenesisDriver {
    undefined m_unk0x00[0x24];                    // 0x00
    void (*m_unk0x24)();                          // 0x24, MEGenesis's destructor calls it
    undefined m_unk0x28[0x0c];                    // 0x28
    // 0x34, makes a texture handle; 0 on failure. name guessed
    undefined4(__fastcall* m_createTexture)(int p_width, int p_height, int p_levels, MEGenesisPixelFormat* p_format);
    void(__fastcall* m_unk0x38)(undefined4 p_handle); // 0x38, frees a texture handle
    // 0x3c and 0x40 lock and unlock one level of a texture. names guessed
    undefined4(__fastcall* m_lock)(undefined4 p_handle, int p_level, void** p_bits);
    undefined4(__fastcall* m_unlock)(undefined4 p_handle, int p_level);
    // 0x44, gives a texture the palette texture p_palette. name guessed
    undefined4(__fastcall* m_setPalette)(undefined4 p_handle, undefined4 p_palette);
    undefined m_unk0x48[0x10];                    // 0x48
    BOOL(__fastcall* m_unk0x58)(undefined4 p_a, undefined4 p_b, RECT* p_rect); // 0x58
    void (*m_unk0x5c)();                          // 0x5c
    undefined m_unk0x60[0x18];                    // 0x60
    // 0x78 and 0x80 draw a polygon, without and with a texture. names guessed
    void(__fastcall* m_renderGouraudPoly)(GE_TLVertex* p_vertices, int p_count, undefined4 p_flags);
    undefined4 m_unk0x7c;                         // 0x7c
    void(__fastcall* m_renderTexturePoly)(GE_TLVertex* p_vertices, int p_count, undefined4 p_texture, undefined4 p_flags);
};

// Genesis3D's vector and transform types, which the game links in; its two
// helpers are in engine/genesis.h. The names follow the Genesis3D SDK and are
// guessed: nothing in the exe names them.
struct geVec3d {
    float X; // 0x00
    float Y; // 0x04
    float Z; // 0x08
};

struct geXForm3d { // SIZE 0x30
    float AX, AY, AZ; // 0x00
    float BX, BY, BZ; // 0x0c
    float CX, CY, CZ; // 0x18
    geVec3d Translation; // 0x24
};

void __fastcall geVec3d_Set(geVec3d* p_v, float p_x, float p_y, float p_z);
void __fastcall geXForm3d_SetIdentity(geXForm3d* p_m);

// What MEGenesis's slot 0x38 resets. name guessed
struct MEGenesisState { // SIZE 0xb0
    undefined m_unk0x00[0x30]; // 0x00
    geXForm3d m_xform;         // 0x30
    geVec3d m_unk0x60;         // 0x60
    float m_unk0x6c;           // 0x6c
    float m_unk0x70;           // 0x70
    float m_unk0x74[5];        // 0x74
    undefined m_unk0x88[0x28]; // 0x88
};

// VTABLE: GRACHTEN 0x004eefb0
class MEGenesis : public ME3DSWAPI {
public:
    MEGenesis(HWND p_hwnd, int p_width, int p_height, bool p_windowed); // 0x004a52a0, not decompiled yet; names guessed
    // FUNCTION: GRACHTEN 0x004a55a0
    // MEGenesis::`scalar deleting destructor'
    virtual ~MEGenesis();
    CString GetName();                     // vtable+0x04
    METexture* CreateTexture();            // vtable+0x34, name guessed
    bool VTable0x38();                     // vtable+0x38, resets the state and the viewport
    void VTable0x40();                     // vtable+0x40
    void VTable0x74(bool p_a, bool p_b);   // vtable+0x74, clears flag 4 / 8 when true
    void VTable0x78(BOOL p_on);            // vtable+0x78, sets flag 1
    void VTable0x20(const MEColor& p_color); // vtable+0x20, not decompiled yet
    void VTable0x24(const MEColor& p_color); // vtable+0x24, not decompiled yet
    void VTable0x28();                     // vtable+0x28, not decompiled yet
    HDC GetDC();                           // vtable+0x6c, not decompiled yet
    void VTable0x7c(bool p_on, float p_ref); // vtable+0x7c, not decompiled yet
    void VTable0x80(int p_mode);           // vtable+0x80, not decompiled yet
    void SetTexture(METexture* p_texture); // vtable+0x84, name guessed
    void VTable0x88(const MEWorldUnk0xb0& p_fog); // vtable+0x88, not decompiled yet
    void DrawPolygon(MEPolygon* p_polygon); // vtable+0x94
    void DrawLine(MEVertex* p_vertices);   // vtable+0x98, not decompiled yet

    HMODULE m_library;           // 0x47c, name guessed: freed by the destructor
    MEGenesisDriver* m_driver;   // 0x480, name guessed
    MEGenesisState m_state;      // 0x484, name guessed
    undefined4 m_flags;          // 0x534, name guessed
    undefined4 m_texture;        // 0x538, name guessed: the handle of the texture set last
};

// VTABLE: GRACHTEN 0x004ef050
class MEOpenGL : public ME3DAPI {
public:
    MEOpenGL(HWND p_hwnd, int p_width, int p_height, bool p_windowed, int p_depth, const char* p_library); // names guessed
    // FUNCTION: GRACHTEN 0x004a5c50
    // MEOpenGL::`scalar deleting destructor'
    virtual ~MEOpenGL();
    CString GetName();                                     // vtable+0x04
    void VTable0x08(const RECT* p_viewport);               // vtable+0x08, also sets the viewport
    void VTable0x0c(float p_near, float p_far, float p_c); // vtable+0x0c, also sets a perspective projection
    void VTable0x10(float p_near, float p_far, float p_c); // vtable+0x10, also sets an orthographic projection
    void VTable0x88(const MEWorldUnk0xb0& p_fog); // vtable+0x88
    void VTable0x14(const METransform& p_view);            // vtable+0x14
    void VTable0x18(const METransform& p_transform);       // vtable+0x18, also loads the model-view matrix
    void VTable0x20(const MEColor& p_color);               // vtable+0x20
    void VTable0x24(const MEColor& p_color);               // vtable+0x24, clears the viewport
    void VTable0x28();                                     // vtable+0x28, clears the depth buffer
    METexture* CreateTexture();                            // vtable+0x34, name guessed
    bool VTable0x3c();                                     // vtable+0x3c
    void VTable0x40();                                     // vtable+0x40, swaps the buffers
    void SetPixel(const MEVector2& p_pos, const MEColor& p_color); // vtable+0x48, name guessed
    void VTable0x50(const MEVector2& p_min, const MEVector2& p_max, const MEColor& p_color); // vtable+0x50, clears to black
    MEVertexBuffer* CreateVertexBuffer(int p_count);  // vtable+0x64, name guessed
    // vtable+0x6c, name guessed. MEGenesis uses the same function. Inline:
    // the constructor inlines it.
    // FUNCTION: GRACHTEN 0x004a5c30
    HDC GetDC() { return m_unk0x398 ? m_unk0x398 : m_hdc; }
    bool SetFullscreen(); // name guessed: the display to m_width x m_height at m_unk0x14 bits, the window over all of it
    void VTable0x74(bool p_a, bool p_b);                   // vtable+0x74, depth test and depth writes
    void VTable0x78(int p_mode);                           // vtable+0x78, blend mode
    void VTable0x7c(bool p_on, float p_ref);               // vtable+0x7c, alpha test
    void VTable0x80(int p_mode);                           // vtable+0x80, face culling
    void SetTexture(METexture* p_texture);                 // vtable+0x84, name guessed
    void DrawLines(MEVertexBuffer* p_buffer, MEIndexList* p_list, int p_firstVertex, int p_vertexCount, int p_firstIndex, int p_indexCount);     // vtable+0x8c, name guessed
    void DrawTriangles(MEVertexBuffer* p_buffer, MEIndexList* p_list, int p_firstVertex, int p_vertexCount, int p_firstIndex, int p_indexCount); // vtable+0x90, name guessed

    HGLRC m_context;            // 0x42c, name guessed: the destructor deletes it
};

// The 3D API in use. name guessed
extern ME3DAPI* g_unk0x522e6c;

// std::fill_n over dwords; see the pointer next to CopyInts in me3dapi.cpp.
// The element type is a guess. name guessed
// TEMPLATE: GRACHTEN 0x0047bd50
// ?fill_n@std@@YAXPAHIABH@Z

#endif // ME3DAPI_H
