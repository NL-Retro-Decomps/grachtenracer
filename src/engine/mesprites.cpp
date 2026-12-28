/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
#include "meutil.h"
#include "engine/me3dapi.h"
#include "engine/mematerial.h" // MEMaterial::m_texture
#include "engine/mevertexbuffer.h"
#include "engine/methreedwords.h"
#include "engine/metwodwords.h"
#include "game/unknowns.h" // CRefHolder::AddRefHolder (0x00403f20)

// 0x00498300 draws the rectangle; it is defined below this function.
void MEDrawTexturedRectangle(float p_x, float p_y, float p_width, float p_height,
                  MEVector2* p_uvOffset, MEVector2* p_uvScale,
                  MERefPtr<MEReferencable>* p_texture, MEColor* p_color);

// Read each dimension separately for the first and last texel centres.
// The reference keeps both integer loads in the caller. Names guessed.
static inline float NearTexel(const int& p_size)
{
    return 0.5f / p_size;
}

// Names guessed.
static inline float FarTexel(const int& p_size)
{
    return (p_size - 0.5f) / p_size;
}

// A textured rectangle at p_x, p_y of p_width by p_height: it works out how much
// of the texture to use (a little less than the whole thing, so the texel
// centres fall inside the rectangle) and hands that to 0x00498300 together with
// its own arguments. Build the far corner before the near one so the U
// coordinates stay on the FPU stack until both pairs are ready. Names guessed.
// FUNCTION: GRACHTEN 0x00498250
void MEDrawRectangle(float p_x, float p_y, float p_width, float p_height,
                  MERefPtr<MEReferencable>* p_texture, MEColor* p_color)
{
    float fNearU = 0.0f; // name guessed
    float fFarU = 1.0f;  // name guessed
    float fNearV = 0.0f; // name guessed
    float fFarV = 1.0f;  // name guessed
    MEMaterial* material = (MEMaterial*) p_texture->m_ptr; // name guessed
    METexture* texture = material ? (METexture*) material->m_texture.m_ptr : NULL; // name guessed
    if (texture) {
        fNearU = NearTexel(texture->m_width);
        fFarU = FarTexel(texture->m_width);
        fNearV = NearTexel(texture->m_height);
        fFarV = FarTexel(texture->m_height);
    }
    MEVector2 uvScale(fFarU, fFarV); // name guessed
    MEVector2 uvOffset(fNearU, fNearV); // name guessed
    MEDrawTexturedRectangle(p_x, p_y, p_width, p_height, &uvOffset, &uvScale, p_texture, p_color);
}

// MEVertex's layout, built the way the two sprite functions' inline budgets leave
// MEVertex's constructor: each member through its out-of-line constructor,
// the position's and the normal's CThreeDwords ones (0x00419e20, 0x00404520)
// and the texture coordinate's copy (0x0043ad50). The casts
// rely on the vector types being plain floats. names guessed
struct CSpriteVertex { // SIZE 0x24
    CSpriteVertex(const CThreeDwords& p_position, const MEColor& p_color, const CTwoDwords& p_texCoord)
        : m_position(p_position), m_color(p_color), m_texCoord(p_texCoord)
    {
    }

    CThreeDwords m_position; // 0x00
    CThreeDwords m_normal;   // 0x0c
    MEColor m_color;         // 0x18
    CTwoDwords m_texCoord;   // 0x1c
};

DECOMP_SIZE_ASSERT(CSpriteVertex, 0x24)

