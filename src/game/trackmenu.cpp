#include "menu.h"

#include "gameinfo.h"
#include "sound.h"

extern undefined4 g_unk0x522d4c;

// This file's copy of the float every Item is made with; the exe reads it
// back as a load instead of pushing the literal.
// GLOBAL: GRACHTEN 0x004eccd8
static const float g_unk0x4eccd8 = 0.0f;

DECOMP_SIZE_ASSERT(CTrackListEntry, 0x3c)

// The item value the track menu gives every track. name guessed

// FUNCTION: GRACHTEN 0x0041e290
CTrackMenu::CTrackMenu() : m_unk0x8c(0)
{
}

// FUNCTION: GRACHTEN 0x0041e2b0
CString CTrackMenu::VTable0x18()
{
    return IsUnk0x51ff70(6, 7, 8, 9) ? "TrackMenu" : "SightTrackMenu";
}

// FUNCTION: GRACHTEN 0x0041e310
undefined4 CTrackMenu::VTable0x1c()
{
    return IsUnk0x51ff70(6, 7, 8, 9) ? 0x272d : 0x272f;
}

// FUNCTION: GRACHTEN 0x0041e350
void CTrackMenu::VTable0x10()
{
    FUN_0041b4c0();
    CMenuModule::VTable0x10();
}

// FUNCTION: GRACHTEN 0x0041e370
int CTrackMenu::VTable0x24()
{
    return 13;
}

// name guessed
static inline MEPivotFocusCam* CameraOf(const CMenuControlHolder& p_holder)
{
    return p_holder.m_unk0x00;
}

// name guessed
static inline const CString& NameRef(const CString& p_name)
// As in the championship menu, binding the temporary through a reference
// makes VC6 register its cleanup before the virtual GetName call.
static inline const CString& ModelName(const CString& p_name) // name guessed
{
    return p_name;
}

// Builds the menu's world: the camera's angle, one page with a model per
// track and the menu control that shows it. name guessed
// FUNCTION: GRACHTEN 0x0041e3a0
void CTrackMenu::VTable0x0c()
{
    CMenuModule::VTable0x0c();
    m_unk0x44 = 0.7853982f; // pi / 4
    undefined4 saved = g_unk0x522d4c; // name guessed
    g_unk0x522d4c = 0;
    CMenuModuleUnk0x18::Page* page = new CMenuModuleUnk0x18::Page(g_stringTable.GetString(IsUnk0x51ff70(6, 7, 8, 9) ? 10075 : 10067), NULL); // name guessed
    CGameInfo* info = GetGameInfo(); // name guessed
    if (info && page) {
        CTrackList* trackList = theApp.m_unk0xc4; // name guessed
        if (trackList) {
            unsigned int i;
            int id; // name guessed: the menu numbers the tracks 1, 21, 41, ...
            for (i = 0, id = 1; i < trackList->m_entries.size(); i++, id += 20) {
                CTrackListEntry* entry = trackList->m_entries[i]; // name guessed
                if (entry) {
                    MEModelControl* model = new MEModelControl(entry->m_unk0x04, entry->m_unk0x00); // name guessed
                    m_unk0x3c->AddChild(model);
                    CMenuModuleUnk0x18::Item* item = new CMenuModuleUnk0x18::Item(id, entry->m_unk0x38, NameRef(model->GetName()), g_unk0x4eccd8, true, NULL, NULL); // name guessed
                    CMenuModuleUnk0x18::Item* item = new CMenuModuleUnk0x18::Item(
                        id, entry->m_unk0x38, ModelName(model->GetName()), g_unk0x4eccd8, true, NULL, NULL); // name guessed
                    page->AddItem(item);
                }
            }
        }
    }
    g_unk0x522d4c = saved;

    if (m_unk0x30.m_unk0x00) {
        m_unk0x30.m_unk0x00->VTable0x5c(0.003f);
        MEPivotFocusCam* p_control = (MEPivotFocusCam*) m_unk0x30.Get(); // name guessed
        p_control->VTable0x50(CThreeDwords(0.0f, 10.0f, 0.0f), 1);
        p_control = (MEPivotFocusCam*) m_unk0x30.Get(); // name guessed
        p_control->VTable0x58(CThreeDwords(), 1);
        m_unk0x30.m_unk0x00->VTable0x54(0.0f, true);
    }
    m_unk0x18 = new CMenuModuleUnk0x18((undefined4) m_unk0x3c, CameraOf(m_unk0x30), page); // name guessed
    FUN_0041b400();
}

// FUNCTION: GRACHTEN 0x0041e6a0
int CTrackMenu::VTable0x28()
{
    CMenuModule::VTable0x28();
    if (m_unk0x18) {
        CMenuModuleUnk0x18::Item* item = m_unk0x18->m_unk0x30; // name guessed
        if (GetGameInfo() && item && theApp.m_unk0xc4) {
            CTrackListEntry* entry = NULL; // name guessed
            unsigned int i;
            int id; // name guessed: the menu numbers the tracks 1, 21, 41, ...
            for (i = 0, id = 1; i < theApp.m_unk0xc4->m_entries.size(); i++, id += 20) {
                CTrackListEntry* candidate = theApp.m_unk0xc4->m_entries[i]; // name guessed
                if (candidate && item->m_index == id) {
                    entry = candidate;
                    break;
                }
            }
            if (entry) {
                SetState(6);
                return 12;
            }
        }
    }
    return 0;
}

// The track the menu points at, or NULL. name guessed
// FUNCTION: GRACHTEN 0x0041e720
CTrackListEntry* CTrackMenu::GetSelected() // name guessed
{
    if (m_unk0x18) {
        CMenuModuleUnk0x18::Item* item = m_unk0x18->m_unk0x30; // name guessed
        if (GetGameInfo() && item && theApp.m_unk0xc4) {
            unsigned int i;
            int id; // name guessed: the menu numbers the tracks 1, 21, 41, ...
            for (i = 0, id = 1; i < theApp.m_unk0xc4->m_entries.size(); i++, id += 20) {
                CTrackListEntry* candidate = theApp.m_unk0xc4->m_entries[i]; // name guessed
                if (candidate && item->m_index == id) {
                    return candidate;
                }
            }
        }
    }
    return NULL;
}

// FUNCTION: GRACHTEN 0x0041e780
void CTrackMenu::VTable0x2c()
{
    if (m_unk0x30.m_unk0x00) {
        m_unk0x4c = m_unk0x30.m_unk0x00->m_matrix;
    }
    CMenuModule::VTable0x2c();
}
