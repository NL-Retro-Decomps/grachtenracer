/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
#include "helptextcontrol.h"
#include "hudstyle.h"
#include "sound.h"
#include "textboxcontrol.h"

// The border, text size, title colour and row colour of the two boxes.

// GLOBAL: GRACHTEN 0x005215d0
static MEVector2 g_helpBorder = MEVector2(0.009f, 0.009f); // name guessed

// GLOBAL: GRACHTEN 0x005215c8
static MESize2 g_helpTextSize = MESize2(0.04f, 0.06f); // name guessed

// GLOBAL: GRACHTEN 0x005215c4
static MEColor g_helpTitleColor = MEColor(0xb1, 0xcd, 0xff); // name guessed

// GLOBAL: GRACHTEN 0x005215c0
static MEColor g_helpRowColor = MEColor(0x7d, 0xad, 0xff); // name guessed

// The space between the help text's lines. name guessed
// GLOBAL: GRACHTEN 0x004ed628
static const float g_helpLineSpace = -0.01f;

// name guessed
static inline void SetLineSpace(CTextBoxControl* p_box, float p_space)
{
    p_box->m_lineSpace = p_space;
}

// name guessed
static inline const MERefPtr<CTextBoxControl>& HelpBox(CHelpTextControl* p_help)
{
    return p_help->m_textBox;
}

// name guessed
static inline const MERefPtr<CTextBoxControl>& LowerBox(CHelpTextControl* p_help)
{
    return p_help->m_hintBox;
}

// names guessed
static inline void CenterBox(const MERefPtr<CTextBoxControl>& p_box, float p_room, float p_top)
{
    MEVector2 position;
    position.m_x = p_room * 0.5f;
    position.m_y = p_top;
    CTextBoxControl* box = p_box.m_ptr;
    box->m_changed = true;
    box->m_position = position;
}

// Two text boxes in the middle of the screen: the help text p_text from the
// string table as its title, with up to 13 lines from text p_text + 1 split
// at each '#', and under it a box with text 0x2715. names guessed
// FUNCTION: GRACHTEN 0x00442d70
CHelpTextControl::CHelpTextControl(int p_text)
{
    CTextBoxControl* box = new CTextBoxControl( // name guessed
        "textbox_ii.bmp", "textbox_ii_alpha.bmp", "Media\\textures\\Font_Shadow.bmp", g_helpTextSize, g_helpTextSize
    );
    if (m_textBox != box) {
#pragma inline_depth(0)
        m_textBox.Clear();
#pragma inline_depth()
        m_textBox.m_ptr = box;
        if (box) {
            box->AddRef();
        }
    }
    SetLineSpace(m_textBox, g_helpLineSpace);
    m_textBox->m_border = g_helpBorder;
    m_textBox->AddColumn(g_helpTextSize.m_x * 0.25f, 0, false);
    m_textBox->AddColumn(1.0f - g_helpBorder.m_x * 2.0f - g_helpTextSize.m_x, 0, false);
    m_textBox->AddColumn(g_helpTextSize.m_x * 0.25f, 0, false);
    for (int i = 0; i < 15; i++) {
        m_textBox->AddRow(g_helpRowColor, g_helpRowColor, true);
    }
    CTextBoxControl* title = m_textBox;
    title->m_titleTopColor = g_helpTitleColor;
    title->m_titleBottomColor = g_helpTitleColor;
    m_textBox->SetTitle(std::string(g_stringTable.GetString(p_text)), false);

    CString text = g_stringTable.GetString(p_text + 1); // name guessed
    // The first and last of the fifteen rows are left blank.
    const int firstRow = 1; // name guessed
    for (int row = firstRow; row - firstRow < 13 && !text.IsEmpty(); ++row) {
        int split = text.Find('#'); // name guessed
        if (split != -1) {
            m_textBox->SetCell(1, row, std::string(text.Left(split)));
            text = text.Right(text.GetLength() - split - 1);
        }
        else {
            m_textBox->SetCell(1, row, std::string(text));
            text.Empty();
        }
    }

    box = new CTextBoxControl(
        "textbox_ii.bmp", "textbox_ii_alpha.bmp", "Media\\textures\\Font_Shadow.bmp", g_helpTextSize, g_helpTextSize
    );
    if (m_hintBox.m_ptr != box) {
        if (m_hintBox.m_ptr) {
            m_hintBox.m_ptr->ReleaseCount();
            m_hintBox.m_ptr = NULL;
        }
        m_hintBox.m_ptr = box;
#pragma inline_depth(0)
        m_hintBox.AddRefHolder();
#pragma inline_depth()
    }
    m_hintBox->m_border = g_helpBorder;
    m_hintBox->AddColumn(g_helpTextSize.m_x * 0.25f, 0, false);
    m_hintBox->AddColumn(1.0f - g_helpBorder.m_x * 2.0f - g_helpTextSize.m_x, 2, false);
    m_hintBox->AddColumn(g_helpTextSize.m_x * 0.25f, 0, false);
    m_hintBox->AddRow(g_helpRowColor, g_helpRowColor, true);
    LowerBox(this)->SetCell(1, 0, std::string(g_stringTable.GetString(0x2715)));
    LowerBox(this)->SetHighlight(0);

    float top = ((1.0f - HelpBox(this)->GetSize().m_y - LowerBox(this)->GetSize().m_y) * 0.5f); // name guessed
    CenterBox(HelpBox(this), 1.0f - HelpBox(this)->GetSize().m_x, top);
    CenterBox(LowerBox(this), (1.0f - LowerBox(this)->GetSize().m_x), top + HelpBox(this)->GetSize().m_y);
}

// FUNCTION: GRACHTEN 0x004433b0
CHelpTextControl::~CHelpTextControl()
{
}

// FUNCTION: GRACHTEN 0x00443450
void CHelpTextControl::Update()
{
    m_textBox->Update();
    m_hintBox->Update();
}

// FUNCTION: GRACHTEN 0x00443470
void CHelpTextControl::Draw()
{
    m_textBox->Draw();
    m_hintBox->Draw();
}

// METextControl's distance, which the exe folds this with.
float CHelpTextControl::GetDrawDepth()
{
    return -10999.0f;
}
