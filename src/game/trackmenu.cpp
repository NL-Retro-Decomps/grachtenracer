/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
#include "menu.h"

#include "gameinfo.h"
#include "sound.h"
#include "screens.h"

extern undefined4 g_skipTextureLevels;

// This file's copy of the float every Item is made with; the exe reads it
// back as a load instead of pushing the literal.
// GLOBAL: GRACHTEN 0x004eccd8
static const float g_trackItemDistance = 0.0f;


// The item value the track menu gives every track. name guessed

// FUNCTION: GRACHTEN 0x0041e290
CTrackMenu::CTrackMenu() : m_unk0x8c(0)
{
}

// FUNCTION: GRACHTEN 0x0041e2b0
CString CTrackMenu::GetName()
{
    return IsOnScreen(SCREEN_QUICK_RACE_CHAMPIONSHIP_MENU, SCREEN_QUICK_RACE_TRACK_MENU, SCREEN_QUICK_RACE_CHARACTER_MENU, SCREEN_QUICK_RACE) ? "TrackMenu" : "SightTrackMenu";
}

// FUNCTION: GRACHTEN 0x0041e310
undefined4 CTrackMenu::GetHelpTextId()
{
    return IsOnScreen(SCREEN_QUICK_RACE_CHAMPIONSHIP_MENU, SCREEN_QUICK_RACE_TRACK_MENU, SCREEN_QUICK_RACE_CHARACTER_MENU, SCREEN_QUICK_RACE) ? 0x272d : 0x272f;
}

// FUNCTION: GRACHTEN 0x0041e350
void CTrackMenu::Close()
{
    RememberItem();
    CMenuModule::Close();
}

// FUNCTION: GRACHTEN 0x0041e370
int CTrackMenu::GetBackChoice()
{
    return CHOICE_TRACK_BACK;
}

// name guessed
static inline MEPivotFocusCam* CameraOf(const CMenuControlHolder& p_holder)
{
    return p_holder.m_ptr;
}

// As in the championship menu, binding the temporary through a reference
// makes VC6 register its cleanup before the virtual GetName call.
static inline const CString& ModelName(const CString& p_name) // name guessed
{
    return p_name;
}

// Builds the menu's world: the camera's angle, one page with a model per
// track and the menu control that shows it. name guessed
// FUNCTION: GRACHTEN 0x0041e3a0
void CTrackMenu::Open()
{
    CMenuModule::Open();
    m_fieldOfView = 0.7853982f; // pi / 4
    undefined4 saved = g_skipTextureLevels; // name guessed
    g_skipTextureLevels = 0;
    C3DMenuControl::Page* page = new C3DMenuControl::Page(g_stringTable.GetString(IsOnScreen(SCREEN_QUICK_RACE_CHAMPIONSHIP_MENU, SCREEN_QUICK_RACE_TRACK_MENU, SCREEN_QUICK_RACE_CHARACTER_MENU, SCREEN_QUICK_RACE) ? 10075 : 10067), NULL); // name guessed
    CGameInfo* info = GetGameInfo(); // name guessed
    if (info && page) {
        CChampionshipInfo* trackList = theApp.m_championship; // name guessed
        if (trackList) {
            unsigned int i;
            int id; // name guessed: the menu numbers the tracks 1, 21, 41, ...
            for (i = 0, id = 1; i < trackList->GetTracks().size(); i++, id += 20) {
                CTrackInfo* entry = trackList->GetTracks()[i]; // name guessed
                if (entry) {
                    MEModelControl* model = new MEModelControl(entry->m_transform, entry->m_model); // name guessed
                    m_container->AddChild(model);
                    C3DMenuControl::Item* item = new C3DMenuControl::Item(
                        id, entry->m_name, ModelName(model->GetName()), g_trackItemDistance, true, NULL, NULL); // name guessed
                    page->AddItem(item);
                }
            }
        }
    }
    g_skipTextureLevels = saved;

    if (m_camera.m_ptr) {
        m_camera.m_ptr->SetSpeed(0.003f);
        MEPivotFocusCam* p_control = (MEPivotFocusCam*) m_camera.Get(); // name guessed
        p_control->SetFocus(CThreeDwords(0.0f, 10.0f, 0.0f), 1);
        p_control = (MEPivotFocusCam*) m_camera.Get(); // name guessed
        p_control->SetPivot(CThreeDwords(), 1);
        m_camera.m_ptr->SetDistance(0.0f, true);
    }
    m_menu = new C3DMenuControl((undefined4) m_container, CameraOf(m_camera), page);
    RestoreItem();
}

// FUNCTION: GRACHTEN 0x0041e6a0
int CTrackMenu::GetChoice()
{
    CMenuModule::GetChoice();
    if (m_menu) {
        C3DMenuControl::Item* item = m_menu->m_selectedItem;
        if (GetGameInfo() && item && theApp.m_championship) {
            CTrackInfo* entry = NULL; // name guessed
            unsigned int i;
            int id; // name guessed: the menu numbers the tracks 1, 21, 41, ...
            for (i = 0, id = 1; i < theApp.m_championship->GetTracks().size(); i++, id += 20) {
                CTrackInfo* candidate = theApp.m_championship->GetTracks()[i]; // name guessed
                if (candidate && item->m_index == id) {
                    entry = candidate;
                    break;
                }
            }
            if (entry) {
                SetState(6);
                return CHOICE_TRACK_CHOSEN;
            }
        }
    }
    return 0;
}

// The track the menu points at, or NULL. name guessed
// FUNCTION: GRACHTEN 0x0041e720
CTrackInfo* CTrackMenu::GetSelected() // name guessed
{
    if (m_menu) {
        C3DMenuControl::Item* item = m_menu->m_selectedItem;
        if (GetGameInfo() && item && theApp.m_championship) {
            unsigned int i;
            int id; // name guessed: the menu numbers the tracks 1, 21, 41, ...
            for (i = 0, id = 1; i < theApp.m_championship->GetTracks().size(); i++, id += 20) {
                CTrackInfo* candidate = theApp.m_championship->GetTracks()[i]; // name guessed
                if (candidate && item->m_index == id) {
                    return candidate;
                }
            }
        }
    }
    return NULL;
}

// FUNCTION: GRACHTEN 0x0041e780
void CTrackMenu::Animate()
{
    if (m_camera.m_ptr) {
        m_cameraMatrix = m_camera.m_ptr->m_matrix;
    }
    CMenuModule::Animate();
}
