/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
#include <math.h>

#include "game.h"
#include "gameinfo.h"
#include "menu.h"
#include "objectlist.h"
#include "sound.h"
#include "torpedocontrol.h"
#include "unknowns.h"
#include "hudstyle.h"
#include "engine/me3dapi.h"
#include "watercontrol.h"
#include "screens.h"

extern undefined4 g_skipTextureLevels;

struct MEColorCallbackData;
void DarkenMaterial(MEColorCallbackData* p_data); // game/menumodule.cpp

// FUNCTION: GRACHTEN 0x00415f60
CCharacterMenu::CCharacterMenu() : m_savedScenery(0)
{
    m_fieldOfView = 1.5707964f;
}

// FUNCTION: GRACHTEN 0x00415f90
CString CCharacterMenu::GetName()
{
    return "CharMenu";
}

// FUNCTION: GRACHTEN 0x00415fc0
undefined4 CCharacterMenu::GetHelpTextId()
{
    return 0x2729;
}

// FUNCTION: GRACHTEN 0x00415fd0
int CCharacterMenu::GetBackChoice()
{
    return CHOICE_CHARACTER_BACK;
}

static inline std::vector<CCharacterInfo*>& GetEntries(CGameInfo* p_info)
{
    return p_info->GetCharacters();
}

// names guessed
static inline CCharacterInfo* FindEntry(CCharacterMenu* p_menu, C3DMenuControl::Item* p_item)
{
    CGameInfo* info; // name guessed
    if (p_menu->m_menu && (info = GetGameInfo()) != NULL && p_item) {
        for (unsigned int i = 0; i < GetEntries(info).size(); i++) {
            CCharacterInfo* candidate = GetEntries(info)[i]; // name guessed
            if (candidate && p_item->m_index == (int) i) {
                return candidate;
            }
        }
    }
    return NULL;
}

// The entry of the game info that the selected item of the menu stands for,
// or NULL. The menus before this one call it on the character menu.
// names guessed
// FUNCTION: GRACHTEN 0x004160a0
CCharacterInfo* CCharacterMenu::GetSelectedEntry()
{
    return FindEntry(this, m_menu->m_selectedItem);
}

// FUNCTION: GRACHTEN 0x004160f0
int CCharacterMenu::GetChoice()
{
    CMenuModule::GetChoice();
    UpdateValues();
    C3DMenuControl::Item* item = m_menu->m_selectedItem;
    CGameInfo* info; // name guessed
    if (item && item->m_active && m_menu && (info = GetGameInfo()) != NULL) {
        CCharacterInfo* entry = NULL; // name guessed
        for (unsigned int i = 0; i < GetEntries(info).size(); i++) {
            CCharacterInfo* candidate = GetEntries(info)[i]; // name guessed
            if (candidate && item->m_index == (int) i) {
                entry = candidate;
                break;
            }
        }
        if (entry) {
            SetState(6);
            m_shutter->ShowTexts(true);
            return CHOICE_CHARACTER_CHOSEN;
        }
    }
    return 0;
}

// GLOBAL: GRACHTEN 0x004eca90
static const float g_characterItemValue = 0.0f; // name guessed

// The double the boat rocks by, kept in this file's constant pool by the
// exe's linker. CAwardModule::Update bobs its camera by it too.
// GLOBAL: GRACHTEN 0x004ecac8
extern const double g_cameraBob = 0.05;

// FUNCTION: GRACHTEN 0x00416170
void CCharacterMenu::Animate()
{
    float time = g_game->m_time * 0.001f; // name guessed: in seconds
    if (m_camera.m_ptr) {
        m_cameraMatrix = m_camera.m_ptr->m_matrix;
    }
    m_cameraMatrix.Translate(MEVector3(0.0f, cos(time * 0.25) * g_cameraBob, 0.0f));
    CMenuModule::Animate();
}

// As in championshipmenu.cpp, register the temporary for cleanup before
// calling GetName. name guessed
static inline const CString& ModelName(const CString& p_name)
{
    return p_name;
}

// name guessed
static inline MEPivotFocusCam* MenuCameraOf(const CMenuControlHolder& p_holder)
{
    return p_holder.m_ptr;
}