// Draws the rectangle of MEDrawRectangle flat on the screen: p_x, p_y to
// p_x + p_width, p_y + p_height in p_color, with the texture from p_uvOffset
// to p_uvScale. names guessed
// FUNCTION: GRACHTEN 0x00498300
void MEDrawTexturedRectangle(float p_x, float p_y, float p_width, float p_height,
                  MEVector2* p_uvOffset, MEVector2* p_uvScale,
                  MERefPtr<MEReferencable>* p_texture, MEColor* p_color)
{
    MEFace face; // name guessed
#pragma inline_depth(0)
    if (face.m_material.m_ptr != p_texture->m_ptr) {
        ((MERefPtr<MEReferencable>*) &face.m_material)->Clear();
        ((CRefHolder*) &face.m_material)->m_ptr = p_texture->m_ptr;
        ((CRefHolder*) &face.m_material)->AddRefHolder();
    }
#pragma inline_depth()
    g_3dAPI->SetScreenSpace(1, 1);
    g_3dAPI->AllocateFace(&face, 4, 6, false);

    ((CSpriteVertex*) face.m_vertices->m_vertices)[face.m_vertexStart] = CSpriteVertex((const CThreeDwords&) (const MEVector3&) MEVector3(p_x, p_y, 0.0f), *p_color, (const CTwoDwords&) (const MEVector2&) MEVector2(p_uvOffset->m_x, p_uvOffset->m_y));
    ((CSpriteVertex*) face.m_vertices->m_vertices)[face.m_vertexStart + 1] = CSpriteVertex((const CThreeDwords&) (const MEVector3&) MEVector3(p_x + p_width, p_y, 0.0f), *p_color, (const CTwoDwords&) (const MEVector2&) MEVector2(p_uvScale->m_x, p_uvOffset->m_y));
    ((CSpriteVertex*) face.m_vertices->m_vertices)[face.m_vertexStart + 2] = CSpriteVertex((const CThreeDwords&) (const MEVector3&) MEVector3(p_x + p_width, p_y + p_height, 0.0f), *p_color, (const CTwoDwords&) (const MEVector2&) MEVector2(p_uvScale->m_x, p_uvScale->m_y));
    ((CSpriteVertex*) face.m_vertices->m_vertices)[face.m_vertexStart + 3] = CSpriteVertex((const CThreeDwords&) (const MEVector3&) MEVector3(p_x, p_y + p_height, 0.0f), *p_color, (const CTwoDwords&) (const MEVector2&) MEVector2(p_uvOffset->m_x, p_uvScale->m_y));
    face.m_indices->m_indices[face.m_start] = 0;
    face.m_indices->m_indices[face.m_start + 1] = 1;
    face.m_indices->m_indices[face.m_start + 2] = 3;
    face.m_indices->m_indices[face.m_start + 3] = 1;
    face.m_indices->m_indices[face.m_start + 4] = 2;
    face.m_indices->m_indices[face.m_start + 5] = 3;
    g_3dAPI->DrawFaceOnce(&face);
    g_3dAPI->SetScreenSpace(0, 1);
}

// A square of p_width by p_height facing the camera at p_position, with the
// whole texture on it in p_color: the light controls draw their glow with it.
// names guessed
// FUNCTION: GRACHTEN 0x00498640
void MEDrawSprite(const MEVector3& p_position, float p_width, float p_height, MERefPtr<MEReferencable>* p_texture, MEColor* p_color)
{
    g_3dAPI->PushModelTransform();
    METransform transform = g_3dAPI->m_cameraTransform; // name guessed
    transform.SetPosition(p_position);
    g_3dAPI->SetModelTransform(transform);

    MEFace face; // name guessed
#pragma inline_depth(0)
    if (face.m_material.m_ptr != p_texture->m_ptr) {
        ((MERefPtr<MEReferencable>*) &face.m_material)->Clear();
        ((CRefHolder*) &face.m_material)->m_ptr = p_texture->m_ptr;
        ((CRefHolder*) &face.m_material)->AddRefHolder();
    }
#pragma inline_depth()
    g_3dAPI->AllocateFace(&face, 4, 6, false);

    p_width *= 0.5f;
    p_height *= 0.5f;
    ((CSpriteVertex*) face.m_vertices->m_vertices)[face.m_vertexStart] = CSpriteVertex((const CThreeDwords&) (const MEVector3&) MEVector3(-p_width, p_height, 0.0f), *p_color, (const CTwoDwords&) (const MEVector2&) MEVector2(0.0f, 0.0f));
    ((CSpriteVertex*) face.m_vertices->m_vertices)[face.m_vertexStart + 1] = CSpriteVertex((const CThreeDwords&) (const MEVector3&) MEVector3(p_width, p_height, 0.0f), *p_color, (const CTwoDwords&) (const MEVector2&) MEVector2(1.0f, 0.0f));
    ((CSpriteVertex*) face.m_vertices->m_vertices)[face.m_vertexStart + 2] = CSpriteVertex((const CThreeDwords&) (const MEVector3&) MEVector3(p_width, -p_height, 0.0f), *p_color, (const CTwoDwords&) (const MEVector2&) MEVector2(1.0f, 1.0f));
    ((CSpriteVertex*) face.m_vertices->m_vertices)[face.m_vertexStart + 3] = CSpriteVertex((const CThreeDwords&) (const MEVector3&) MEVector3(-p_width, -p_height, 0.0f), *p_color, (const CTwoDwords&) (const MEVector2&) MEVector2(0.0f, 1.0f));
    face.m_indices->m_indices[face.m_start] = 0;
    face.m_indices->m_indices[face.m_start + 1] = 1;
    face.m_indices->m_indices[face.m_start + 2] = 3;
    face.m_indices->m_indices[face.m_start + 3] = 1;
    face.m_indices->m_indices[face.m_start + 4] = 2;
    face.m_indices->m_indices[face.m_start + 5] = 3;
    g_3dAPI->DrawFace(&face);
    g_3dAPI->PopModelTransform();
}
