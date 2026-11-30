#include "menu.h"

// STUB: GRACHTEN 0x0041d750
CSimpleMenu::~CSimpleMenu()
{
    // TODO
}

// FUNCTION: GRACHTEN 0x0041d7e0
int CSimpleMenu::VTable0x28()
{
    CMenuModule::VTable0x28();
    CMenuModuleUnk0x18::Item* item = m_unk0x18->m_unk0x30;
    if (item && item->m_active) {
        FUN_0041a9e0(6);
        return m_unk0x90[item->m_index].m_value;
    }
    return 0;
}

// FUNCTION: GRACHTEN 0x0041d820
void CSimpleMenu::VTable0x2c()
{
    m_unk0x4c = m_unk0x30->m_matrix;
    CMenuModule::VTable0x2c();
}

// The same code as CTrackMenu::VTable0x10 (0x0041e350); the linker kept that copy.
void CSimpleMenu::VTable0x10()
{
    FUN_0041b4c0();
    CMenuModule::VTable0x10();
}
