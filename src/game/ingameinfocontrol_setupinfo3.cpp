#pragma inline_depth(0)
#include "engine/mereferencable.h"
#pragma inline_depth()

#include "ingameinfocontrol.h"
#include "boatcontrol.h"
#include "level.h"

#include <math.h>

extern char g_unk0x520028[]; // an empty text, from game/module.cpp
#include "hudstyle.h"
#include "engine/memath.h"
#include "engine/methreedwords.h"
#include "engine/mematerial.h"
#include "engine/meutil.h"
#include "grachtenapp.h" // theApp
#include "engine/mevertexbuffer.h"
#include "engine/mevertexindexbuffer.h"
#include "objectlist.h"
#include "unknowns.h" // CRefHolder::AddRefHolder (0x00403f20)

// The constructor's third face: in_game_info.bmp on two quads and one
// triangle. names guessed
// FUNCTION: GRACHTEN 0x004455c0
void CInGameInfoControl::SetUpInfo3()
{
    g_unk0x522d48 = (const char*) MEGetFolder("media\\ingameinfo\\in_game_info.bmp");

    MEMaterial material; // name guessed
    material.m_unk0x20 = "media\\ingameinfo\\in_game_info.bmp";
    material.m_unk0x24 = "media\\ingameinfo\\in_game_info_alpha.bmp";
    material.m_unk0x39 = false;
    material.m_unk0x3a = false;
    material.m_unk0x28 = 7;
    material.m_unk0x34 = 0;
    material.m_unk0x40 = true;

    // As in SetUpInfo: the out-of-line MERefPtr::Clear and
    // CRefHolder::AddRefHolder. The original lets the texture go after the
    // swap. names guessed
    ((MERefPtr<MEReferencable>&) m_unk0x108.m_unk0x04) = MELoadTexture(material);

    MEVertexBuffer* pVertices = MECreateVertexBuffer(0xb, true); // name guessed
#pragma inline_depth(0)
    if (m_unk0x108.m_vertices.m_ptr != pVertices) {
        ((MERefPtr<MEReferencable>*)&m_unk0x108.m_vertices)->Clear();
        ((CRefHolder*)&m_unk0x108.m_vertices)->m_unk0x00 = pVertices;
        ((CRefHolder*)&m_unk0x108.m_vertices)->AddRefHolder();
    }
#pragma inline_depth()

    MEVertexIndexBuffer* pIndices = MECreateIndexBuffer(0xf); // name guessed
#pragma inline_depth(0)
    if (m_unk0x108.m_indices.m_ptr != pIndices) {
        ((MERefPtr<MEReferencable>*)&m_unk0x108.m_indices)->Clear();
        ((CRefHolder*)&m_unk0x108.m_indices)->m_unk0x00 = pIndices;
        ((CRefHolder*)&m_unk0x108.m_indices)->AddRefHolder();
    }
#pragma inline_depth()

    m_unk0x108.m_indices->m_indices[0] = 0;
    m_unk0x108.m_indices->m_indices[1] = 1;
    m_unk0x108.m_indices->m_indices[2] = 2;
    m_unk0x108.m_indices->m_indices[3] = 0;
    m_unk0x108.m_indices->m_indices[4] = 2;
    m_unk0x108.m_indices->m_indices[5] = 3;
    m_unk0x108.m_indices->m_indices[6] = 4;
    m_unk0x108.m_indices->m_indices[7] = 5;
    m_unk0x108.m_indices->m_indices[8] = 6;
    m_unk0x108.m_indices->m_indices[9] = 4;
    m_unk0x108.m_indices->m_indices[10] = 6;
    m_unk0x108.m_indices->m_indices[11] = 7;
    m_unk0x108.m_indices->m_indices[12] = 8;
    m_unk0x108.m_indices->m_indices[13] = 9;
    m_unk0x108.m_indices->m_indices[14] = 10;
}
