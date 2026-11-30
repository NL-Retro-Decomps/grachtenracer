#include "engine/mecontrol.h"
#include "engine/meutil.h"

extern undefined4 g_unk0x523314; // defined in mecontrol.cpp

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

// STUB: GRACHTEN 0x0048b040
MEBackground::~MEBackground()
{
    // TODO
}

// FUNCTION: GRACHTEN 0x0048b0b0
void MEBackground::VTable0x0c()
{
    FUN_00498250(0.0f, 0.0f, 1.0f, 1.0f, &m_unk0xa4, &g_unk0x523314);
}
