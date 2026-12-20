#include "engine/me3dapi.h"
#include "engine/memath.h"
#include "engine/methreedwords.h"
#include "engine/mevertexbuffer.h"
#include "game/unknowns.h" // CRefHolder::AddRefHolder (0x00403f20)

#include <set>

namespace std {
// The game's newer <xtree> clears the size after setting both sentinels;
// VC6 SP4's header writes _Size = 0 before them. The set of every face builds
// its tree with it (0x0044b590).
template<>
inline void _Tree<MEFace*, MEFace*, set<MEFace*, less<MEFace*>, allocator<MEFace*> >::_Kfn,
    less<MEFace*>, allocator<MEFace*> >::_Init()
{
    _Nil = _Buynode(0, _Black);
    _Isnil(_Nil) = 1;
    _Left(_Nil) = 0, _Right(_Nil) = 0;
    _Head = _Buynode(_Nil, _Red);
    _Lmost() = _Head, _Rmost() = _Head;
    _Size = 0;
}
}


DECOMP_SIZE_ASSERT(MEFace, 0x30)

// Every face there is: each one adds itself and takes itself out again. The
// set is a static of the function both call. The definition sits further
// down, where the exe's function order puts its 0x004963f0 copy.
// names guessed
inline std::set<MEFace*>& GetAllFaces(); // name guessed

// Inline, so that GetNormalLines below expands it as the exe does; the
// other files call this copy.
// FUNCTION: GRACHTEN 0x00495660
inline MEFace::MEFace()
    : m_unk0x00(false), m_vertexStart(0), m_vertexCount(0), m_start(0), m_count(0), m_unk0x20(false),
      m_unk0x24(0.0f, 0.0f, 0.0f)
{
    GetAllFaces().insert(this);
}

// The other files call the constructor out of line. Declared inline, it gets
// no out-of-line copy unless a call here stays a call: this unused one keeps
// it. name guessed
#pragma inline_depth(0)
MEFace* FUN_face_ctor_holder() // name guessed
{
    return new MEFace;
}
#pragma inline_depth()

// FUNCTION: GRACHTEN 0x00495920
MEFace::~MEFace()
{
    GetAllFaces().erase(this);
}

// White without lights; else black, and every light of the world adds its
// part. names guessed
// FUNCTION: GRACHTEN 0x00495a70
void MEFace::Light(undefined4 p_unk)
{
    if (!m_unk0x04.m_ptr->m_unk0x1c) {
        return;
    }
    if (g_world->m_lights.empty()) {
        m_vertices->VTable0x0c(2);
        for (int i = m_vertexStart; i <= LastVertex(*this); i++) {
            m_vertices->m_vertices[i].m_color = g_colorWhite;
        }
        m_vertices->VTable0x10();
        return;
    }
    m_vertices->VTable0x0c(3);
    for (int j = m_vertexStart; j <= LastVertex(*this); j++) {
        m_vertices->m_vertices[j].m_color = g_colorBlack;
    }
    for (int k = 0; k < g_world->GetLightCount(); k++) {
        g_world->GetLight(k)->VTable0x08(this, p_unk);
    }
    m_vertices->VTable0x10();
}

// Effective match: the original pops EBX after the last stores.
// FUNCTION: GRACHTEN 0x00495b80
MEBoundingBox MEFace::GetBox() const
{
    if (GetVertexCount() == 0) {
        return MEBoundingBox();
    }
    m_vertices->VTable0x0c(1);
    MEBoundingBox box(m_vertices->m_vertices[m_vertexStart].m_position);
    for (int i = m_vertexStart + 1; i <= LastVertex(*this); i++) {
        box.AddPoint(m_vertices->m_vertices[i].m_position);
    }
    m_vertices->VTable0x10();
    return box;
}

// Effective match: the loop uses EAX for the index where the original uses ECX.
// 86%: the original inlines the polygon's constructor but calls the
// out-of-line copy of MEVertex's (0x0044e9a0) for each corner, as the sky
// box does. Without the pragma ours inlines both; with it, it calls both.
// FUNCTION: GRACHTEN 0x00495c70
MEPolygon MEFace::GetTriangle(int p_index) const
{
#pragma inline_depth(0)
    MEPolygon triangle; // name guessed
#pragma inline_depth()
    triangle.m_count = 3;
    m_vertices->VTable0x0c(1);
    for (int i = 0; i < 3; i++) {
        triangle.m_vertices[i] = m_vertices->m_vertices[m_indices->m_indices[m_start + p_index * 3 + i]];
    }
    m_vertices->VTable0x10();
    return triangle;
}

