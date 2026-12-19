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

extern char g_unk0x520028[];
extern undefined4 g_unk0x522d4c;

struct MEColorCallbackData;
void FUN_0041a040(MEColorCallbackData* p_data); // game/menumodule.cpp

// FUNCTION: GRACHTEN 0x00415f60
CCharacterMenu::CCharacterMenu() : m_unk0x90(0)
{
    m_unk0x44 = 1.5707964f;
}

// FUNCTION: GRACHTEN 0x00415f90
CString CCharacterMenu::VTable0x18()
{
    return "CharMenu";
}

// FUNCTION: GRACHTEN 0x00415fc0
undefined4 CCharacterMenu::VTable0x1c()
{
    return 0x2729;
}

// FUNCTION: GRACHTEN 0x00415fd0
int CCharacterMenu::VTable0x24()
{
    return 15;
}

// CGameInfo's member at 0x10 has the layout of a vector of pointers.
// name guessed
static inline std::vector<CGameInfoStrings*>& GetEntries(CGameInfo* p_info)
{
    return *(std::vector<CGameInfoStrings*>*) &p_info->m_unk0x10;
}

// The entry of the game info that the selected item of the menu stands for,
// or NULL. The menus before this one call it on the character menu.
// names guessed
// FUNCTION: GRACHTEN 0x004160a0
CGameInfoStrings* CCharacterMenu::GetSelectedEntry()
{
    CMenuModuleUnk0x18::Item* item = m_unk0x18->m_unk0x30; // name guessed
    CGameInfo* info; // name guessed
    if (m_unk0x18 && (info = GetGameInfo()) != NULL && item) {
        for (unsigned int i = 0; i < GetEntries(info).size(); i++) {
            CGameInfoStrings* candidate = GetEntries(info)[i]; // name guessed
            if (candidate && item->m_index == (int) i) {
                return candidate;
            }
        }
    }
    return NULL;
}

// FUNCTION: GRACHTEN 0x004160f0
int CCharacterMenu::VTable0x28()
{
    CMenuModule::VTable0x28();
    FUN_00416c00();
    CMenuModuleUnk0x18::Item* item = m_unk0x18->m_unk0x30; // name guessed
    CGameInfo* info; // name guessed
    if (item && item->m_active && m_unk0x18 && (info = GetGameInfo()) != NULL) {
        CGameInfoStrings* entry = NULL; // name guessed
        for (unsigned int i = 0; i < GetEntries(info).size(); i++) {
            CGameInfoStrings* candidate = GetEntries(info)[i]; // name guessed
            if (candidate && item->m_index == (int) i) {
                entry = candidate;
                break;
            }
        }
        if (entry) {
            SetState(6);
            m_unk0x2c->FUN_0044f330(true);
            return 14;
        }
    }
    return 0;
}

// The double the boat rocks by, kept in this file's constant pool by the
// exe's linker. CAwardModule::UpdateMusic bobs its camera by it too.
// GLOBAL: GRACHTEN 0x004ecac8
extern const double g_unk0x4ecac8 = 0.05;

// FUNCTION: GRACHTEN 0x00416170
void CCharacterMenu::VTable0x2c()
{
    float time = g_game->m_time * 0.001f; // name guessed: in seconds
    if (m_unk0x30.m_unk0x00) {
        m_unk0x4c = m_unk0x30.m_unk0x00->m_matrix;
    }
    m_unk0x4c.Translate(MEVector3(0.0f, cos(time * 0.25) * g_unk0x4ecac8, 0.0f));
    CMenuModule::VTable0x2c();
}

