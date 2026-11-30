#ifndef MEVERTEXBUFFER_H
#define MEVERTEXBUFFER_H

#include "engine/mecontrol.h"
#include "engine/me3dapi.h"

// The class chain comes from the RTTI. Only the matched slots are declared.

class MEVertexBuffer : public MEReferencable {
};

// One vertex of MEDefVertexBuffer. name guessed
struct MEVertex { // SIZE 0x24
    float m_position[3];       // 0x00, name guessed
    undefined m_unk0x0c[0x0c]; // 0x0c
    MEColor m_color;           // 0x18, name guessed
    float m_texCoord[2];       // 0x1c, name guessed
};

// VTABLE: GRACHTEN 0x004eeb14
class MEDefVertexBuffer : public MEVertexBuffer {
public:
    virtual void VTable0x0c(undefined4 p_unk); // vtable+0x0c
    virtual void VTable0x10();                 // vtable+0x10

    int m_count;           // 0x08, name guessed
    MEVertex* m_vertices;  // 0x0c, name guessed
    undefined4 m_unk0x10;  // 0x10, flags: OpenGL swaps red and blue unless bit 4 is set
};

// VTABLE: GRACHTEN 0x004ef8b4
class MEOpenGLVertexBuffer : public MEDefVertexBuffer {
public:
    void VTable0x0c(undefined4 p_flags); // vtable+0x0c
    void VTable0x10();                   // vtable+0x10
};

// The Direct3D vertex buffer object behind MED3DVertexBuffer. Only the called
// slots have their arguments filled in.
struct IMED3DVertexBuffer : public IUnknown { // name guessed
    virtual HRESULT __stdcall VTable0x0c() = 0;                                      // vtable+0x0c
    virtual HRESULT __stdcall VTable0x10() = 0;                                      // vtable+0x10
    virtual HRESULT __stdcall VTable0x14() = 0;                                      // vtable+0x14
    virtual HRESULT __stdcall VTable0x18() = 0;                                      // vtable+0x18
    virtual HRESULT __stdcall VTable0x1c(IMED3DDevice* p_device, undefined4 p_unk) = 0; // vtable+0x1c
};

// VTABLE: GRACHTEN 0x004ef7c4
class MED3DVertexBuffer : public MEVertexBuffer {
public:
    virtual void VTable0x08(); // vtable+0x08
    virtual void VTable0x10(); // vtable+0x10

    undefined m_unk0x08[0x08];       // 0x08
    undefined4 m_unk0x10;            // 0x10
    MED3D* m_api;                    // 0x14, name guessed
    IMED3DVertexBuffer* m_buffer;    // 0x18, name guessed
};

#endif // MEVERTEXBUFFER_H