// FUNCTION: GRACHTEN 0x00495d70
void MEFace::FlipWinding()
{
    m_vertices->VTable0x0c(3);
    for (int i = m_start; ; i += 3) {
        int count = m_count;
        int start = m_start;
        int lastIndex = (count > 0 ? count : m_indices->m_count - start) + start - 1;
        if (i > lastIndex) {
            break;
        }
        WORD* indices = m_indices->m_indices;
        WORD last = indices[i + 2];
        WORD first = indices[i];
        indices[i] = last;
        indices[i + 2] = first;
    }
    m_vertices->VTable0x10();
}

// 84%: the original builds the zero vector in other registers and sets
// m_unk0x20 after the scaling, with the count's branches the other way round.
// FUNCTION: GRACHTEN 0x00495dd0
const MEVector3& MEFace::GetCenter()
{
    if (!m_unk0x20) {
        if (GetVertexCount() <= 0) {
            m_unk0x24 = MEVector3(0.0f, 0.0f, 0.0f);
            m_unk0x20 = true;
            return m_unk0x24;
        }
        m_vertices->VTable0x0c(1);
        m_unk0x24 = m_vertices->m_vertices[m_vertexStart].m_position;
        for (int i = m_vertexStart + 1; i <= LastVertex(*this); i++) {
            m_unk0x24 += m_vertices->m_vertices[i].m_position;
        }
        m_vertices->VTable0x10();
        float scale = 1.0f / GetVertexCount();
        m_unk0x24.m_x *= scale;
        m_unk0x24.m_y *= scale;
        m_unk0x24.m_z *= scale;
        m_unk0x20 = true;
    }
    return m_unk0x24;
}

// Gives every vertex of the face a texture coordinate worked out from
// p_position and an opaque black colour. name guessed
// FUNCTION: GRACHTEN 0x00495f00
void MEFace::FUN_00495f00(const MEVector3& p_position) // name guessed
{
    m_vertices->VTable0x0c(3);
    for (int i = m_vertexStart; i <= LastVertex(*this); i++) {
        MEVertex& vertex = m_vertices->m_vertices[i]; // name guessed
        MEVector3 delta = vertex.m_position - p_position;                                                                 // name guessed
        float dot = vertex.m_normal.m_x * delta.m_x + vertex.m_normal.m_y * delta.m_y + vertex.m_normal.m_z * delta.m_z; // name guessed
        float twice = dot + dot;                                                                                          // name guessed
        CThreeDwords offset(twice * vertex.m_normal.m_x, twice * vertex.m_normal.m_y, twice * vertex.m_normal.m_z);       // name guessed
        float cx = offset.m_unk0x00 - delta.m_x; // name guessed
        float cy = offset.m_unk0x04 - delta.m_y; // name guessed
        float cz = offset.m_unk0x08 - delta.m_z + 1.0f; // name guessed
        float length = 2.0f * (float) sqrt(cz * cz + cy * cy + cx * cx); // name guessed
        vertex.m_texCoord[0] = cx / length + 0.5f; // name guessed
        vertex.m_texCoord[1] = cy / length + 0.5f; // name guessed
        vertex.m_color = MEColor(); // name guessed: opaque black
    }
    m_vertices->VTable0x10();
}

// A face of lines that shows the normals: each vertex becomes two, a green
// one where it is and a magenta one at the end of its normal. The indices go
// in order over the face's own index range. names guessed
// FUNCTION: GRACHTEN 0x00496070
MEFace MEFace::GetNormalLines() const
{
    MEFace lines; // name guessed
    lines.m_unk0x00 = true;
    lines.m_vertices = MECreateVertexBuffer(GetVertexCount() * 2, true);
    lines.m_indices = MECreateIndexBuffer(GetIndexCount() * 2);
    m_vertices->VTable0x0c(1);
    lines.m_vertices->VTable0x0c(6);
    for (int i = m_vertexStart; i <= m_vertexStart + GetVertexCount() - 1; i++) {
        MEVertex vertex = m_vertices->m_vertices[i]; // name guessed
        vertex.m_color = MEColor(0, 255, 0);
        lines.m_vertices->m_vertices[i * 2] = vertex;
        vertex.m_position.m_x += vertex.m_normal.m_x;
        vertex.m_position.m_y += vertex.m_normal.m_y;
        vertex.m_position.m_z += vertex.m_normal.m_z;
        vertex.m_color = MEColor(255, 0, 255);
        lines.m_vertices->m_vertices[i * 2 + 1] = vertex;
    }
    m_vertices->VTable0x10();
    lines.m_vertices->VTable0x10();
    int index = m_vertexStart; // name guessed
    for (int j = m_start; j <= m_start + GetIndexCount() - 1; j++) {
        lines.m_indices->m_indices[j] = index++;
    }
    return lines;
}

