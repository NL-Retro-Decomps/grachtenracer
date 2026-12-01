#include "engine/mecontrol.h"
#include "engine/meutil.h"

// STUB: GRACHTEN 0x0048aec0
MEBackground::MEBackground(undefined4 p_unk0xa0, const CString& p_texture)
{
    // TODO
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