// Builds the menu's world: the quay, the water in front of it, and one boat
// with its own model for every entry of the game info. The boats the profile
// does not have yet are drawn dark. The original passes the items' 0.0 from a
// named constant (0x004eca90, just before this class's vtable); with that
// constant our link order puts the vtable 4 bytes off the original's 8-byte
// alignment, and the padding behind it costs VTable0x2c its 0.05, so the
// literal stands in. names guessed
// FUNCTION: GRACHTEN 0x004161f0
void CCharacterMenu::VTable0x0c()
{
    CMenuModule::VTable0x0c();
    m_unk0x44 = 0.7853982f; // pi / 4
    undefined4 saved = g_unk0x522d4c; // name guessed
    g_unk0x522d4c = 0;
    m_unk0x3c->AddChild(new MEModelControl(METransform(MEVector3(0.0f, -0.629f, 0.0f)), "Media\\Menu\\Boats\\interface_kade.meo"));

    if (g_objectList.m_unk0x04) {
        MERefPtr<MELightControl>& current = g_objectList.m_unk0x04->m_directionalLight; // name guessed
        if (m_unk0x94.m_ptr != current.m_ptr) {
            if (m_unk0x94.m_ptr) {
                m_unk0x94.m_ptr->ReleaseCount();
                m_unk0x94.m_ptr = NULL;
            }
            m_unk0x94.m_ptr = current.m_ptr;
            ((CRefHolder*) &m_unk0x94)->AddRefHolder();
        }
        MERefPtr<MELightControl>& light = g_objectList.m_unk0x04->m_directionalLight; // name guessed
        if (light.m_ptr != (MELightControl*) m_unk0x38.m_ptr) {
            if (light.m_ptr) {
                light.m_ptr->ReleaseCount();
                light.m_ptr = NULL;
            }
            light.m_ptr = (MELightControl*) m_unk0x38.m_ptr;
            ((CRefHolder*) &light)->AddRefHolder();
        }
    }

    m_unk0x90 = g_objectList.m_unk0x00;
    g_objectList.m_unk0x00 = new CItemSource();
    CWaterControl* water = new CWaterControl(); // name guessed
    MERefPtr<CWaterControl>& slot = g_objectList.m_unk0x00->m_unk0x20; // name guessed
    if (slot.m_ptr != water) {
        if (slot.m_ptr) {
            slot.m_ptr->ReleaseCount();
            slot.m_ptr = NULL;
        }
        slot.m_ptr = water;
        ((CRefHolder*) &slot)->AddRefHolder();
    }
    if (g_objectList.m_unk0x00->m_unk0x20) {
        g_objectList.m_unk0x00->m_unk0x20->SetQuality(0);
        g_objectList.m_unk0x00->m_unk0x20->m_unk0xa0 = 128;
        g_objectList.m_unk0x00->m_unk0x20->m_unk0xa8 = 40;
        g_objectList.m_unk0x00->m_unk0x20->m_unk0xa4 = 40;
        g_objectList.m_unk0x00->m_unk0x20->FUN_00455890();
        MEVector2 corner(m_unk0x40, m_unk0x40); // name guessed
        g_objectList.m_unk0x00->m_unk0x20->FUN_004561a0(MEVector2(-m_unk0x40, -m_unk0x40), corner);
        m_unk0x3c->AddChild(g_objectList.m_unk0x00->m_unk0x20);
    }

    CGameInfo* info = GetGameInfo(); // name guessed
    CMenuModuleUnk0x18::Page* page = new CMenuModuleUnk0x18::Page(g_stringTable.GetString(10068), NULL); // name guessed
    if (info) {
        for (unsigned int i = 0; i < GetEntries(info).size(); i++) {
            CGameInfoWide* entry = (CGameInfoWide*) GetEntries(info)[i]; // name guessed
            if (entry) {
                CFakeFloatingControl* boat = new CFakeFloatingControl(entry->m_unk0x04, entry->m_unk0x00); // name guessed
                m_unk0x3c->AddChild(boat);
                MEModelControl* model = new MEModelControl(entry->m_unk0x50, entry->m_unk0x4c); // name guessed
                m_unk0x3c->AddChild(model);
                bool owned = theApp.FUN_00405f60((unsigned long) entry); // name guessed
                if (!owned) {
                    boat->VTable0x34((MEControlCallback) FUN_0041a040);
                    model->VTable0x34((MEControlCallback) FUN_0041a040);
                }
                CMenuModuleUnk0x18::Item* item = new CMenuModuleUnk0x18::Item(i, entry->m_unk0x38, boat->GetName(), 0.0f, true, NULL, NULL); // name guessed
                item->m_active = owned;
                page->AddItem(item);
            }
        }
    }
    g_unk0x522d4c = saved;

    if (m_unk0x30.m_unk0x00) {
        m_unk0x30.m_unk0x00->VTable0x5c(0.003f);
        MEPivotFocusCam* p_control = (MEPivotFocusCam*) m_unk0x30.Get();
        p_control->VTable0x50(CThreeDwords(0.0f, 5.0f, 0.0f), 1);
        p_control = (MEPivotFocusCam*) m_unk0x30.Get();
        p_control->VTable0x58(CThreeDwords(), 1);
        m_unk0x30.m_unk0x00->VTable0x54(0.0f, true);
    }
    m_unk0x18 = new CMenuModuleUnk0x18((undefined4) m_unk0x3c, m_unk0x30.m_unk0x00, page);
    if (m_unk0x18) {
        m_unk0x18->SetUnk0x10(MEVector3(0.0f, 0.0f, 0.0f));
        FUN_0041b400();
    }
    FUN_00416820();
}

// Sets the vector at 0x10 and shows the current item again. name guessed
// FUNCTION: GRACHTEN 0x00416760
void CMenuModuleUnk0x18::SetUnk0x10(MEVector3 p_value)
{
    m_unk0x10 = p_value;
    VTable0x00(GetCurrentItem(), false);
}

