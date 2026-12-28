/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
#include "menu.h"

#include "gameinfo.h"
#include "sound.h"
#include "screens.h"

extern undefined4 g_skipTextureLevels;

struct MEColorCallbackData;
void DarkenMaterial(MEColorCallbackData* p_data); // game/menumodule.cpp

// The item value the championship menu gives every championship. name guessed
// GLOBAL: GRACHTEN 0x004eca58
static const float g_championshipItemDistance = 0.0f;

// FUNCTION: GRACHTEN 0x00415a70
CChampionshipMenu::CChampionshipMenu()
{
}

// FUNCTION: GRACHTEN 0x00415a90
CString CChampionshipMenu::GetName()
{
    return IsOnScreen(SCREEN_CHAMPIONSHIP_MENU, SCREEN_CHAMPIONSHIP_CHARACTER_MENU, SCREEN_CHAMPIONSHIP_RACE, SCREEN_AWARD) ? "ChampMenu" : "QuickChampMenu";
}

// FUNCTION: GRACHTEN 0x00415af0
undefined4 CChampionshipMenu::GetHelpTextId()
{
    return IsOnScreen(SCREEN_CHAMPIONSHIP_MENU, SCREEN_CHAMPIONSHIP_CHARACTER_MENU, SCREEN_CHAMPIONSHIP_RACE, SCREEN_AWARD) ? 0x2725 : 0x2727;
}

// FUNCTION: GRACHTEN 0x00415b30
int CChampionshipMenu::GetBackChoice()
{
    return CHOICE_CHAMPIONSHIP_BACK;
}

// FUNCTION: GRACHTEN 0x00415b60
CChampionshipMenu::~CChampionshipMenu()
{
}

// name guessed
static inline MEPivotFocusCam* MenuCameraOf(const CMenuControlHolder& p_holder)
{
    return p_holder.m_ptr;
}

// Passing the temporary through this inline helper makes VC6 register its
// destructor before the virtual GetName call, as the exe does. name guessed
static inline const CString& ModelName(const CString& p_name)
{
    return p_name;
}

// Builds the menu's world: the camera's angle, one page with a model per
// championship and the menu control that shows it. The championships the
// profile does not have yet are drawn dark. name guessed
// FUNCTION: GRACHTEN 0x00415b70
void CChampionshipMenu::Open()
{
    CMenuModule::Open();
    m_fieldOfView = 0.7853982f; // pi / 4
    undefined4 saved = g_skipTextureLevels; // name guessed
    g_skipTextureLevels = 0;
    C3DMenuControl::Page* page = new C3DMenuControl::Page(g_stringTable.GetString(IsOnScreen(SCREEN_QUICK_RACE_CHAMPIONSHIP_MENU, SCREEN_QUICK_RACE_TRACK_MENU, SCREEN_QUICK_RACE_CHARACTER_MENU, SCREEN_QUICK_RACE) ? 10066 : 10065), NULL); // name guessed
    CGameInfo* info = GetGameInfo(); // name guessed
    if (info) {
        std::vector<CChampionshipInfo*>& entries = info->GetChampionships(); // name guessed
        for (unsigned int i = 0; i < entries.size(); i++) {
            CChampionshipInfo* entry = entries[i]; // name guessed
            if (entry) {
                bool owned = theApp.IsChampionshipUnlocked(entry); // name guessed
                MEModelControl* model = new MEModelControl(entry->m_info.m_transform, entry->m_info.m_model); // name guessed
                m_container->AddChild(model);
                if (!owned) {
                    model->ForEachMaterial((MEControlCallback) DarkenMaterial);
                }
                C3DMenuControl::Item* item = new C3DMenuControl::Item(i, entry->m_info.m_name, ModelName(model->GetName()), g_championshipItemDistance, true, NULL, NULL); // name guessed
                item->m_active = owned;
                page->AddItem(item);
            }
        }
    }
    g_skipTextureLevels = saved;

    if (m_camera.m_ptr) {
        m_camera.m_ptr->SetSpeed(0.003f);
        MEPivotFocusCam* p_control = (MEPivotFocusCam*) m_camera.Get(); // name guessed
        p_control->SetFocus(CThreeDwords(0.0f, 1.5f, 0.0f), 1);
        p_control = (MEPivotFocusCam*) m_camera.Get(); // name guessed
        p_control->SetPivot(CThreeDwords(), 1);
        m_camera.m_ptr->SetDistance(0.0f, true);
    }
    m_menu = new C3DMenuControl((undefined4) m_container, MenuCameraOf(m_camera), page);
    RestoreItem();
}

// The same code as CTrackMenu::Close (0x0041e350); the linker kept that copy.
void CChampionshipMenu::Close()
{
    RememberItem();
    CMenuModule::Close();
}

// The same code as CTrackMenu::Animate (0x0041e780); the linker kept that copy.
void CChampionshipMenu::Animate()
{
    if (m_camera.m_ptr) {
        m_cameraMatrix = m_camera.m_ptr->m_matrix;
    }
    CMenuModule::Animate();
}

static inline CChampionshipInfo* FindChampionship(CGameInfo* p_info, int p_index)
{
    std::vector<CChampionshipInfo*>& entries = p_info->GetChampionships();
    for (unsigned int i = 0; i < entries.size(); i++) {
        CChampionshipInfo* entry = entries[i];
        if (entry && p_index == (int) i) {
            return entry;
        }
    }
    return NULL;
}

// FUNCTION: GRACHTEN 0x00415e70
CChampionshipInfo* CChampionshipMenu::GetSelected()
{
    if (m_menu) {
        C3DMenuControl::Item* item = m_menu->m_selectedItem;
        CGameInfo* info = GetGameInfo(); // name guessed
        if (info && item) {
            std::vector<CChampionshipInfo*>& entries = info->GetChampionships();
            for (unsigned int i = 0; i < entries.size(); i++) {
                CChampionshipInfo* entry = entries[i]; // name guessed
                if (entry && item->m_index == (int) i) {
                    return entry;
                }
            }
        }
    }
    return NULL;
}

// FUNCTION: GRACHTEN 0x00415ec0
int CChampionshipMenu::GetChoice()
{
    CMenuModule::GetChoice();
    C3DMenuControl::Item* active = m_menu->m_selectedItem;
    if (active && active->m_active && m_menu) {
        C3DMenuControl::Item* item = m_menu->m_selectedItem;
        CGameInfo* info = GetGameInfo(); // name guessed
        if (info && item && FindChampionship(info, item->m_index)) {
            SetState(6);
            return CHOICE_CHAMPIONSHIP_CHOSEN;
        }
    }
    return 0;
}
