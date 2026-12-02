#include "menu.h"

// The menu control's own code (0x004146a0 to 0x004159ff) is not decompiled
// yet. Its navigation functions inline GetCurrentItem, while other files
// call the out-of-line copy below; see docs/COMPILER.md on /Ob1 and /Ob2.

// FUNCTION: GRACHTEN 0x00414c40
CMenuModuleUnk0x18::Item* CMenuModuleUnk0x18::GetCurrentItem() // name guessed
{
    if (m_unk0x04) {
        return m_unk0x20->Get(m_unk0x24);
    }
    return NULL;
}

// FUNCTION: GRACHTEN 0x00414c70
CMenuModuleUnk0x18::Page* CMenuModuleUnk0x18::GetPage() // name guessed
{
    if (!m_unk0x04) {
        return NULL;
    }
    return m_unk0x20;
}