// Build the quay, the water in front of it, and one boat with its own
// model for each entry. Boats the profile lacks are drawn dark. names guessed
// FUNCTION: GRACHTEN 0x004161f0
void CCharacterMenu::Open()
{
    CMenuModule::Open();
    m_fieldOfView = 0.7853982f; // pi / 4
    undefined4 saved = g_skipTextureLevels; // name guessed
    g_skipTextureLevels = 0;
    m_container->AddChild(new MEModelControl(METransform(MEVector3(0.0f, -0.629f, 0.0f)), "Media\\Menu\\Boats\\interface_kade.meo"));

    if (g_objectList.m_stage) {
        MERefPtr<MELightControl>& current = g_objectList.m_stage->m_directionalLight; // name guessed
        if (m_savedLight.m_ptr != current.m_ptr) {
            if (m_savedLight.m_ptr) {
                m_savedLight.m_ptr->ReleaseCount();
                m_savedLight.m_ptr = NULL;
            }
            m_savedLight.m_ptr = current.m_ptr;
            ((CRefHolder*) &m_savedLight)->AddRefHolder();
        }
        MERefPtr<MELightControl>& light = g_objectList.m_stage->m_directionalLight; // name guessed
        if (light.m_ptr != (MELightControl*) m_directionalLight.m_ptr) {
            if (light.m_ptr) {
                light.m_ptr->ReleaseCount();
                light.m_ptr = NULL;
            }
            light.m_ptr = (MELightControl*) m_directionalLight.m_ptr;
            ((CRefHolder*) &light)->AddRefHolder();
        }
    }

    m_savedScenery = g_objectList.m_scenery;
    g_objectList.m_scenery = new CScenery();
    CWaterControl* water = new CWaterControl(); // name guessed
    MERefPtr<CWaterControl>& slot = g_objectList.m_scenery->m_water;
    if (slot.m_ptr != water) {
        if (slot.m_ptr) {
            slot.m_ptr->ReleaseCount();
            slot.m_ptr = NULL;
        }
        slot.m_ptr = water;
        ((CRefHolder*) &slot)->AddRefHolder();
    }
    if (CWaterControl* current = g_objectList.m_scenery->m_water) { // name guessed
        current->SetQuality(0);
        g_objectList.m_scenery->m_water->m_gridSize = 128;
        g_objectList.m_scenery->m_water->m_detailedCount = 40;
        g_objectList.m_scenery->m_water->m_cellCount = 40;
        g_objectList.m_scenery->m_water->FillDampingTable();
        MEVector2 corner(m_farPlane, m_farPlane); // name guessed
        g_objectList.m_scenery->m_water->Create(MEVector2(-m_farPlane, -m_farPlane), corner);
        m_container->AddChild(g_objectList.m_scenery->m_water);
    }

    CGameInfo* info = GetGameInfo(); // name guessed
    C3DMenuControl::Page* page = new C3DMenuControl::Page(g_stringTable.GetString(10068), NULL); // name guessed
    if (info) {
        for (unsigned int i = 0; i < GetEntries(info).size(); i++) {
            CCharacterInfo* entry = GetEntries(info)[i]; // name guessed
            if (entry) {
                CFakeFloatingControl* boat = new CFakeFloatingControl(entry->m_transform, entry->m_model); // name guessed
                m_container->AddChild(boat);
                MEModelControl* model = new MEModelControl(entry->m_characterTransform, entry->m_characterModel); // name guessed
                m_container->AddChild(model);
                bool owned = theApp.IsCharacterUnlocked(entry); // name guessed
                if (!owned) {
                    boat->ForEachMaterial((MEControlCallback) DarkenMaterial);
                    model->ForEachMaterial((MEControlCallback) DarkenMaterial);
                }
                C3DMenuControl::Item* item = new C3DMenuControl::Item( // name guessed
                    i, entry->m_name, ModelName(boat->GetName()), g_characterItemValue, true, NULL, NULL
                );
                item->m_active = owned;
                page->AddItem(item);
            }
        }
    }
    g_skipTextureLevels = saved;

    if (m_camera.m_ptr) {
        m_camera.m_ptr->SetSpeed(0.003f);
        MEPivotFocusCam* p_control = (MEPivotFocusCam*) m_camera.Get();
        p_control->SetFocus(CThreeDwords(0.0f, 5.0f, 0.0f), 1);
        p_control = (MEPivotFocusCam*) m_camera.Get();
        p_control->SetPivot(CThreeDwords(), 1);
        m_camera.m_ptr->SetDistance(0.0f, true);
    }
    m_menu = new C3DMenuControl((undefined4) m_container, MenuCameraOf(m_camera), page);
    if (m_menu) {
        m_menu->SetFocusOffset(MEVector3(0.0f, 0.0f, 0.0f));
        RestoreItem();
    }
    ShowValues();
}

// Sets the vector at 0x10 and shows the current item again. name guessed
// FUNCTION: GRACHTEN 0x00416760
void C3DMenuControl::SetFocusOffset(MEVector3 p_offset)
{
    m_focusOffset = p_offset;
    ShowItem(GetCurrentItem(), false);
}

// FUNCTION: GRACHTEN 0x00416790
void CCharacterMenu::Close()
{
    RememberItem();
    delete g_objectList.m_scenery;
    g_objectList.m_scenery = NULL;
    g_objectList.m_scenery = m_savedScenery;
    if (g_objectList.m_stage) {
        g_objectList.m_stage->m_directionalLight = m_savedLight;
    }
    CMenuModule::Close();
}

// name guessed
static inline const MERefPtr<CTextBoxControl>& StatsBox(CCharacterMenu* p_menu)
{
    return p_menu->m_valuesBox;
}

// name guessed
static inline void SetStatsBorder(CTextBoxControl* p_box, const RECT& p_viewport)
{
    p_box->m_border = MEVector2(
        0.009375f,
        0.009375f / ((float) (p_viewport.bottom - p_viewport.top) / (p_viewport.right - p_viewport.left))
    );
}

