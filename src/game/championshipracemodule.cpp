#include "racemodule.h"
#include "grachtenapp.h"
#include "menu.h"
#include "textboxcontrol.h"
#include "objectlist.h"
#include "gameinfo.h"
#include "sound.h"
#include "engine/meinput.h"
#include "ingameinfocontrol.h"
#include "library/newxstring.h"
#include <vector>

// This file's copies of constants that several files define the same way.
// What they are for is not known yet.

// GLOBAL: GRACHTEN 0x00520a04
static MEColor g_unk0x520a04 = MEColor(0xb1, 0xcd, 0xff);

// GLOBAL: GRACHTEN 0x00520a00
static MEColor g_unk0x520a00 = MEColor(0x7d, 0xad, 0xff);

// FUNCTION: GRACHTEN 0x0041f140
CChampionshipRaceModule::CChampionshipRaceModule()
{
}

// FUNCTION: GRACHTEN 0x0041f180
CString CChampionshipRaceModule::VTable0x18()
{
    return "ChampGame";
}

// FUNCTION: GRACHTEN 0x0041f1b0
undefined4 CChampionshipRaceModule::VTable0x1c()
{
    return 0x2735;
}

// FUNCTION: GRACHTEN 0x0041f1e0
CChampionshipRaceModule::~CChampionshipRaceModule()
{
}

// The championship's results: state 7 shows them and waits for a key to show
// the standings, state 9 moves on to the shutter. names guessed
// FUNCTION: GRACHTEN 0x0041f1f0
void CChampionshipRaceModule::VTable0x20()
{
    switch (m_unk0x44) {
    case 7:
        m_unk0x34->m_unk0x190 = false;
        if (g_keyboard->IsKeyDown(VK_SPACE) || g_keyboard->IsKeyDown(VK_CONTROL) || g_keyboard->IsKeyDown(VK_RETURN)) {
            if (!m_unk0x64) {
                m_unk0x64 = true;
                CObjectEntry* first = g_objectList.m_block.m_first; // name guessed
                unsigned long count = first ? g_objectList.m_block.m_last - first : 0; // name guessed
                if (count >= 3) {
                    g_objectList.GetEntry(0).m_unk0x0c[7] += 5;
                    g_objectList.GetEntry(1).m_unk0x0c[7] += 3;
                    g_objectList.GetEntry(2).m_unk0x0c[7] += 1;
                }
                ShowStandings();
                m_unk0x44 = 9;
                break;
            }
            m_unk0x64 = true;
        }
        else {
            m_unk0x64 = false;
        }
        ShowResults();
        VTable0x24();
        break;
    case 9:
        m_unk0x34->m_unk0x190 = false;
        if (!g_keyboard->IsKeyDown(VK_SPACE) && !g_keyboard->IsKeyDown(VK_CONTROL)
            && !g_keyboard->IsKeyDown(VK_RETURN)) {
            m_unk0x64 = false;
        }
        else {
            if (!m_unk0x64) {
                m_unk0x64 = true;
                m_unk0x4c->FUN_0044f2b0();
                CTrackList* tracks = theApp.m_unk0xc4; // name guessed
                bool last = false; // name guessed: the championship's last track
                if (tracks) {
                    last = tracks->m_entries.back() == (CTrackListEntry*) theApp.m_unk0xc8[0];
                }
                m_unk0x4c->FUN_0044f330(!last);
                m_unk0x44 = 8;
            }
            m_unk0x64 = true;
        }
        VTable0x24();
        break;
    default:
        CRaceModule::VTable0x20();
        break;
    }
}

