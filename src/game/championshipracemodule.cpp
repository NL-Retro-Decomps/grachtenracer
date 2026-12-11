#include "racemodule.h"
#include "grachtenapp.h"
#include "textboxcontrol.h"
#include "objectlist.h"
#include "gameinfo.h"
#include "sound.h"
#include <string>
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

// The boats sorted by their points (0x28 of the entry), most first, with a
// sort that runs up and down the list, shown in the text box with the
// player's row in white. 49.2%: the original calls basic_string's assign
// (0x004172e0) for the title and the vector's insert(it, x) for each
// push_back; our build inlines the first and calls insert(it, n, x).
// names guessed
// FUNCTION: GRACHTEN 0x0041f360
void CChampionshipRaceModule::ShowStandings()
{
    FUN_00420b90(true);
    m_unk0x28->SetTitle(std::string(g_stringTable.GetString(0x275d)), true);
    m_unk0x28->AddColumn(0.05f, 0, false);
    m_unk0x28->AddColumn(0.3f, 0, false);
    m_unk0x28->AddColumn(0.05f, 0, false);
    m_unk0x28->AddColumn(0.2f, 1, false);
    m_unk0x28->AddColumn(0.05f, 0, false);

    std::vector<CObjectEntry*> entries; // name guessed
    unsigned long i;
    for (i = 0; i < ((std::vector<CObjectEntry>&) g_objectList.m_unk0x08).size(); i++) {
        entries.push_back(&g_objectList.m_block.m_first[i]);
    }
    if (entries.end() - entries.begin() > 1) {
        CObjectEntry** low = entries.begin();   // name guessed
        CObjectEntry** last = entries.end() - 1; // name guessed
        CObjectEntry** high = last;              // name guessed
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

    for (i = 0; i < ((std::vector<CObjectEntry>&) g_objectList.m_unk0x08).size(); i++) {
        m_unk0x28->AddRow(g_unk0x520a00, g_unk0x520a00, true);
        CString name; // name guessed
        if (entries[i]->m_unk0x00 == 1) {
            if (theApp.FUN_00405cc0()) {
                name.Format("%d. %s", i + 1, (const char*) theApp.FUN_00405cc0()->m_unk0x04);
            }
            m_unk0x28->SetRowColors(i, g_colorWhite, g_colorWhite);
        }
        else {
            name.Format("%d. %s", i + 1, (const char*) ((CGameInfoRecord*) entries[i]->m_unk0x04)->m_unk0x38);
            m_unk0x28->SetRowColors(i, g_unk0x520a00, g_unk0x520a00);
        }
        CString points; // name guessed
        points.Format("%d", entries[i]->m_unk0x0c[7]);
        m_unk0x28->SetCell(1, i, std::string(name));
        m_unk0x28->SetCell(3, i, std::string(points));
    }
    // Both halves take the width, as in CRaceModule::ShowResults. names guessed
    CTextBoxControl* box = m_unk0x28;
    float left = 1.0f - box->GetSize().m_x;
    float top = 1.0f - box->GetSize().m_x;
    m_unk0x28->SetPosition(MEVector2(left * 0.5f, top * 0.5f));
}
