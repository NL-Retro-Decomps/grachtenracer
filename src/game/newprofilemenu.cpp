/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
#include "module.h"
#include "engine/mecontrol.h"
#include "engine/me3dapi.h"
#include "game.h"
#include "grachtenapp.h"
#include "hudstyle.h"
#include "textboxcontrol.h"
#include "sound.h"
#include "unknowns.h"
#include "screens.h"

// The two text sizes, row and title colours, and the inset of the name field.

// GLOBAL: GRACHTEN 0x005209f8
static MESize2 g_profileTextSize = MESize2(0.03125f, 0.041666668f);

// GLOBAL: GRACHTEN 0x005209f0
static MESize2 g_profileTitleSize = MESize2(0.03125f, 0.041666668f);

// GLOBAL: GRACHTEN 0x005209ec
static MEColor g_profileRowColor = MEColor(0xff, 0xff, 0xff);

// GLOBAL: GRACHTEN 0x005209e8
static MEColor g_profileTitleColor = MEColor(0xb1, 0xcd, 0xff);

// GLOBAL: GRACHTEN 0x005209e0
static MESize2 g_editOffset = MESize2(0.03125f, 0.0625f); // name guessed

// GLOBAL: GRACHTEN 0x004ecc64
static const float g_lineSpace = 0.004166667f; // name guessed

// GLOBAL: GRACHTEN 0x004ecc68
static const float g_editUnk = 0.003125f; // name guessed

// GLOBAL: GRACHTEN 0x004ecc6c
static const float g_border = 0.009375f; // name guessed

// The normalized copy of this vector, returned by value. It sits between the
// ctype facet initializer at 0x0041c440 and this file's own global
// initializers at 0x0041c4b0, so this is the file the original kept it in;
// the menu code builds a direction with it (0x0041b2fe). name guessed
// FUNCTION: GRACHTEN 0x0041c460
MEVector3 MEVector3::GetNormalized() const // name guessed
{
    float scale = 1.0f / Length();
    return MEVector3(m_x * scale, m_y * scale, m_z * scale);
}

// FUNCTION: GRACHTEN 0x0041c550
CNewProfileMenu::CNewProfileMenu() : m_shutterRaised(false)
{
}

// name guessed
static inline MEWorld* MenuWorld()
{
    return g_world;
}

// name guessed
static inline const MERefPtr<CTextBoxControl>& TitleBox(CNewProfileMenu* p_menu)
{
    return p_menu->m_titleBox;
}

// name guessed
static inline void SetLineSpace(CTextBoxControl* p_box, float p_space)
{
    p_box->m_lineSpace = p_space;
}

// Size the border in viewport coordinates. name guessed
static inline void SetBoxBorder(CTextBoxControl* p_box, const RECT& p_viewport)
{
    MEVector2 border;
    border.m_y = g_border / ((float) (p_viewport.bottom - p_viewport.top) / (p_viewport.right - p_viewport.left));
    border.m_x = g_border;
    p_box->m_border = border;
}

// name guessed
static inline void PlaceBox(CTextBoxControl* p_box, const MEVector2& p_position)
{
    p_box->m_changed = true;
    p_box->m_position = p_position;
}

// Builds the menu's world: the background, a text box with the title and,
// on top of it, the field the name is typed in, and the shutter. names guessed
// FUNCTION: GRACHTEN 0x0041c640
void CNewProfileMenu::Open()
{
    MEWorld* world = new MEWorld(); // name guessed
    if (g_world != world) {
#pragma inline_depth(0)
        ((MERefPtr<MEReferencable>*) &g_world)->Clear();
#pragma inline_depth()
        g_world = world;
        if (world) {
            world->AddRef();
        }
    }
    MenuWorld()->AddChild(new MEBackground(g_colorWhite, "Background.bmp"));

    CTextBoxControl* box = new CTextBoxControl( // name guessed
        "textbox.bmp", "textbox_alpha.bmp", "Media\\textures\\Font_Shadow.bmp", g_profileTextSize, g_profileTitleSize
    );
    MERefPtr<CTextBoxControl>& title = m_titleBox;
    if (title != box) {
#pragma inline_depth(0)
        title.Clear();
#pragma inline_depth()
        title.m_ptr = box;
        if (box) {
            box->AddRef();
        }
    }
    CTextBoxControl* colors = title; // name guessed
    colors->m_titleTopColor = g_profileTitleColor;
    colors->m_titleBottomColor = g_profileTitleColor;
    SetLineSpace(TitleBox(this), g_lineSpace);
    SetBoxBorder(TitleBox(this), g_3dAPI->m_viewport);
    TitleBox(this)->SetTitle(std::string(g_stringTable.GetString(0x27a6)), false);
    TitleBox(this)->AddColumn(0.5f, 0, false);
    TitleBox(this)->AddRow(g_profileRowColor, g_profileRowColor, true);
    MEVector2 size = TitleBox(this)->GetSize(); // name guessed
    float top = (1.0f - size.m_y) * 0.5f; // name guessed
    float left = (1.0f - size.m_x) * 0.5f; // name guessed
    MEVector2 position(left, top); // name guessed
    PlaceBox(TitleBox(this), position);
    MenuWorld()->AddChild(TitleBox(this));

    // VC6 folds the zeroes away and loads the box coordinates before the inset.
    CEditControl* edit = new CEditControl( // name guessed
        (left + 0.0f) + g_editOffset.m_x,
        (top + 0.0f) + g_editOffset.m_y,
        g_profileTextSize.m_x,
        g_profileTextSize.m_y,
        g_editUnk,
        "",
        g_profileRowColor,
        "Media\\textures\\Font_Shadow.bmp",
        true,
        false,
        0,
        15
    );
    if (m_edit != edit) {
        if (m_edit) {
            m_edit->ReleaseCount();
            m_edit.m_ptr = NULL;
        }
        m_edit.m_ptr = edit;
        if (edit) {
            edit->AddRef();
        }
    }
    MenuWorld()->AddChild(m_edit);
    m_shutter = new CShutterControl();
    MenuWorld()->AddChild(m_shutter);
}

// The same code as CStaticCreditsModule::Close (0x0042fb00); the linker kept that copy.
void CNewProfileMenu::Close()
{
    if (g_world) {
        g_world->Release();
        g_world = NULL;
    }
}

// FUNCTION: GRACHTEN 0x0041c9e0
int CNewProfileMenu::Update()
{
    CModule::Update();
    g_game->Update();
    g_world->Update();
    g_3dAPI->BeginScene();
    g_world->Draw();
    g_3dAPI->EndScene();
    g_3dAPI->Flip();
    if (!m_shutterRaised) {
        m_shutter->Raise();
        m_shutterRaised = true;
    }
    if (m_edit->m_accepted) {
        theApp.SelectProfile(m_edit->m_editText);
    }
    if (m_edit->IsClosed()) {
        if (m_shutter->m_mode != 2 && m_shutter->m_mode != 3) {
            m_shutter->Lower();
        }
        else if (m_shutter->m_mode == 3) {
            return m_edit->m_accepted ? CHOICE_NEW_PROFILE_DONE : CHOICE_NEW_PROFILE_BACK;
        }
    }
    return 0;
}
