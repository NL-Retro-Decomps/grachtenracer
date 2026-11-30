#include "engine/mecontrol.h"

// FUNCTION: GRACHTEN 0x0048c3f0
CString METextControl::GetName()
{
    return "TextControl";
}

// STUB: GRACHTEN 0x0048c440
METextControl::~METextControl()
{
    // TODO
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
        g_unk0x522e6c->FUN_0047a410(m_unk0xd0);
        g_unk0x522e6c->FUN_00478ce0(0, 1);
    }
}

// STUB: GRACHTEN 0x0048c510
void METextControl::FUN_0048c510()
{
    // TODO
}
