/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
#include "meutil.h"
#include "engine/me3dapi.h"
#include "engine/mecontrol.h" // MESphereTree, the sphere tree node
#include "engine/mevertexbuffer.h"
#include "engine/methreedwords.h"

// A coloured line from p_a to p_b: a two-vertex face with zero normals,
// drawn once. CPathNode::DrawEdge (0x0045e7a0) calls it. name guessed
// FUNCTION: GRACHTEN 0x0048dc40
void MEDrawLine(MEVector3* p_a, MEVector3* p_b, MEColor* p_color)
{
    MEFace face;
    face.m_isLines = true;
    g_3dAPI->AllocateFace(&face, 2, 2, false);
    face.m_vertices->m_vertices[face.m_vertexStart].m_position = *p_a;
    face.m_vertices->m_vertices[face.m_vertexStart + 1].m_position = *p_b;
    face.m_vertices->SetColor(*p_color, face.m_vertexStart,
        face.m_vertexCount > 0 ? face.m_vertexCount : face.m_vertices->m_count - face.m_vertexStart);
    MEVector3 normal(0.0f, 0.0f, 0.0f);
    face.m_vertices->SetNormal(normal, face.m_vertexStart,
        face.m_vertexCount > 0 ? face.m_vertexCount : face.m_vertices->m_count - face.m_vertexStart);
    face.m_indices->m_indices[face.m_start] = 0;
    face.m_indices->m_indices[face.m_start + 1] = 1;
    g_3dAPI->DrawFaceOnce(&face);
}

// Only the count accessor and the constructor in Cross need to stay
// out of line here. Helper and parameter names guessed.
#pragma inline_depth(0)
static inline int VertexCount(const MEFace& p_face)
{
    return p_face.GetVertexCount();
}

// The circle builds the perpendicular with the out-of-line constructor
// at 0x00413490. Keep the shared MEVector3::Cross definition unchanged.
// Names guessed.
static inline MEVector3 Cross(const MEVector3& p_a, const MEVector3& p_b)
{
    return MEVector3(
        p_a.m_y * p_b.m_z - p_a.m_z * p_b.m_y,
        p_a.m_z * p_b.m_x - p_a.m_x * p_b.m_z,
        p_a.m_x * p_b.m_y - p_a.m_y * p_b.m_x
    );
}
#pragma inline_depth()

// Both counts are calls. Load the starting vertex before each call.
// Force the helper inline so the zero normal stays inline too. Names guessed.
static __forceinline void SetLineAttributes(MEFace& p_face, const MEColor& p_color)
{
    int start = p_face.m_vertexStart; // name guessed
    p_face.m_vertices->SetColor(p_color, start, VertexCount(p_face));
    start = p_face.m_vertexStart;
    p_face.m_vertices->SetNormal(MEVector3(0.0f, 0.0f, 0.0f), start, VertexCount(p_face));
}

// The twelve edges of the box from p_min to p_max as lines of one colour, with
// zero normals, drawn once: the four corners at p_min's height, the four at
// p_max's, and the four uprights. name guessed
// FUNCTION: GRACHTEN 0x0048dd80
void MEDrawBox(MEVector3* p_min, MEVector3* p_max, MEColor* p_color)
{
    MEFace face;
    face.m_isLines = true;
    g_3dAPI->AllocateFace(&face, 8, 24, false);
    face.m_vertices->m_vertices[face.m_vertexStart].m_position = MEVector3(p_min->m_x, p_min->m_y, p_min->m_z);
    face.m_vertices->m_vertices[face.m_vertexStart + 1].m_position = MEVector3(p_max->m_x, p_min->m_y, p_min->m_z);
    face.m_vertices->m_vertices[face.m_vertexStart + 2].m_position = MEVector3(p_max->m_x, p_min->m_y, p_max->m_z);
    face.m_vertices->m_vertices[face.m_vertexStart + 3].m_position = MEVector3(p_min->m_x, p_min->m_y, p_max->m_z);
    face.m_vertices->m_vertices[face.m_vertexStart + 4].m_position = MEVector3(p_min->m_x, p_max->m_y, p_min->m_z);
    face.m_vertices->m_vertices[face.m_vertexStart + 5].m_position = MEVector3(p_max->m_x, p_max->m_y, p_min->m_z);
    face.m_vertices->m_vertices[face.m_vertexStart + 6].m_position = MEVector3(p_max->m_x, p_max->m_y, p_max->m_z);
    face.m_vertices->m_vertices[face.m_vertexStart + 7].m_position = MEVector3(p_min->m_x, p_max->m_y, p_max->m_z);
    SetLineAttributes(face, *p_color);
    face.m_indices->m_indices[face.m_start] = 0;
    face.m_indices->m_indices[face.m_start + 1] = 1;
    face.m_indices->m_indices[face.m_start + 2] = 1;
    face.m_indices->m_indices[face.m_start + 3] = 2;
    face.m_indices->m_indices[face.m_start + 4] = 2;
    face.m_indices->m_indices[face.m_start + 5] = 3;
    face.m_indices->m_indices[face.m_start + 6] = 3;
    face.m_indices->m_indices[face.m_start + 7] = 0;
    face.m_indices->m_indices[face.m_start + 8] = 4;
    face.m_indices->m_indices[face.m_start + 9] = 5;
    face.m_indices->m_indices[face.m_start + 10] = 5;
    face.m_indices->m_indices[face.m_start + 11] = 6;
    face.m_indices->m_indices[face.m_start + 12] = 6;
    face.m_indices->m_indices[face.m_start + 13] = 7;
    face.m_indices->m_indices[face.m_start + 14] = 7;
    face.m_indices->m_indices[face.m_start + 15] = 4;
    face.m_indices->m_indices[face.m_start + 16] = 0;
    face.m_indices->m_indices[face.m_start + 17] = 4;
    face.m_indices->m_indices[face.m_start + 18] = 1;
    face.m_indices->m_indices[face.m_start + 19] = 5;
    face.m_indices->m_indices[face.m_start + 20] = 2;
    face.m_indices->m_indices[face.m_start + 21] = 6;
    face.m_indices->m_indices[face.m_start + 22] = 3;
    face.m_indices->m_indices[face.m_start + 23] = 7;
    g_3dAPI->DrawFaceOnce(&face);
}