// Align the box with the bottom left before applying the inset. name guessed
static inline MEVector2 StatsOrigin(CTextBoxControl* p_box)
{
    return MEVector2(0.0f, 1.0f - p_box->GetSize().m_y);
}

// name guessed
static inline void PlaceStats(const MERefPtr<CTextBoxControl>& p_box, const MEVector2& p_origin)
{
    MEVector2 position(p_origin.m_x + 0.025f, p_origin.m_y - 0.025f); // name guessed
    CTextBoxControl* box = p_box.m_ptr; // name guessed
    box->m_position = position;
    box->m_changed = true;
}

// Puts up the box beside the boats with the three texts 10069 to 10071 in its
// middle column; the slot at 0x00416c00 fills in the boat's values. The old
// box closes first. MERefPtr's Clear and AddRef stay out of line here
// (0x0041b700, 0x00403f20), as in gamemodule.cpp. names guessed
// FUNCTION: GRACHTEN 0x00416820
void CCharacterMenu::ShowValues()
{
    MERefPtr<CTextBoxControl>& box = m_valuesBox;
    if (box) {
        box->Close();
#pragma inline_depth(0)
        if (box.m_ptr != NULL) {
            box.Clear();
            box.m_ptr = NULL;
            box.AddRefHolder();
        }
#pragma inline_depth()
    }
    MESize2 textSize(0.03f, 0.05f);  // name guessed
    MESize2 titleSize(0.04f, 0.06f); // name guessed
    MEColor color(0x7d, 0xad, 0xff); // name guessed
    CTextBoxControl* created = new CTextBoxControl( // name guessed
        "textbox.bmp", "textbox_alpha.bmp", "Media\\textures\\Font_Shadow.bmp", textSize, titleSize
    );
#pragma inline_depth(0)
    if (box.m_ptr != created) {
        box.Clear();
        box.m_ptr = created;
        box.AddRefHolder();
    }
#pragma inline_depth()
    box->m_lineSpace = -0.003f;
    SetStatsBorder(box, g_3dAPI->m_viewport);
    box->AddColumn(0.019f, 0, false);
    box->AddColumn(0.1425f, 0, false);
    box->AddColumn(0.019f, 0, false);
    box->AddColumn(0.1425f, 0, false);
    box->AddColumn(0.019f, 0, false);
    box->AddColumn(0.57f, 2, false);
    box->AddColumn(0.019f, 0, false);
    box->AddRow(color, color, true);
    box->AddRow(color, color, true);
    box->AddRow(color, color, true);
    StatsBox(this)->SetCell(1, 0, std::string(g_stringTable.GetString(10069)));
    StatsBox(this)->SetCell(1, 1, std::string(g_stringTable.GetString(10070)));
    StatsBox(this)->SetCell(1, 2, std::string(g_stringTable.GetString(10071)));
    PlaceStats(StatsBox(this), StatsOrigin(StatsBox(this)));
    StatsBox(this)->Open();
    g_world->AddChild(box);
}

// Fills the box of 0x00416820 for the boat the menu is on: three texts
// for its speed, acceleration and steering in column 3, and the
// character's description in column 5, or "---" in all six when the boat
// cannot be chosen. names guessed
// FindEntry keeps the two calls to vector::size. Accessing the text box
// through StatsBox in the first branch also affects how VC6 builds
// the six temporary strings in the other branch.
// FUNCTION: GRACHTEN 0x00416c00
void CCharacterMenu::UpdateValues()
{
    C3DMenuControl::Item* item = m_menu->GetCurrentItem(); // name guessed
    CCharacterInfo* entry = FindEntry(this, item); // name guessed
    if (item && item->m_active && entry) {
        StatsBox(this)->SetCell(3, 0, std::string(GetText(entry->m_speed)));
        StatsBox(this)->SetCell(3, 1, std::string(GetText(entry->m_acceleration)));
        StatsBox(this)->SetCell(3, 2, std::string(GetText(entry->m_steering)));
        StatsBox(this)->SetCell(5, 0, std::string(entry->m_description1));
        StatsBox(this)->SetCell(5, 1, std::string(entry->m_description2));
        StatsBox(this)->SetCell(5, 2, std::string(entry->m_description3));
    }
    else {
        m_valuesBox->SetCell(3, 0, std::string("---"));
        m_valuesBox->SetCell(3, 1, std::string("---"));
        m_valuesBox->SetCell(3, 2, std::string("---"));
        m_valuesBox->SetCell(5, 0, std::string("---"));
        m_valuesBox->SetCell(5, 1, std::string("---"));
        m_valuesBox->SetCell(5, 2, std::string("---"));
    }
}

// One of three texts from the string table, or an empty text. The menu's
// slot 0x00416c00 asks for it with the speed, the acceleration and the steering.
// FUNCTION: GRACHTEN 0x00417240
CString CCharacterMenu::GetText(int p_index) // name guessed
{
    switch (p_index) {
    case 0:
        return g_stringTable.GetString(10072);
    case 1:
        return g_stringTable.GetString(10073);
    case 2:
        return g_stringTable.GetString(10074);
    }
    return "";
}