// FUNCTION: GRACHTEN 0x00416790
void CCharacterMenu::VTable0x10()
{
    FUN_0041b4c0();
    delete g_objectList.m_unk0x00;
    g_objectList.m_unk0x00 = NULL;
    g_objectList.m_unk0x00 = m_unk0x90;
    if (g_objectList.m_unk0x04) {
        g_objectList.m_unk0x04->m_directionalLight = m_unk0x94;
    }
    CMenuModule::VTable0x10();
}

// Puts up the box beside the boats with the three texts 10069 to 10071 in its
// middle column; the slot at 0x00416c00 fills in the boat's values. The old
// box closes first. MERefPtr's Clear and AddRef stay out of line here
// (0x0041b700, 0x00403f20), as in gamemodule.cpp. names guessed
// FUNCTION: GRACHTEN 0x00416820
void CCharacterMenu::FUN_00416820()
{
    MERefPtr<CTextBoxControl>& box = m_unk0x8c; // name guessed
    if (box) {
        box->FUN_00450080();
#pragma inline_depth(0)
        if (box.m_ptr != NULL) {
            ((MERefPtr<MEReferencable>*) &box)->Clear();
            box.m_ptr = NULL;
            ((CRefHolder*) &box)->AddRefHolder();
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
        ((MERefPtr<MEReferencable>*) &box)->Clear();
        box.m_ptr = created;
        ((CRefHolder*) &box)->AddRefHolder();
    }
#pragma inline_depth()
    box->m_unk0x124 = -0.003f;
    box->m_unk0xcc = MEVector2(
        0.009375f,
        0.009375f / ((float) (g_unk0x522e6c->m_viewport.bottom - g_unk0x522e6c->m_viewport.top) /
                     (g_unk0x522e6c->m_viewport.right - g_unk0x522e6c->m_viewport.left))
    );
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
    box->SetCell(1, 0, std::string(g_stringTable.GetString(10069)));
    box->SetCell(1, 1, std::string(g_stringTable.GetString(10070)));
    box->SetCell(1, 2, std::string(g_stringTable.GetString(10071)));
    box->SetPosition(MEVector2(0.025f, 1.0f - box->GetSize().m_y - 0.025f));
    box->FUN_00450070();
    g_world->AddChild(box);
}

// The number of entries. name guessed
static inline unsigned int EntryCount(CGameInfo* p_info)
{
    return GetEntries(p_info).size();
}

// Fills the box of 0x00416820 for the boat the menu is on: three texts
// chosen by the entry's numbers at 0x80 to 0x88 in column 3 and the entry's
// strings at 0x3c to 0x44 in column 5, or "---" in all six when the boat
// cannot be chosen. names guessed
// 84.00%. EntryCount puts the vector's size under an inline function, whose
// small share of VC6's inline budget makes it a call, as in the exe. Still
// different: in the "---" branch the exe calls assign for the first two
// strings and _Eos for the fifth, which needs sites between the fifth and
// the sixth call that we have not found.
// FUNCTION: GRACHTEN 0x00416c00
void CCharacterMenu::FUN_00416c00()
{
    CMenuModuleUnk0x18::Item* item = m_unk0x18->GetCurrentItem(); // name guessed
    CGameInfoStrings* entry = NULL; // name guessed
    CGameInfo* info; // name guessed
    if (m_unk0x18 && (info = GetGameInfo()) != NULL && item) {
        for (unsigned int i = 0; i < EntryCount(info); i++) {
            CGameInfoStrings* candidate = GetEntries(info)[i]; // name guessed
            if (candidate && item->m_index == (int) i) {
                entry = candidate;
                break;
            }
        }
    }
    if (item && item->m_active && entry) {
        CGameInfoWide* wide = (CGameInfoWide*) entry; // name guessed
        m_unk0x8c->SetCell(3, 0, std::string(GetText(wide->m_unk0x80)));
        m_unk0x8c->SetCell(3, 1, std::string(GetText(wide->m_unk0x84)));
        m_unk0x8c->SetCell(3, 2, std::string(GetText(wide->m_unk0x88)));
        m_unk0x8c->SetCell(5, 0, std::string(entry->m_unk0x3c));
        m_unk0x8c->SetCell(5, 1, std::string(entry->m_unk0x40));
        m_unk0x8c->SetCell(5, 2, std::string(entry->m_unk0x44));
    }
    else {
        m_unk0x8c->SetCell(3, 0, std::string("---"));
        m_unk0x8c->SetCell(3, 1, std::string("---"));
        m_unk0x8c->SetCell(3, 2, std::string("---"));
        m_unk0x8c->SetCell(5, 0, std::string("---"));
        m_unk0x8c->SetCell(5, 1, std::string("---"));
        m_unk0x8c->SetCell(5, 2, std::string("---"));
    }
}

// One of three texts from the string table, or an empty text. The menu's
// slot 0x00416c00 asks for it with a number it reads at 0x80 of an entry.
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
    return g_unk0x520028;
}