// A circle of 32 edges around p_center, at right angles to p_axis, and the
// two diameters through it, drawn once.
// names guessed
// Only this file calls it, so meutil.h does not declare it: a new name
// there costs two menus (docs/COMPILER.md).
// FUNCTION: GRACHTEN 0x0048e1d0
void MEDrawCircle(MEVector3* p_center, float p_radius, MEVector3* p_axis, MEColor* p_color)
{
    MEVector3 u = p_axis->Perpendicular(); // name guessed
    MEVector3 v = Cross(*p_axis, u); // name guessed
    u.Scale(p_radius);
    v.Scale(p_radius);
    MEFace face;
    face.m_isLines = true;
    g_3dAPI->AllocateFace(&face, 36, 68, false);
    int i;
    for (i = 0; i < 32; i++) {
        float angle = i * (2.0f * 3.1415927f / 32.0f); // name guessed
        face.m_vertices->m_vertices[face.m_vertexStart + i].m_position =
            *p_center + u * (float) cos(angle) + v * (float) sin(angle);
    }
    face.m_vertices->m_vertices[face.m_vertexStart + 32].m_position = *p_center - u;
    face.m_vertices->m_vertices[face.m_vertexStart + 33].m_position = *p_center + u;
    face.m_vertices->m_vertices[face.m_vertexStart + 34].m_position = *p_center - v;
    face.m_vertices->m_vertices[face.m_vertexStart + 35].m_position = *p_center + v;
    SetLineAttributes(face, *p_color);
    for (i = 0; i < 32; i++) {
        face.m_indices->m_indices[face.m_start + i * 2] = i;
        face.m_indices->m_indices[face.m_start + i * 2 + 1] = (i + 1) % 32;
    }
    face.m_indices->m_indices[face.m_start + 64] = 32;
    face.m_indices->m_indices[face.m_start + 65] = 33;
    face.m_indices->m_indices[face.m_start + 66] = 34;
    face.m_indices->m_indices[face.m_start + 67] = 35;
    g_3dAPI->DrawFaceOnce(&face);
}

// Draws the node's sphere as three circles at right angles to each other
// when it is a leaf or when p_c is false, then recurses into every child.
// names guessed
// FUNCTION: GRACHTEN 0x0048e640
void MEDrawSphereTree(MESphereTree* p_node, MEColor* p_color, bool p_c)
{
    if (p_node->m_children.size() == 0 || !p_c) {
        float radius = p_node->m_radius;
        MEDrawCircle(&p_node->m_center, radius, (MEVector3*) &(const MEVector3&) MEVector3(1.0f, 0.0f, 0.0f), p_color);
        MEDrawCircle(&p_node->m_center, radius, (MEVector3*) &(const MEVector3&) MEVector3(0.0f, 1.0f, 0.0f), p_color);
        MEDrawCircle(&p_node->m_center, radius, (MEVector3*) &(const CThreeDwords&) CThreeDwords(0.0f, 0.0f, 1.0f), p_color);
    }
    for (int i = 0; i < p_node->m_children.size(); i++) {
        MEDrawSphereTree(&p_node->m_children[i], p_color, p_c);
    }
}
