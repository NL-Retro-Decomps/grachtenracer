/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
// The temporary from MELoadMaterial calls Clear in its destructor.
#pragma inline_depth(0)
#include "engine/mereferencable.h"
#pragma inline_depth()

#include "ingameinfocontrol.h"
#include "engine/mematerial.h"
#include "engine/meutil.h"
#include "engine/mevertexbuffer.h"
#include "engine/mevertexindexbuffer.h"
#include "objectlist.h"

// FUNCTION: GRACHTEN 0x004434b0
CString MEControl::GetName()
{
    return "MEControl";
}

// The first countdown value. Keeping it with the other setup code leaves
// the shared 5.0 at 0x004ed790 paired after the HUD vtable. name guessed
// GLOBAL: GRACHTEN 0x004ed744
extern const float g_initialCountdown = 0.8f;

// name guessed
static inline void SetIndex(MEVertexIndexBuffer* p_indices, int p_at, int p_value)
{
    p_indices->m_indices[p_at] = p_value;
}

// name guessed
static inline void SetInfoMaterial(MEMaterial& p_material)
{
    p_material.m_textureFilename = "media\\ingameinfo\\in_game_info.bmp";
    p_material.m_alphaFilename = "media\\ingameinfo\\in_game_info_alpha.bmp";
    p_material.m_depthTest = false;
    p_material.m_depthWrite = false;
    p_material.m_textureEffect = 7;
    p_material.m_skipLevels = 0;
    p_material.m_disableFog = true;
}

// The three faces all call Clear and AddRefHolder out of line.
#pragma inline_depth(0)
static inline void AssignBufferRef(MERefPtr<MEVertexBuffer>& p_ref, MEVertexBuffer* p_ptr) // name guessed
{
    if (p_ref.m_ptr != p_ptr) {
        p_ref.Clear();
        p_ref.m_ptr = p_ptr;
        p_ref.AddRefHolder();
    }
}

static inline void AssignBufferRef(MERefPtr<MEVertexIndexBuffer>& p_ref, MEVertexIndexBuffer* p_ptr) // name guessed
{
    if (p_ref.m_ptr != p_ptr) {
        p_ref.Clear();
        p_ref.m_ptr = p_ptr;
        p_ref.AddRefHolder();
    }
}

// Keep the loaded texture alive until the face has taken its reference.
// name guessed
static inline void SetTexture(MEFace& p_face, const MERefPtr<MEReferencable>& p_loaded)
{
    MERefPtr<MEFaceMaterial>& texture = p_face.m_material; // name guessed
    if (texture.m_ptr != p_loaded.m_ptr) {
        texture.Clear();
        texture.m_ptr = (MEFaceMaterial*) p_loaded.m_ptr;
        texture.AddRefHolder();
    }
}
#pragma inline_depth()

// The constructor's second face: in_game_info.bmp on a quad, then one triangle
// per entry of the level and a quad after them. names guessed
// FUNCTION: GRACHTEN 0x00445310
void CInGameInfoControl::SetUpMarkers()
{
    MEMaterial::s_textureFolder = (const char*) MEGetFolder("media\\ingameinfo\\in_game_info.bmp");

    MEMaterial material; // name guessed
    SetInfoMaterial(material);

    SetTexture(m_markersFace, MELoadMaterial(material));
    AssignBufferRef(m_markersFace.m_vertices, MECreateVertexBuffer(g_objectList.GetEntryCount() * 3 + 8, true));
    AssignBufferRef(m_markersFace.m_indices, MECreateIndexBuffer(g_objectList.GetEntryCount() * 3 + 0xc));

    m_markersFace.m_indices->m_indices[0] = 0;
    m_markersFace.m_indices->m_indices[1] = 1;
    m_markersFace.m_indices->m_indices[2] = 2;
    m_markersFace.m_indices->m_indices[3] = 0;
    m_markersFace.m_indices->m_indices[4] = 2;
    m_markersFace.m_indices->m_indices[5] = 3;

    int vertex = 4; // name guessed: the quad above used 0 to 3
    int index = 6; // name guessed: the quad above used 0 to 5
    for (unsigned int i = 0; i < g_objectList.GetEntryCount(); i++) {
        SetIndex(m_markersFace.m_indices, index++, vertex);
        vertex++;
        SetIndex(m_markersFace.m_indices, index++, vertex);
        vertex++;
        SetIndex(m_markersFace.m_indices, index++, vertex);
        vertex++;
    }
    m_markersFace.m_indices->m_indices[index] = vertex;
    m_markersFace.m_indices->m_indices[index + 1] = vertex + 1;
    m_markersFace.m_indices->m_indices[index + 2] = vertex + 2;
    m_markersFace.m_indices->m_indices[index + 3] = vertex;
    m_markersFace.m_indices->m_indices[index + 4] = vertex + 2;
    m_markersFace.m_indices->m_indices[index + 5] = vertex + 3;
}