// The assignment as in engine/metextcontrol.cpp: the count goes up through
// CRefHolder::AddRefHolder (0x00403f20). name guessed
template <class T>
inline void AssignRef(MERefPtr<T>& p_ref, T* p_ptr)
{
    if (p_ref.m_ptr != p_ptr) {
        if (p_ref.m_ptr) {
            p_ref.m_ptr->ReleaseCount();
            p_ref.m_ptr = NULL;
        }
        p_ref.m_ptr = p_ptr;
        ((CRefHolder*) &p_ref)->AddRefHolder();
    }
}

// The six index stores go through these small helpers: as free inline sites they
// lower the budget share of LastIndex, which leaves its GetIndexCount a call
// (0x00496730) as in the exe. name guessed
inline void SetIndex(MEVertexIndexBuffer* p_buffer, int p_at, WORD p_index)
{
    p_buffer->m_indices[p_at] = p_index;
}

// name guessed
inline int LastIndex(const MEFace& p_face)
{
    return p_face.m_start + p_face.GetIndexCount() - 1;
}

// A line list over the face's own vertices: each triangle of the index range
// gives its three edges. names guessed
// 65.6%: the exe calls MEFace's copy constructor (0x00496750) for the return
// and inlines the destructor of lines; ours inlines the copy and calls the
// destructor, because the exe has spent about 70 more of the inline budget
// by then.
// FUNCTION: GRACHTEN 0x00496430
MEFace MEFace::GetWireLines() const
{
    MEVertexIndexBuffer* indices = MECreateIndexBuffer(GetIndexCount() * 2); // name guessed
    int index = 0;                                                         // name guessed
    for (int i = m_start; i <= LastIndex(*this); i += 3) {
        SetIndex(indices, index++, m_indices->m_indices[i]);
        SetIndex(indices, index++, m_indices->m_indices[i + 1]);
        SetIndex(indices, index++, m_indices->m_indices[i + 1]);
        SetIndex(indices, index++, m_indices->m_indices[i + 2]);
        SetIndex(indices, index++, m_indices->m_indices[i + 2]);
        SetIndex(indices, index++, m_indices->m_indices[i]);
    }
    MEFace lines; // name guessed
    lines.m_unk0x00 = true;
    lines.m_unk0x04 = m_unk0x04;
    lines.m_vertices = m_vertices;
    lines.m_vertexCount = m_vertexCount;
    lines.m_vertexStart = m_vertexStart;
    AssignRef(lines.m_indices, indices);
    lines.m_start = 0;
    lines.m_count = GetIndexCount() * 2;
    return lines;
}

// The exe keeps one out-of-line copy of GetAllFaces (0x004963f0) that the
// code around 0x00496070, not decompiled yet, calls; taking the address
// here keeps VC6 emitting that copy while the call sites still inline it.
// name guessed
// FUNCTION: GRACHTEN 0x004963f0
inline std::set<MEFace*>& GetAllFaces()
{
    static std::set<MEFace*> s_faces;
    return s_faces;
}

typedef std::set<MEFace*>& (*TFNGetAllFaces)(); // name guessed
static TFNGetAllFaces pGetAllFaces = GetAllFaces; // name guessed

// The set's insert, out of line in the exe (0x00496ac0), which the code
// around 0x00496070 and 0x00496430 calls; MEFace's constructor inlines it.
// This unused call keeps the build emitting that copy. name guessed
#pragma inline_depth(0)
void FUN_faces_insert_holder(std::set<MEFace*>& p_set, MEFace* p_face) // name guessed
{
    p_set.insert(p_face);
}
#pragma inline_depth()

// Copies every face's vertex buffer through MECopyVertexBuffer with p_copy true
// (the 3D API's own buffer). names guessed
// FUNCTION: GRACHTEN 0x004968b0
void FUN_004968b0()
{
    for (std::set<MEFace*>::iterator it = GetAllFaces().begin(); it != GetAllFaces().end(); it++) {
        if ((*it)->m_vertices) {
            (*it)->m_vertices = MECopyVertexBuffer((*it)->m_vertices, true);
        }
    }
}
