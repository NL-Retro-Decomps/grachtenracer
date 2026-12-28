/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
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
#include "pointsort.h"
#include "boxlayout.h"

// The title and row colours of the standings. Several files have the same two.

// GLOBAL: GRACHTEN 0x00520a04
static MEColor g_standingsTitleColor = MEColor(0xb1, 0xcd, 0xff);

// GLOBAL: GRACHTEN 0x00520a00
static MEColor g_standingsRowColor = MEColor(0x7d, 0xad, 0xff);

// FUNCTION: GRACHTEN 0x0041f140
CChampionshipRaceModule::CChampionshipRaceModule()
{
}

// FUNCTION: GRACHTEN 0x0041f180
CString CChampionshipRaceModule::GetName()
{
    return "ChampGame";
}

// FUNCTION: GRACHTEN 0x0041f1b0
undefined4 CChampionshipRaceModule::GetHelpTextId()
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
void CChampionshipRaceModule::UpdateState()
{
    switch (m_state) {
    case 7:
        m_info->m_shown = false;
        if (g_keyboard->IsKeyDown(VK_SPACE) || g_keyboard->IsKeyDown(VK_CONTROL) || g_keyboard->IsKeyDown(VK_RETURN)) {
            if (!m_keyWasDown) {
                m_keyWasDown = true;
                CObjectEntry* first = g_objectList.m_block.m_first; // name guessed
                unsigned long count = first ? g_objectList.m_block.m_last - first : 0; // name guessed
                if (count >= 3) {
                    g_objectList.GetEntry(0).m_raceWords[7] += 5;
                    g_objectList.GetEntry(1).m_raceWords[7] += 3;
                    g_objectList.GetEntry(2).m_raceWords[7] += 1;
                }
                ShowStandings();
                m_state = 9;
                break;
            }
            m_keyWasDown = true;
        }
        else {
            m_keyWasDown = false;
        }
        ShowResults();
        UpdateRace();
        break;
    case 9:
        m_info->m_shown = false;
        if (!g_keyboard->IsKeyDown(VK_SPACE) && !g_keyboard->IsKeyDown(VK_CONTROL)
            && !g_keyboard->IsKeyDown(VK_RETURN)) {
            m_keyWasDown = false;
        }
        else {
            if (!m_keyWasDown) {
                m_keyWasDown = true;
                m_shutter->Lower();
                CChampionshipInfo* tracks = theApp.m_championship; // name guessed
                bool last = false; // name guessed: the championship's last track
                if (tracks) {
                    last = tracks->GetTracks().back() == theApp.m_track;
                }
                m_shutter->ShowTexts(!last);
                m_state = 8;
            }
            m_keyWasDown = true;
        }
        UpdateRace();
        break;
    default:
        CRaceModule::UpdateState();
        break;
    }
}

// The standings box. name guessed
static inline CTextBoxControl* TextBoxOf(CGameModule* p_module)
{
    return p_module->m_resultsBox;
}

// The boats sorted by their points (0x28 of the entry), most first, shown in
// the text box with the player's row in white. names guessed
// FUNCTION: GRACHTEN 0x0041f360
void CChampionshipRaceModule::ShowStandings()
{
    MakeResultsBox(true);
    TextBoxOf(this)->SetTitle(std::string(g_stringTable.GetString(0x275d)), true);
    TextBoxOf(this)->AddColumn(0.05f, 0, false);
    TextBoxOf(this)->AddColumn(0.3f, 0, false);
    TextBoxOf(this)->AddColumn(0.05f, 0, false);
    TextBoxOf(this)->AddColumn(0.2f, 1, false);
    TextBoxOf(this)->AddColumn(0.05f, 0, false);

    std::vector<CObjectEntry*> entries; // name guessed
    unsigned long i;
    for (i = 0; i < g_objectList.GetEntryCount(); i++) {
        entries.push_back(&g_objectList.m_block.m_first[i]);
    }
    SortByPoints(entries.begin(), entries.end());

    for (i = 0; i < g_objectList.GetEntryCount(); i++) {
        TextBoxOf(this)->AddRow(g_standingsRowColor, g_standingsRowColor, true);
        CString name; // name guessed
        if (entries[i]->m_kind == 1) {
            if (theApp.GetProfile()) {
                name.Format("%d. %s", i + 1, (const char*) theApp.GetProfile()->m_name);
            }
            TextBoxOf(this)->SetRowColors(i, g_colorWhite, g_colorWhite);
        }
        else {
            name.Format("%d. %s", i + 1, (const char*) entries[i]->m_character->m_name);
            TextBoxOf(this)->SetRowColors(i, g_standingsRowColor, g_standingsRowColor);
        }
        CString points; // name guessed
        points.Format("%d", entries[i]->m_raceWords[7]);
        TextBoxOf(this)->SetCell(1, i, std::string(name));
        TextBoxOf(this)->SetCell(3, i, std::string(points));
    }
    // Both halves take the width, as in CRaceModule::ShowResults. names guessed
    CTextBoxControl* box = TextBoxOf(this);
    CenterResults(TextBoxOf(this), RoomBeside(box), RoomBeside(box));
}
