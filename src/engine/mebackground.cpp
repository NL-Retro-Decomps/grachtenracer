#include "engine/mecontrol.h"
#include "engine/mematerial.h"
#include "engine/meutil.h"

// FUNCTION: GRACHTEN 0x0048aec0
MEBackground::MEBackground(undefined4 p_unk0xa0, const char* p_texture) : m_unk0xa0(p_unk0xa0)
{
    MEMaterial material;
    material.m_unk0x20 = p_texture;
    material.m_unk0x39 = false;
    material.m_unk0x3a = false;
    material.m_unk0x34 = 0;
    material.m_unk0x40 = true;
    m_texture = MELoadTexture(material);
}

// FUNCTION: GRACHTEN 0x0048afe0
float MEBackground::VTable0x1c()
{
    return 10005.0f;
}

// FUNCTION: GRACHTEN 0x0048aff0
CString MEBackground::GetName()
{
    return "Background";
}

// FUNCTION: GRACHTEN 0x0048b0b0
void MEBackground::VTable0x0c()
{
    FUN_00498250(0.0f, 0.0f, 1.0f, 1.0f, &m_texture, &g_colorWhite);
}
