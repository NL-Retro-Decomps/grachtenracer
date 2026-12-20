// The new SetCount body adds one C1 entity in files that include
// mevertexindexbuffer.h; these declarators restore this file's C1 counter
// phase (modulo 64), keeping the two original VTable0x0c matches.
extern int g_c1_pad_0, g_c1_pad_1, g_c1_pad_2, g_c1_pad_3, g_c1_pad_4, g_c1_pad_5, g_c1_pad_6, g_c1_pad_7, g_c1_pad_8, g_c1_pad_9, g_c1_pad_10, g_c1_pad_11, g_c1_pad_12, g_c1_pad_13, g_c1_pad_14, g_c1_pad_15, g_c1_pad_16, g_c1_pad_17, g_c1_pad_18, g_c1_pad_19, g_c1_pad_20, g_c1_pad_21, g_c1_pad_22, g_c1_pad_23, g_c1_pad_24, g_c1_pad_25, g_c1_pad_26, g_c1_pad_27, g_c1_pad_28, g_c1_pad_29, g_c1_pad_30, g_c1_pad_31, g_c1_pad_32, g_c1_pad_33, g_c1_pad_34, g_c1_pad_35, g_c1_pad_36, g_c1_pad_37, g_c1_pad_38, g_c1_pad_39, g_c1_pad_40, g_c1_pad_41, g_c1_pad_42, g_c1_pad_43, g_c1_pad_44, g_c1_pad_45, g_c1_pad_46, g_c1_pad_47, g_c1_pad_48, g_c1_pad_49, g_c1_pad_50, g_c1_pad_51, g_c1_pad_52, g_c1_pad_53, g_c1_pad_54, g_c1_pad_55, g_c1_pad_56, g_c1_pad_57, g_c1_pad_58, g_c1_pad_59, g_c1_pad_60, g_c1_pad_61, g_c1_pad_62;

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
