/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
#ifndef MEVERTEXBUFFER_H
#define MEVERTEXBUFFER_H

#include "engine/mecontrol.h"
#include "engine/me3dapi.h"

// The class chain comes from the RTTI. Only the matched slots are declared.

// One vertex of the buffers. name guessed
struct MEVertex { // SIZE 0x24
    // The shape comes from the new[] in MEDefVertexBuffer::SetCount; the
    // exe also keeps one out-of-line copy (0x0044e9a0), which the sky box
    // control's corners are built with.
    // FUNCTION: GRACHTEN 0x0044e9a0
    MEVertex() : m_position(0.0f, 0.0f, 0.0f), m_normal(0.0f, 0.0f, 0.0f)
    {
        m_texCoord[0] = 0.0f;
        m_texCoord[1] = 0.0f;
    }

    // The in-game map's quad is built with it; the exe keeps one out-of-line
    // copy (0x00449110). The texture coordinate is copied through an
    // out-of-line copy constructor of an 8-byte vector (0x0043ad50) where the
    // map inlines this constructor. names guessed
    // FUNCTION: GRACHTEN 0x00449110
    MEVertex(const MEVector3& p_position, const MEColor& p_color, const MEVector2& p_texCoord)
        : m_position(p_position), m_normal(0.0f, 0.0f, 0.0f), m_color(p_color)
    {
        m_texCoord[0] = p_texCoord.m_x;
        m_texCoord[1] = p_texCoord.m_y;
    }

    // CMissileTrail::Draw copies both through a temporary. name guessed
    void SetTexCoord(const MEVector2& p_texCoord)
    {
        m_texCoord[0] = p_texCoord.m_x;
        m_texCoord[1] = p_texCoord.m_y;
    }

    MEVector3 m_position; // 0x00, name guessed
    MEVector3 m_normal;   // 0x0c, name guessed
    MEColor m_color;      // 0x18, name guessed
    float m_texCoord[2];  // 0x1c, name guessed
};

// The corners the software APIs fill. name guessed
struct MEPolygon { // SIZE 0x2d4
    void AddVertex(const MEVertex& p_vertex); // name guessed
    MEPlane GetPlane() const;                 // name guessed: through the first three corners
    bool Clip(const MEPlane& p_plane);        // name guessed: false when less than a triangle is left in front of the plane
    bool ClipAll(const MEPlaneList& p_planes); // name guessed: stops at the first plane that fails

    int m_count;              // 0x00
    MEVertex m_vertices[20];  // 0x04, AddVertex stops at 20
};

// Fills an MEFace triangle by triangle; MESkyBoxControl's constructor builds
// its sides with one on the stack. name guessed
class MEFaceBuilder { // SIZE 0x10
public:
    MEFaceBuilder(MEFace* p_face); // gives the face new buffers of 16
    // Empty and out of line: the linker folded it into the shared empty
    // function 0x004b58e0 (engine/audio/menullaudio.h), which the sky box calls.
    ~MEFaceBuilder();
    void AddTriangle(MEVertex& p_a, MEVertex& p_b, MEVertex& p_c); // gives the corners the face's normal
    void AddVertex(const MEVertex& p_vertex);                      // adds the normal to a matching vertex or appends a new one
    void Reserve(int p_count);                                     // doubles a buffer that has no room for p_count more
    void Finish();                                                 // gives the buffers their final sizes and normalizes the normals

    MEFace* m_face;          // 0x00
    int m_vertexCount;       // 0x04
    int m_indexCount;        // 0x08
    float m_smoothingCosine; // 0x0c, corners at a smaller angle share a vertex; just under a right angle by default
};

class MEVertexBuffer : public MEReferencable {
public:
    MEVertexBuffer(int p_count) : m_count(p_count), m_vertices(NULL), m_lockFlags(0) {}

    virtual void SetCount(int p_count) = 0;    // vtable+0x04, keeps the vertices that still fit
    virtual void Optimize() = 0;               // vtable+0x08
    virtual void Lock(undefined4 p_flags) = 0; // vtable+0x0c, before m_vertices is used; p_flags: 1 read, 2 write, 4 drop the old contents, 8 only write vertices not drawn yet
    virtual void Unlock() = 0;                 // vtable+0x10

