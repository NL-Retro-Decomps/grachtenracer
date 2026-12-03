#include "menu.h"

// Most of the menu control's own code (0x004146a0 to 0x004159ff) is not decompiled
// yet. Its navigation functions inline GetCurrentItem, while other files
// call the out-of-line copy below; see docs/COMPILER.md on /Ob1 and /Ob2.

// FUNCTION: GRACHTEN 0x00414860
CMenuModuleUnk0x18::CMenuModuleUnk0x18(undefined4 p_unk0x08, undefined4 p_unk0x0c, Page* p_page) :
    m_unk0x04(false), m_unk0x08(p_unk0x08), m_unk0x0c(p_unk0x0c), m_unk0x10(0.0f, 0.0f, 0.0f), m_unk0x1c(p_page),
    m_unk0x20(p_page), m_unk0x24(0), m_unk0x28(1.0f), m_unk0x2c(false), m_unk0x30(NULL)
{
    if (p_unk0x08 && p_unk0x0c && p_page) {
        m_unk0x04 = true;
        VTable0x00(m_unk0x20->Get(m_unk0x24), true);
    }
}

// FUNCTION: GRACHTEN 0x004148e0
CMenuModuleUnk0x18::~CMenuModuleUnk0x18()
{
    m_unk0x08 = 0;
    m_unk0x0c = 0;
    delete m_unk0x1c;
    m_unk0x1c = NULL;
}

// GetCurrentItem's body, for the navigation functions that have it inlined.
inline CMenuModuleUnk0x18::Item* CMenuModuleUnk0x18::CurrentItem()
{
    if (m_unk0x04) {
        return m_unk0x20->Get(m_unk0x24);
    }
    return NULL;
}

// FUNCTION: GRACHTEN 0x00414920
void CMenuModuleUnk0x18::Previous()
{
    if (m_unk0x04) {
        VTable0x04(CurrentItem());
        if (--m_unk0x24 < 0) {
            m_unk0x24 = m_unk0x20->Count() - 1;
        }
        VTable0x00(CurrentItem(), false);
    }
}

// FUNCTION: GRACHTEN 0x004149d0
void CMenuModuleUnk0x18::Next()
{
    if (m_unk0x04) {
        VTable0x04(CurrentItem());
        if (++m_unk0x24 >= m_unk0x20->Count()) {
            m_unk0x24 = 0;
        }
        VTable0x00(CurrentItem(), false);
    }
}

// FUNCTION: GRACHTEN 0x00414a80
void CMenuModuleUnk0x18::Select()
{
    if (m_unk0x04) {
        Item* item = CurrentItem();
        VTable0x08(item);
        m_unk0x30 = item;
        if (item) {
            Page* page = item->m_unk0x18;
            if (page) {
                VTable0x04(item);
                m_unk0x20 = page;
                m_unk0x24 = 0;
                VTable0x00(CurrentItem(), false);
            }
        }
    }
}

// FUNCTION: GRACHTEN 0x00414b20
void CMenuModuleUnk0x18::GoBack()
{
    if (!m_unk0x04 || !m_unk0x20) {
        return;
    }
    Item* opener = m_unk0x20->m_unk0x00;
    if (!opener) {
        return;
    }
    Page* page = opener->m_unk0x14;
    if (!page) {
        return;
    }
    VTable0x0c(CurrentItem());
    VTable0x04(CurrentItem());
    m_unk0x24 = 0;
    m_unk0x20 = page;
    for (int i = 0; i < m_unk0x20->Count(); i++) {
        if (opener == m_unk0x20->Get(i)) {
            m_unk0x24 = i;
        }
    }
    VTable0x00(CurrentItem(), false);
}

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

// STUB: GRACHTEN 0x00414c80
void CMenuModuleUnk0x18::VTable0x00(Item* p_item, bool p_unk)
{
    // TODO
}

// STUB: GRACHTEN 0x00414da0
CMenuModuleUnk0x18::Page::~Page()
{
    // TODO
}
