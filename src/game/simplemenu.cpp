#include "menu.h"
#include "sound.h"
#include "unknowns.h"
#include "engine/me3dapi.h"

extern undefined4 g_skipTextureLevels;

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

static inline MEPivotFocusCam* CameraOf(const CMenuControlHolder& p_holder) // name guessed
{
    return p_holder.m_unk0x00;
}

// Takes the entries and builds the menu: one model for every entry, in a
// ring of radius 15 around the centre, and a page with the title and one
// item per entry. names guessed
// FUNCTION: GRACHTEN 0x0041d8b0
void CSimpleMenu::SetEntries(int p_title, const std::vector<CSimpleMenuEntry>& p_entries) // name guessed
{
    m_unk0x8c = p_entries;
    undefined4 saved = g_skipTextureLevels; // name guessed
    g_skipTextureLevels = 0;
    CMenuModuleUnk0x18::Page* page = new CMenuModuleUnk0x18::Page(g_stringTable.GetString(p_title), NULL); // name guessed
    for (int i = 0; i < m_unk0x8c.size(); i++) {
        unsigned int count = m_unk0x8c.size(); // name guessed
        METransform matrix = METransform(&MEVector3(15.0f, 0.0f, 0.0f), MEVector3(i * 6.2831855f / count + 0.1f, 0.0f, 0.0f))
                           * METransform(MEVector3(1.5707964f, 0.0f, 0.0f), MEVector3(0.0f, 0.0f, 0.0f)); // name guessed
        MEModelControl* model = new MEModelControl(matrix, m_unk0x8c[i].m_model); // name guessed
        m_unk0x3c->AddChild(model);
        page->AddItem(new CMenuModuleUnk0x18::Item(i, m_unk0x8c[i].m_unk0x00, model->GetName(), -1.0f, m_unk0x8c[i].m_unk0x04, NULL, NULL));
    }
    g_skipTextureLevels = saved;
    m_unk0x18 = new CMenuModuleUnk0x18((undefined4) m_unk0x3c, CameraOf(m_unk0x30), page);
    m_unk0x18->SetUnk0x10(MEVector3(0.0f, 2.0f, 0.0f));
    FUN_0041b400();
}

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
