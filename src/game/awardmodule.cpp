#include "awardmodule.h"
#include "hudstyle.h"
#include "gameinfo.h"
#include "grachtenapp.h"
#include "sound.h"
#include "textboxcontrol.h"
#include "unknowns.h"
#include "engine/me3dapi.h"
#include <string>
#include <vector>

// This file's copies of constants that several files define the same way.
// What they are for is not known yet.

// GLOBAL: GRACHTEN 0x00520cb8
static MESize2 g_unk0x520cb8 = MESize2(0.03f, 0.05f);

// GLOBAL: GRACHTEN 0x00520cb0
static MESize2 g_unk0x520cb0 = MESize2(0.04f, 0.06f);

// GLOBAL: GRACHTEN 0x00520cac
static MEColor g_unk0x520cac = MEColor(0x7d, 0xad, 0xff);

// GLOBAL: GRACHTEN 0x00520ca8
static MEColor g_unk0x520ca8 = MEColor(0xb1, 0xcd, 0xff);

// The space between the result box's lines. name guessed
// GLOBAL: GRACHTEN 0x004ed0d4
static const float g_lineSpace = -0.003f;

// name guessed
// GLOBAL: GRACHTEN 0x004ed0d8
static const float g_border = 0.00625f;

// FUNCTION: GRACHTEN 0x0042dbf0
CAwardModule::CAwardModule()
    : m_unk0x20(150.0f), m_unk0x24(1.5707964f), m_unk0x28(0), m_unk0x5c(0), m_unk0x64(NULL), m_unk0x70(false)
{
}

// FUNCTION: GRACHTEN 0x0042dc70
CString CAwardModule::VTable0x18()
{
    return "Award";
}

// FUNCTION: GRACHTEN 0x0042dca0
undefined4 CAwardModule::VTable0x1c()
{
    return 0x2737;
}

// STUB: GRACHTEN 0x0042ddd0
void CAwardModule::VTable0x0c()
{
    // TODO
}

// FUNCTION: GRACHTEN 0x0042e840
void CAwardModule::VTable0x10()
{
    if (m_unk0x74) {
        m_unk0x74->VTable0x04();
        m_unk0x74.Clear();
    }
    if (m_unk0x78) {
        m_unk0x78->VTable0x04();
        m_unk0x78.Clear();
    }
    delete g_objectList.m_unk0x00;
    g_objectList.m_unk0x00 = NULL;
    g_objectList.m_unk0x00 = m_unk0x64;
}