    // The functions are in engine/medefvertexbuffer.cpp. Names guessed. The
    // two setters work on p_count vertices from p_start, or on the rest of
    // the buffer when p_count is 0 or less.
    void SetNormal(const MEVector3& p_normal, int p_start, int p_count);
    void SetColor(const MEColor& p_color, int p_start, int p_count);
    void Transform(const METransform& p_matrix); // moves every position by the matrix

    int m_count;            // 0x08
    MEVertex* m_vertices;   // 0x0c
    undefined4 m_lockFlags; // 0x10, 0 when it is not locked
};

// VTABLE: GRACHTEN 0x004eeb14
class MEDefVertexBuffer : public MEVertexBuffer {
public:
    MEDefVertexBuffer(int p_count);
    // FUNCTION: GRACHTEN 0x00497920
    // MEDefVertexBuffer::`scalar deleting destructor'
    virtual ~MEDefVertexBuffer();
    void SetCount(int p_count);   // vtable+0x04
    void Optimize() {}            // vtable+0x08
    void Lock(undefined4 p_flags); // vtable+0x0c
    void Unlock();              // vtable+0x10
};

// VTABLE: GRACHTEN 0x004ef8b4
class MEOpenGLVertexBuffer : public MEDefVertexBuffer {
public:
    MEOpenGLVertexBuffer(int p_count);
    // The destructor is the compiler's.
    // FUNCTION: GRACHTEN 0x004b5bb0
    // MEOpenGLVertexBuffer::`scalar deleting destructor'

    // FUNCTION: GRACHTEN 0x004b5bd0
    // MEOpenGLVertexBuffer::~MEOpenGLVertexBuffer

    void Lock(undefined4 p_flags); // vtable+0x0c
    void Unlock();                   // vtable+0x10
};

// The Direct3D vertex buffer object behind MED3DVertexBuffer. Only the called
// slots have their arguments filled in.
struct IMED3DVertexBuffer : public IUnknown { // name guessed
    virtual HRESULT __stdcall Lock(DWORD p_flags, LPVOID* p_data, LPDWORD p_size) = 0; // vtable+0x0c
    virtual HRESULT __stdcall Unlock() = 0;                                          // vtable+0x10
    virtual HRESULT __stdcall ProcessVertices() = 0;                                      // vtable+0x14
    virtual HRESULT __stdcall GetVertexBufferDesc() = 0;                                      // vtable+0x18
    virtual HRESULT __stdcall Optimize(IMED3DDevice* p_device, undefined4 p_flags) = 0; // vtable+0x1c
};

// VTABLE: GRACHTEN 0x004ef7c4
class MED3DVertexBuffer : public MEVertexBuffer {
public:
    MED3DVertexBuffer(MED3D* p_api, int p_count);
    // FUNCTION: GRACHTEN 0x004b00d0
    // MED3DVertexBuffer::`scalar deleting destructor'
    virtual ~MED3DVertexBuffer();
    void SetCount(int p_count);      // vtable+0x04
    void Optimize();                 // vtable+0x08
    void Lock(undefined4 p_flags); // vtable+0x0c
    void Unlock();                 // vtable+0x10

    MED3D* m_api;                    // 0x14, name guessed
    IMED3DVertexBuffer* m_buffer;    // 0x18, name guessed
};

// A vertex buffer of the current 3D API, or a plain one when there is none
// and p_allowDefault is set.
MEVertexBuffer* MECreateVertexBuffer(int p_count, bool p_allowDefault);

// A new buffer with the same vertices. names guessed
MEVertexBuffer* MECopyVertexBuffer(MEVertexBuffer* p_source, bool p_allowDefault);

// Inline here, where the buffer is complete. VC6 inlines it in
// engine/meface.cpp; the wire box (0x0048dd80) calls this copy.
// FUNCTION: GRACHTEN 0x00484680
inline int MEFace::GetVertexCount() const
{
    return m_vertexCount > 0 ? m_vertexCount : m_vertices->m_count - m_vertexStart;
}

// The index of the last vertex the face draws. MEFace::Light and
// MEAmbientLight's slot 0x08 walk the vertices up to it. name guessed
inline int LastVertex(const MEFace& p_face)
{
    int start = p_face.m_vertexStart;
    int count = p_face.m_vertexCount; // name guessed
    if (count <= 0) {
        count = p_face.m_vertices->m_count - start;
    }
    return count + start - 1;
}

#endif // MEVERTEXBUFFER_H
