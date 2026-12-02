#include "menu.h"

// FUNCTION: GRACHTEN 0x0041d6f0
CSimpleMenu::CSimpleMenu()
{
    m_unk0x44 = 0.7853982f; // pi / 4
}

// The entry table at 0x8c is freed by the vector's own destructor.
// FUNCTION: GRACHTEN 0x0041d750
CSimpleMenu::~CSimpleMenu()
{
}

// FUNCTION: GRACHTEN 0x0041d7e0
int CSimpleMenu::VTable0x28()
{
    CMenuModule::VTable0x28();
    CMenuModuleUnk0x18::Item* item = m_unk0x18->m_unk0x30;
    if (item && item->m_active) {
        FUN_0041a9e0(6);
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
    m_unk0x30.m_unk0x00->VTable0x5c(0x3b449ba6);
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
