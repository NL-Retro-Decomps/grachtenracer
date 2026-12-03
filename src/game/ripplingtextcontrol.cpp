#include "ripplingtextcontrol.h"

#include "engine/me3dapi.h"
#include "engine/mematerial.h"
#include "engine/meutil.h"
#include "game.h"
#include "module.h" // g_unk0x520028

DECOMP_SIZE_ASSERT(CRipplingTextControl, 0xb8)

// FUNCTION: GRACHTEN 0x0044cea0
CRipplingTextControl::CRipplingTextControl() : m_unk0xa0(g_game->m_time - 7000)
{
}

// FUNCTION: GRACHTEN 0x0044cef0
CString CRipplingTextControl::GetName()
{
    return "CRipplingTextControl";
}

// FUNCTION: GRACHTEN 0x0044cf40
CRipplingTextControl::~CRipplingTextControl()
{
}

// STUB: GRACHTEN 0x0044d010
void CRipplingTextControl::FUN_0044d010(const char* p_text)
{
    // TODO
}

// FUNCTION: GRACHTEN 0x0044d190
void CRipplingTextControl::FUN_0044d190(const char* p_image, const char* p_alpha)
{
    MEMaterial material; // name guessed
    material.m_unk0x20 = p_image;
    material.m_unk0x24 = p_alpha ? p_alpha : g_unk0x520028;
    material.m_unk0x39 = false;
    material.m_unk0x3a = false;
    material.m_unk0x34 = 0;
    material.m_unk0x40 = true;
    material.m_unk0x28 = p_alpha ? 7 : 1;
    m_unk0xb4 = MELoadTexture(material);
}

// FUNCTION: GRACHTEN 0x0044d2a0
bool CRipplingTextControl::IsDone() // name guessed
{
    return g_game->m_time - m_unk0xa0 >= 7000;
}

// Draws the material as a strip 0.2 wide in the left edge, its height kept
// in proportion to the texture, then the children.
// FUNCTION: GRACHTEN 0x0044d4c0
void CRipplingTextControl::VTable0x0c()
{
    static const float width = 0.2f; // name guessed
    MEMaterial* material = (MEMaterial*) (MEReferencable*) m_unk0xb4;                // cast guessed
    METexture* texture = (METexture*) (MEReferencable*) material->m_unk0x50;          // cast guessed
    float aspect = texture ? (float) (int) texture->m_unk0x08 / (int) texture->m_unk0x0c : 1.0f;
    RECT& viewport = g_unk0x522e6c->m_viewport;
    float height = width / ((float) (viewport.bottom - viewport.top) / (viewport.right - viewport.left) * aspect);
    FUN_00498250(0.0f, 1.0f - height, width, height, &m_unk0xb4, &g_colorWhite);

    for (std::vector<MERefPtr<MEControl> >::iterator it = m_unk0xa4.begin(); it != m_unk0xa4.end(); it++) {
        (*it)->VTable0x0c();
    }
}