// The boats sorted by their points (0x28 of the entry), most first, with the
// same sort as CChampionshipRaceModule::ShowStandings: the first three with
// their name and points, and for each row a line of text that says whether
// the player won, and whether that was the last championship. Under it a
// box with one line. names guessed
// 57.6%: the exe runs out of VC6's inline budget sooner. It calls
// basic_string's _Tidy for every temporary and its assign (0x004172e0) for
// the title, the names and the last line, and the second box's Release
// (0x00404530); our build inlines those. Its g_lineSpace goes through the
// FPU, as in CGameModule::FUN_00420b90. Its push_back insert is the one the
// linker folded under CCanalBoundsNode*'s name.
// FUNCTION: GRACHTEN 0x0042ee00
void CAwardModule::ShowResults()
{
    CTextBoxControl* box = new CTextBoxControl( // name guessed
        "textbox_ii.bmp", "textbox_ii_alpha.bmp", "Media\\textures\\Font_Shadow.bmp", g_unk0x520cb8, g_unk0x520cb0
    );
#pragma inline_depth(0)
    if (m_unk0x74.m_ptr != box) {
        ((MERefPtr<MEReferencable>*) &m_unk0x74)->Clear();
        m_unk0x74.m_ptr = box;
        ((CRefHolder*) &m_unk0x74)->AddRefHolder();
    }
#pragma inline_depth()
    m_unk0x74->m_unk0x139 = g_unk0x520ca8;
    m_unk0x74->m_unk0x13d = g_unk0x520ca8;
    m_unk0x74->m_unk0x124 = g_lineSpace;
    MEVector2 border( // name guessed
        g_border,
        g_border / ((float) (g_unk0x522e6c->m_viewport.bottom - g_unk0x522e6c->m_viewport.top) /
                    (g_unk0x522e6c->m_viewport.right - g_unk0x522e6c->m_viewport.left))
    );
    m_unk0x74->m_unk0xcc = border;
    m_unk0x74->SetTitle(std::string(g_stringTable.GetString(0x2776)), false);
    m_unk0x74->AddColumn(0.01f, 0, false);
    m_unk0x74->AddColumn(0.18f, 0, false);
    m_unk0x74->AddColumn(0.02f, 0, false);
    m_unk0x74->AddColumn(0.035f, 1, false);
    m_unk0x74->AddColumn(0.005f, 0, false);
    m_unk0x74->AddColumn(0.1f, 0, false);
    m_unk0x74->AddColumn(0.02f, 0, false);
    m_unk0x74->AddColumn(0.57f, 2, false);
    m_unk0x74->AddColumn(0.01f, 0, false);
    m_unk0x74->AddRow(g_unk0x520cac, g_unk0x520cac, true);
    m_unk0x74->AddRow(g_unk0x520cac, g_unk0x520cac, true);
    m_unk0x74->AddRow(g_unk0x520cac, g_unk0x520cac, true);
    m_unk0x74->AddRow(g_unk0x520cac, g_unk0x520cac, true);

    std::vector<CObjectEntry*> entries; // name guessed
    unsigned long i;
    for (i = 0; i < ((std::vector<CObjectEntry>&) g_objectList.m_unk0x08).size(); i++) {
        // The exe calls this insert here, out of line.
        CObjectEntry** end = entries.end();
#pragma inline_depth(0)
        entries.insert(end, &g_objectList.m_block.m_first[i]);
#pragma inline_depth()
    }
    if (entries.end() - entries.begin() > 1) {
        CObjectEntry** low = entries.begin();   // name guessed
        CObjectEntry** last = entries.end() - 1; // name guessed
        CObjectEntry** high = entries.end() - 1; // name guessed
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

    bool won = false; // name guessed: the player has the most points, maybe shared
    for (i = 0; i < entries.size(); i++) {
        if (entries[i]->m_unk0x00 == 1 && entries[i]->m_unk0x0c[7] == entries[0]->m_unk0x0c[7]) {
            won = true;
        }
    }
    int text; // name guessed: the first of the four lines
    if (won) {
        unsigned long championship = (unsigned long) theApp.m_unk0xc4; // name guessed
        std::vector<CGameInfoStrings*>& championships = // name guessed
            *(std::vector<CGameInfoStrings*>*) &GetGameInfo()->m_unk0x00;
        text = GetGameInfo()->FindValue(championship) == championships.size() - 1 ? 0x278e : 0x2778;
    }
    else {
        text = 0x2783;
    }

    int row; // name guessed
    for (row = 0; row < 4; row++) {
        if (row < 3) {
            CString name; // name guessed
            if (entries[row]->m_unk0x00 == 1) {
                if (theApp.FUN_00405cc0()) {
                    name.Format("%d. %s", row + 1, (const char*) theApp.FUN_00405cc0()->m_unk0x04);
                }
            }
            else {
                name.Format("%d. %s", row + 1, (const char*) ((CGameInfoRecord*) entries[row]->m_unk0x04)->m_unk0x38);
            }
            CString points; // name guessed
            points.Format("%d", entries[row]->m_unk0x0c[7]);
            m_unk0x74->SetCell(1, row, std::string(name));
            m_unk0x74->SetCell(3, row, std::string(points));
            m_unk0x74->SetCell(5, row, std::string(g_stringTable.GetString(0x2777)));
        }
        m_unk0x74->SetCell(7, row, std::string(g_stringTable.GetString(text + row)));
    }
    m_unk0x74->FUN_00450070();
    m_unk0x74->SetPosition(MEVector2(
        (1.0f - m_unk0x74->GetSize().m_x) * 0.5f,
        1.0f - m_unk0x74->GetSize().m_y - g_unk0x520cb8.m_y * 0.5f
    ));
    m_unk0x74->m_unk0x19 = false;
    g_world->AddChild(m_unk0x74);

    m_unk0x78 = new CTextBoxControl(
        "textbox_ii.bmp", "textbox_ii_alpha.bmp", "Media\\textures\\Font_Shadow.bmp", g_unk0x520cb8, g_unk0x520cb8
    );
    m_unk0x78->m_unk0xcc = MEVector2(
        g_border,
        g_border / ((float) (g_unk0x522e6c->m_viewport.bottom - g_unk0x522e6c->m_viewport.top) /
                    (g_unk0x522e6c->m_viewport.right - g_unk0x522e6c->m_viewport.left))
    );
    m_unk0x78->AddColumn(g_unk0x520cb8.m_x, 0, false);
    m_unk0x78->AddColumn(0.5f, 2, true);
    m_unk0x78->AddColumn(g_unk0x520cb8.m_x, 0, false);
    m_unk0x78->AddRow(g_unk0x520cac, g_unk0x520cac, true);
    m_unk0x78->SetCell(1, 0, std::string(g_stringTable.GetString(0x2715)));
    m_unk0x78->SetHighlight(0);
    m_unk0x78->SetPosition(
        MEVector2((1.0f - m_unk0x78->GetSize().m_x) * 0.5f, 0.05f)
    );
    m_unk0x78->m_unk0x19 = false;
    g_world->AddChild(m_unk0x78);
}