// Most points first, with a sort that runs up and down the list. name guessed
static inline void SortByPoints(std::vector<CObjectEntry*>& p_entries)
{
    if (p_entries.end() - p_entries.begin() > 1) {
        CObjectEntry** low = p_entries.begin();   // name guessed
        CObjectEntry** last = p_entries.end() - 1; // name guessed
        CObjectEntry** high = p_entries.end() - 1; // name guessed
        while (low < high) {
            CObjectEntry** swapped = NULL; // name guessed
            CObjectEntry** p;
            for (p = low; p < high; p++) {
                if ((long) p[1]->m_unk0x0c[7] > (long) p[0]->m_unk0x0c[7]) {
                    CObjectEntry* swap = p[0];
                    p[0] = p[1];
                    p[1] = swap;
                    swapped = p;
                }
            }
            high = swapped;
            swapped = last;
            for (p = high; p > low; p--) {
                if ((long) p[0]->m_unk0x0c[7] > (long) p[-1]->m_unk0x0c[7]) {
                    CObjectEntry* swap = p[-1];
                    p[-1] = p[0];
                    p[0] = swap;
                    swapped = p;
                }
            }
            low = swapped;
        }
    }
}

// The room the screen leaves beside a box. name guessed
static inline float RoomBeside(CTextBoxControl* p_box)
{
    return 1.0f - p_box->GetSize().m_x;
}

// The standings box. name guessed
static inline CTextBoxControl* TextBoxOf(CGameModule* p_module)
{
    return p_module->m_unk0x28;
}

// The boats sorted by their points (0x28 of the entry), most first, shown in
// the text box with the player's row in white. names guessed
// 71.51%. As in CRaceModule::ShowResults, the TextBoxOf, RoomBeside and
// SortByPoints sites share VC6's inline budget out so that every call is the
// exe's. Still different: the frame is 4 bytes smaller in our build.
// FUNCTION: GRACHTEN 0x0041f360
void CChampionshipRaceModule::ShowStandings()
{
    FUN_00420b90(true);
    TextBoxOf(this)->SetTitle(std::string(g_stringTable.GetString(0x275d)), true);
    TextBoxOf(this)->AddColumn(0.05f, 0, false);
    TextBoxOf(this)->AddColumn(0.3f, 0, false);
    TextBoxOf(this)->AddColumn(0.05f, 0, false);
    TextBoxOf(this)->AddColumn(0.2f, 1, false);
    TextBoxOf(this)->AddColumn(0.05f, 0, false);

    std::vector<CObjectEntry*> entries; // name guessed
    unsigned long i;
    for (i = 0; i < ((std::vector<CObjectEntry>&) g_objectList.m_unk0x08).size(); i++) {
        entries.push_back(&g_objectList.m_block.m_first[i]);
    }
    SortByPoints(entries);

    for (i = 0; i < ((std::vector<CObjectEntry>&) g_objectList.m_unk0x08).size(); i++) {
        TextBoxOf(this)->AddRow(g_unk0x520a00, g_unk0x520a00, true);
        CString name; // name guessed
        if (entries[i]->m_unk0x00 == 1) {
            if (theApp.FUN_00405cc0()) {
                name.Format("%d. %s", i + 1, (const char*) theApp.FUN_00405cc0()->m_unk0x04);
            }
            TextBoxOf(this)->SetRowColors(i, g_colorWhite, g_colorWhite);
        }
        else {
            name.Format("%d. %s", i + 1, (const char*) ((CGameInfoRecord*) entries[i]->m_unk0x04)->m_unk0x38);
            TextBoxOf(this)->SetRowColors(i, g_unk0x520a00, g_unk0x520a00);
        }
        CString points; // name guessed
        points.Format("%d", entries[i]->m_unk0x0c[7]);
        TextBoxOf(this)->SetCell(1, i, std::string(name));
        TextBoxOf(this)->SetCell(3, i, std::string(points));
    }
    // Both halves take the width, as in CRaceModule::ShowResults. names guessed
    CTextBoxControl* box = TextBoxOf(this);
    float left = RoomBeside(box);
    float top = RoomBeside(box);
    MEVector2 position(left * 0.5f, top * 0.5f); // name guessed
    TextBoxOf(this)->SetPosition(position);
}
