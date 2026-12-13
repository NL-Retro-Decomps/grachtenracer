#include "helptextcontrol.h"
#include "hudstyle.h"
#include "sound.h"
#include "textboxcontrol.h"
#include "unknowns.h"

// This file's copies of constants that several files define the same way.
// What they are for is not known yet.

// GLOBAL: GRACHTEN 0x005215d0
static MESize2 g_unk0x5215d0 = MESize2(0.009f, 0.009f);

// GLOBAL: GRACHTEN 0x005215c8
static MESize2 g_unk0x5215c8 = MESize2(0.04f, 0.06f);

// GLOBAL: GRACHTEN 0x005215c4
static MEColor g_unk0x5215c4 = MEColor(0xb1, 0xcd, 0xff);

// GLOBAL: GRACHTEN 0x005215c0
static MEColor g_unk0x5215c0 = MEColor(0x7d, 0xad, 0xff);

// The space between the help text's lines. name guessed
// GLOBAL: GRACHTEN 0x004ed628
static const float g_helpLineSpace = -0.01f;

// Two text boxes in the middle of the screen: the help text p_text from the
// string table as its title, with up to 13 lines from text p_text + 1 split
// at each '#', and under it a box with text 0x2715. names guessed
// 75%: the exe has a 4 bytes smaller frame, loads the line space with fld,
// calls the last string's _Eos and _Tidy out of line (its inline budget ran
// out) and builds both positions in a stack temporary.
// FUNCTION: GRACHTEN 0x00442d70
CHelpTextControl::CHelpTextControl(int p_text)
{
    CTextBoxControl* box = new CTextBoxControl( // name guessed
        "textbox_ii.bmp", "textbox_ii_alpha.bmp", "Media\\textures\\Font_Shadow.bmp", g_unk0x5215c8, g_unk0x5215c8
    );
    if (m_unk0xa0 != box) {
#pragma inline_depth(0)
        ((MERefPtr<MEReferencable>*) &m_unk0xa0)->Clear();
#pragma inline_depth()
        m_unk0xa0.m_ptr = box;
        if (box) {
            box->AddRef();
        }
    }
    m_unk0xa0->m_unk0x124 = g_helpLineSpace;
    m_unk0xa0->m_unk0xcc = (const MEVector2&) g_unk0x5215d0;
    m_unk0xa0->AddColumn(g_unk0x5215c8.m_x * 0.25f, 0, false);
    m_unk0xa0->AddColumn(1.0f - g_unk0x5215d0.m_x * 2.0f - g_unk0x5215c8.m_x, 0, false);
    m_unk0xa0->AddColumn(g_unk0x5215c8.m_x * 0.25f, 0, false);
    for (int i = 0; i < 15; i++) {
        m_unk0xa0->AddRow(g_unk0x5215c0, g_unk0x5215c0, true);
    }
    m_unk0xa0->m_unk0x139 = g_unk0x5215c4;
    m_unk0xa0->m_unk0x13d = g_unk0x5215c4;
    m_unk0xa0->SetTitle(std::string(g_stringTable.GetString(p_text)), false);

    CString text = g_stringTable.GetString(p_text + 1); // name guessed
    int row = 1; // name guessed
    do {
        if (text.IsEmpty()) {
            break;
        }
        int split = text.Find('#'); // name guessed
        if (split != -1) {
            m_unk0xa0->SetCell(1, row, std::string(text.Left(split)));
            text = text.Right(text.GetLength() - split - 1);
        }
        else {
            m_unk0xa0->SetCell(1, row, std::string(text));
            text.Empty();
        }
    } while (row++ < 13);

    box = new CTextBoxControl(
        "textbox_ii.bmp", "textbox_ii_alpha.bmp", "Media\\textures\\Font_Shadow.bmp", g_unk0x5215c8, g_unk0x5215c8
    );
    if (m_unk0xa4 != box) {
        if (m_unk0xa4) {
            m_unk0xa4->ReleaseCount();
            m_unk0xa4.m_ptr = NULL;
        }
        m_unk0xa4.m_ptr = box;
        ((CRefHolder*) &m_unk0xa4)->AddRefHolder();
    }
    m_unk0xa4->m_unk0xcc = (const MEVector2&) g_unk0x5215d0;
    m_unk0xa4->AddColumn(g_unk0x5215c8.m_x * 0.25f, 0, false);
    m_unk0xa4->AddColumn(1.0f - g_unk0x5215d0.m_x * 2.0f - g_unk0x5215c8.m_x, 2, false);
    m_unk0xa4->AddColumn(g_unk0x5215c8.m_x * 0.25f, 0, false);
    m_unk0xa4->AddRow(g_unk0x5215c0, g_unk0x5215c0, true);
    m_unk0xa4->SetCell(1, 0, std::string(g_stringTable.GetString(0x2715)));
    m_unk0xa4->SetHighlight(0);

    float top = (1.0f - m_unk0xa0->GetSize().m_y - m_unk0xa4->GetSize().m_y) * 0.5f; // name guessed
    m_unk0xa0->SetPosition(MEVector2((1.0f - m_unk0xa0->GetSize().m_x) * 0.5f, top));
    m_unk0xa4->SetPosition(MEVector2((1.0f - m_unk0xa4->GetSize().m_x) * 0.5f, top + m_unk0xa0->GetSize().m_y));
}

// FUNCTION: GRACHTEN 0x004433b0
CHelpTextControl::~CHelpTextControl()
{
}

// FUNCTION: GRACHTEN 0x00443450
void CHelpTextControl::VTable0x08()
{
    m_unk0xa0->VTable0x08();
    m_unk0xa4->VTable0x08();
}

// FUNCTION: GRACHTEN 0x00443470
void CHelpTextControl::VTable0x0c()
{
    m_unk0xa0->VTable0x0c();
    m_unk0xa4->VTable0x0c();
}