// The constructor's third face: in_game_info.bmp on two quads and one
// triangle. names guessed
// FUNCTION: GRACHTEN 0x004455c0
void CInGameInfoControl::SetUpGauges()
{
    MEMaterial::s_textureFolder = (const char*) MEGetFolder("media\\ingameinfo\\in_game_info.bmp");

    MEMaterial material; // name guessed
    SetInfoMaterial(material);

    SetTexture(m_gaugesFace, MELoadMaterial(material));
    AssignBufferRef(m_gaugesFace.m_vertices, MECreateVertexBuffer(0xb, true));
    AssignBufferRef(m_gaugesFace.m_indices, MECreateIndexBuffer(0xf));

    m_gaugesFace.m_indices->m_indices[0] = 0;
    m_gaugesFace.m_indices->m_indices[1] = 1;
    m_gaugesFace.m_indices->m_indices[2] = 2;
    m_gaugesFace.m_indices->m_indices[3] = 0;
    m_gaugesFace.m_indices->m_indices[4] = 2;
    m_gaugesFace.m_indices->m_indices[5] = 3;
    m_gaugesFace.m_indices->m_indices[6] = 4;
    m_gaugesFace.m_indices->m_indices[7] = 5;
    m_gaugesFace.m_indices->m_indices[8] = 6;
    m_gaugesFace.m_indices->m_indices[9] = 4;
    m_gaugesFace.m_indices->m_indices[10] = 6;
    m_gaugesFace.m_indices->m_indices[11] = 7;
    m_gaugesFace.m_indices->m_indices[12] = 8;
    m_gaugesFace.m_indices->m_indices[13] = 9;
    m_gaugesFace.m_indices->m_indices[14] = 10;
}

// The constructor's fourth face: in_game_info.bmp on two quads and on a 3 x 3
// grid of quads. names guessed
// FUNCTION: GRACHTEN 0x004457d0
void CInGameInfoControl::SetUpCountdown()
{
    MEMaterial::s_textureFolder = (const char*) MEGetFolder("media\\ingameinfo\\in_game_info.bmp");

    MEMaterial material; // name guessed
    SetInfoMaterial(material);

    SetTexture(m_countdownFace, MELoadMaterial(material));
    AssignBufferRef(m_countdownFace.m_vertices, MECreateVertexBuffer(0x18, true));
    AssignBufferRef(m_countdownFace.m_indices, MECreateIndexBuffer(0x42));

    m_countdownFace.m_indices->m_indices[0] = 0;
    m_countdownFace.m_indices->m_indices[1] = 1;
    m_countdownFace.m_indices->m_indices[2] = 2;
    m_countdownFace.m_indices->m_indices[3] = 0;
    m_countdownFace.m_indices->m_indices[4] = 2;
    m_countdownFace.m_indices->m_indices[5] = 3;
    m_countdownFace.m_indices->m_indices[6] = 4;
    m_countdownFace.m_indices->m_indices[7] = 5;
    m_countdownFace.m_indices->m_indices[8] = 6;
    m_countdownFace.m_indices->m_indices[9] = 4;
    m_countdownFace.m_indices->m_indices[10] = 6;
    m_countdownFace.m_indices->m_indices[11] = 7;

    int index = 12; // name guessed: the first two quads used 0 to 11
    for (int row = 0; row < 3; row++) { // name guessed: the grid's rows
        for (int col = 0; col < 3; col++) { // name guessed: the grid's columns
            SetIndex(m_countdownFace.m_indices, index++, 8 + row * 4 + col);
            SetIndex(m_countdownFace.m_indices, index++, 8 + row * 4 + col + 1);
            SetIndex(m_countdownFace.m_indices, index++, 8 + (row + 1) * 4 + col + 1);
            SetIndex(m_countdownFace.m_indices, index++, 8 + row * 4 + col);
            SetIndex(m_countdownFace.m_indices, index++, 8 + (row + 1) * 4 + col + 1);
            SetIndex(m_countdownFace.m_indices, index++, 8 + (row + 1) * 4 + col);
        }
    }
}
