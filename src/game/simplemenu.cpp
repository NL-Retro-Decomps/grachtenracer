/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
#include "menu.h"
#include "sound.h"
#include "unknowns.h"
#include "engine/me3dapi.h"

extern undefined4 g_skipTextureLevels;

// FUNCTION: GRACHTEN 0x0041d6f0
CSimpleMenu::CSimpleMenu()
{
    m_fieldOfView = 0.7853982f; // pi / 4
}

// FUNCTION: GRACHTEN 0x0041d7e0
int CSimpleMenu::GetChoice()
{
    CMenuModule::GetChoice();
    C3DMenuControl::Item* item = m_menu->m_selectedItem;
    if (item && item->m_active) {
        SetState(6);
        return m_entries[item->m_index].m_value;
    }
    return 0;
}

// FUNCTION: GRACHTEN 0x0041d820
void CSimpleMenu::Animate()
{
    m_cameraMatrix = m_camera.m_ptr->m_matrix;
    CMenuModule::Animate();
}

// CMenuModule's slot runs first; then the menu's model (2 units up) is put
// on the camera and made visible.
// FUNCTION: GRACHTEN 0x0041d840
void CSimpleMenu::Open()
{
    CMenuModule::Open();
    m_camera.m_ptr->SetSpeed(0.003f);
    MEPivotFocusCam* p_control = (MEPivotFocusCam*) m_camera.Get();
    p_control->SetFocus(CThreeDwords(0.0f, 5.0f, 0.0f), 1);
    p_control = (MEPivotFocusCam*) m_camera.Get();
    p_control->SetPivot(CThreeDwords(), 1);
    m_camera.m_ptr->SetDistance(0.0f, true);
}

// The same code as CTrackMenu::Close (0x0041e350); the linker kept that copy.
void CSimpleMenu::Close()
{
    RememberItem();
    CMenuModule::Close();
}

static inline MEPivotFocusCam* CameraOf(const CMenuControlHolder& p_holder) // name guessed
{
    return p_holder.m_ptr;
}

// Takes the entries and builds the menu: one model for every entry, in a
// ring of radius 15 around the centre, and a page with the title and one
// item per entry. names guessed
// FUNCTION: GRACHTEN 0x0041d8b0
void CSimpleMenu::SetEntries(int p_title, const std::vector<CSimpleMenuEntry>& p_entries) // name guessed
{
    m_entries = p_entries;
    undefined4 saved = g_skipTextureLevels; // name guessed
    g_skipTextureLevels = 0;
    C3DMenuControl::Page* page = new C3DMenuControl::Page(g_stringTable.GetString(p_title), NULL); // name guessed
    for (int i = 0; i < m_entries.size(); i++) {
        unsigned int count = m_entries.size(); // name guessed
        METransform matrix = METransform((MEVector3*) &(const MEVector3&) MEVector3(15.0f, 0.0f, 0.0f), MEVector3(i * 6.2831855f / count + 0.1f, 0.0f, 0.0f))
                           * METransform(MEVector3(1.5707964f, 0.0f, 0.0f), MEVector3(0.0f, 0.0f, 0.0f)); // name guessed
        MEModelControl* model = new MEModelControl(matrix, m_entries[i].m_model);
        m_container->AddChild(model);
        page->AddItem(new C3DMenuControl::Item(i, m_entries[i].m_text, model->GetName(), -1.0f, m_entries[i].m_active, NULL, NULL));
    }
    g_skipTextureLevels = saved;
    m_menu = new C3DMenuControl((undefined4) m_container, CameraOf(m_camera), page);
    m_menu->SetFocusOffset(MEVector3(0.0f, 2.0f, 0.0f));
    RestoreItem();
}

// Copies a range of entries into an existing table, string by string. name guessed
// FUNCTION: GRACHTEN 0x0041dd50
CSimpleMenuEntry* CopyMenuEntries(CSimpleMenuEntry* p_first, CSimpleMenuEntry* p_last, CSimpleMenuEntry* p_dest) // name guessed
{
    while (p_first != p_last) {
        p_dest->m_text = p_first->m_text;
        p_dest->m_active = p_first->m_active;
        p_dest->m_model = p_first->m_model;
        p_dest->m_value = p_first->m_value;
        p_first++;
        p_dest++;
    }
    return p_dest;
}
