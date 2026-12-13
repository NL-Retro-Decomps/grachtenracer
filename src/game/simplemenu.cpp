#include "menu.h"

// FUNCTION: GRACHTEN 0x0041d6f0
CSimpleMenu::CSimpleMenu()
{
    m_unk0x44 = 0.7853982f; // pi / 4
}

// FUNCTION: GRACHTEN 0x0041d7e0
int CSimpleMenu::VTable0x28()
{
    CMenuModule::VTable0x28();
    CMenuModuleUnk0x18::Item* item = m_unk0x18->m_unk0x30;
    if (item && item->m_active) {
        SetState(6);
        return m_unk0x8c[item->m_index].m_value;
    }
    return 0;
}

// FUNCTION: GRACHTEN 0x0041d820
void CSimpleMenu::VTable0x2c()
{
    m_unk0x4c = m_unk0x30.m_unk0x00->m_matrix;
    CMenuModule::VTable0x2c();
}

// CMenuModule's slot runs first; then the menu's model (2 units up) is put
// on the camera and made visible.
// FUNCTION: GRACHTEN 0x0041d840
void CSimpleMenu::VTable0x0c()
{
    CMenuModule::VTable0x0c();
    m_unk0x30.m_unk0x00->VTable0x5c(0.003f);
    MEPivotFocusCam* p_control = (MEPivotFocusCam*) m_unk0x30.Get();
    p_control->VTable0x50(CThreeDwords(0.0f, 5.0f, 0.0f), 1);
    p_control = (MEPivotFocusCam*) m_unk0x30.Get();
    p_control->VTable0x58(CThreeDwords(), 1);
    m_unk0x30.m_unk0x00->VTable0x54(0.0f, true);
}

// The same code as CTrackMenu::VTable0x10 (0x0041e350); the linker kept that copy.
void CSimpleMenu::VTable0x10()
{
    FUN_0041b4c0();
    CMenuModule::VTable0x10();
}

// STUB: GRACHTEN 0x0041d8b0
void CSimpleMenu::SetEntries(int p_title, const std::vector<CSimpleMenuEntry>& p_entries) // name guessed
{
    // TODO
}

// SetEntries (0x0041d8b0, a stub here) reads the entry list's capacity
// through an out-of-line copy (0x0041dd30); this unused call keeps the build
// emitting it until SetEntries is decompiled. name guessed
#pragma inline_depth(0)
void FUN_menu_entries_capacity_holder(const std::vector<CSimpleMenuEntry>& p_entries) // name guessed
{
    p_entries.capacity();
}
#pragma inline_depth()

// Copies a range of entries into an existing table, string by string. name guessed
// FUNCTION: GRACHTEN 0x0041dd50
CSimpleMenuEntry* CopyMenuEntries(CSimpleMenuEntry* p_first, CSimpleMenuEntry* p_last, CSimpleMenuEntry* p_dest) // name guessed
{
    while (p_first != p_last) {
        p_dest->m_unk0x00 = p_first->m_unk0x00;
        p_dest->m_unk0x04 = p_first->m_unk0x04;
        p_dest->m_model = p_first->m_model;
        p_dest->m_value = p_first->m_value;
        p_first++;
        p_dest++;
    }
    return p_dest;
}
