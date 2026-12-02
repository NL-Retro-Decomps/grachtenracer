#include "menu.h"

#include "gameinfo.h"

// GLOBAL: GRACHTEN 0x0051ff74
CTrackList* g_trackList; // name guessed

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

// FUNCTION: GRACHTEN 0x0041e6a0
int CTrackMenu::VTable0x28()
{
    CMenuModule::VTable0x28();
    if (m_unk0x18) {
        CMenuModuleUnk0x18::Item* item = m_unk0x18->m_unk0x30; // name guessed
        if (GetGameInfo() && item && g_trackList) {
            CTrackListEntry* entry = NULL; // name guessed
            unsigned int i;
            int id; // name guessed: the menu numbers the tracks 1, 21, 41, ...
            for (i = 0, id = 1; i < g_trackList->m_entries.size(); i++, id += 20) {
                CTrackListEntry* candidate = g_trackList->m_entries[i]; // name guessed
                if (candidate && item->m_index == id) {
                    entry = candidate;
                    break;
                }
            }
            if (entry) {
                FUN_0041a9e0(6);
                return 12;
            }
        }
    }
    return 0;
}

// FUNCTION: GRACHTEN 0x0041e780
void CTrackMenu::VTable0x2c()
{
    if (m_unk0x30.m_unk0x00) {
        m_unk0x4c = m_unk0x30.m_unk0x00->m_matrix;
    }
    CMenuModule::VTable0x2c();
}
