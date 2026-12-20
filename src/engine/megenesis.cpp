#include <string.h>

#include "engine/me3dapi.h"
#include "engine/genesis.h"
#include "engine/mevertexbuffer.h"

// FUNCTION: GRACHTEN 0x004a5550
CString MEGenesis::GetName()
{
    return "Genesis";
}

// FUNCTION: GRACHTEN 0x004a55c0
MEGenesis::~MEGenesis()
{
    FUN_00478f60();
    if (m_driver) {
        m_driver->m_unk0x24();
    }
    if (m_library) {
        FreeLibrary(m_library);
    }
    m_library = NULL;
    m_driver = NULL;
}

// FUNCTION: GRACHTEN 0x004a5650
void MEGenesis::VTable0x40()
{
    m_driver->m_unk0x5c();
}

// FUNCTION: GRACHTEN 0x004a5660
bool MEGenesis::VTable0x38()
{
    ME3DAPI::VTable0x38();
    memset(&m_state, 0, sizeof(m_state));
    geXForm3d_SetIdentity(&m_state.m_xform);
    geVec3d_Set(&m_state.m_unk0x60, 0.0f, 0.0f, 1.0f);
    m_state.m_unk0x6c = 0.0f;
    m_state.m_unk0x70 = 0.0f;
    m_state.m_unk0x74[0] = 1.0f;
    m_state.m_unk0x74[1] = 1.0f;
    m_state.m_unk0x74[2] = 1.0f;
    m_state.m_unk0x74[3] = 1.0f;
    m_state.m_unk0x74[4] = 1.0f;
    return m_driver->m_unk0x58(1, 1, &m_viewport) != 0;
}

// FUNCTION: GRACHTEN 0x004a56f0
METexture* MEGenesis::CreateTexture()
{
    return new MEGenesisTexture(this);
}

// FUNCTION: GRACHTEN 0x004a5750
void MEGenesis::VTable0x74(bool p_a, bool p_b)
{
    if (p_a) {
        m_flags &= ~4;
    }
    else {
        m_flags |= 4;
    }
    if (p_b) {
        m_flags &= ~8;
    }
    else {
        m_flags |= 8;
    }
}

// FUNCTION: GRACHTEN 0x004a5790
void MEGenesis::VTable0x78(BOOL p_on)
{
    if (p_on) {
        m_flags |= 1;
    }
    else {
        m_flags &= ~1;
    }
}

// FUNCTION: GRACHTEN 0x004a57c0
void MEGenesis::SetTexture(METexture* p_texture)
{
    if (p_texture) {
        m_texture = static_cast<MEGenesisTexture*>(p_texture)->m_handle;
    }
    else {
        m_texture = 0;
    }
}

// FUNCTION: GRACHTEN 0x004a57f0
void MEGenesis::DrawPolygon(MEPolygon* p_polygon)
{
    GE_TLVertex vertices[20]; // name guessed
    for (int i = 0; i < p_polygon->m_count; i++) {
        vertices[i].x = p_polygon->m_vertices[i].m_position.m_x;
        vertices[i].y = p_polygon->m_vertices[i].m_position.m_y;
        vertices[i].z = p_polygon->m_vertices[i].m_position.m_z;
        vertices[i].u = p_polygon->m_vertices[i].m_texCoord[0];
        vertices[i].v = p_polygon->m_vertices[i].m_texCoord[1];
        vertices[i].r = p_polygon->m_vertices[i].m_color.m_red;
        vertices[i].g = p_polygon->m_vertices[i].m_color.m_green;
        vertices[i].b = p_polygon->m_vertices[i].m_color.m_blue;
        vertices[i].a = 255.0f;
    }
    if (m_texture) {
        m_driver->m_renderTexturePoly(vertices, p_polygon->m_count, m_texture, m_flags);
    }
    else {
        m_driver->m_renderGouraudPoly(vertices, p_polygon->m_count, m_flags);
    }
}
