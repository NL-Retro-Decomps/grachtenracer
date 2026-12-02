#include "engine/mecontrol.h"

// The distance the text sits from the camera. What it means is not known.
// GLOBAL: GRACHTEN 0x004ed4a0
static const float g_unk0x4ed4a0 = -10999.0f; // name guessed

// FUNCTION: GRACHTEN 0x0044fe90
float METextControl::VTable0x1c()
{
    return g_unk0x4ed4a0;
}
// FUNCTION: GRACHTEN 0x0048c3f0
CString METextControl::GetName()
{
    return "TextControl";
}

// FUNCTION: GRACHTEN 0x0048c440
METextControl::~METextControl()
{
}

// FUNCTION: GRACHTEN 0x0048c4b0
void METextControl::VTable0x0c()
{
    if (m_unk0x101) {
        FUN_0048c510();
    }
    if (m_unk0x100) {
        g_unk0x522e6c->FUN_00478ce0(1, 1);
        g_unk0x522e6c->VTable0x18(m_matrix);
        g_unk0x522e6c->FUN_0047a410(&m_face);
        g_unk0x522e6c->FUN_00478ce0(0, 1);
    }
}

// STUB: GRACHTEN 0x0048c510
void METextControl::FUN_0048c510()
{
    // TODO
}


