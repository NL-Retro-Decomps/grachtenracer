#include "ripplingtextcontrol.h"

#include "engine/me3dapi.h"
#include "engine/mematerial.h"
#include "engine/meutil.h"
#include "game.h"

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
