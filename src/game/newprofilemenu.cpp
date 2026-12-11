#include "module.h"
#include "engine/mecontrol.h"
#include "engine/me3dapi.h"
#include "game.h"
#include "grachtenapp.h"
#include "hudstyle.h"
#include "textboxcontrol.h"
#include "sound.h"
#include "unknowns.h"

// This file's copies of constants that several files define the same way.
// What they are for is not known yet.

// GLOBAL: GRACHTEN 0x005209f8
static MESize2 g_unk0x5209f8 = MESize2(0.03125f, 0.041666668f);

// GLOBAL: GRACHTEN 0x005209f0
static MESize2 g_unk0x5209f0 = MESize2(0.03125f, 0.041666668f);

// GLOBAL: GRACHTEN 0x005209ec
static MEColor g_unk0x5209ec = MEColor(0xff, 0xff, 0xff);

// GLOBAL: GRACHTEN 0x005209e8
static MEColor g_unk0x5209e8 = MEColor(0xb1, 0xcd, 0xff);

// GLOBAL: GRACHTEN 0x005209e0
static MESize2 g_unk0x5209e0 = MESize2(0.03125f, 0.0625f);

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
CNewProfileMenu::CNewProfileMenu() : m_unk0x24(false)
{
}

// Builds the menu's world: the background, a text box with the title and,
// on top of it, the field the name is typed in, and the shutter. names guessed
// 65.83%: the original keeps `this' in ebx and a zero in edi, calls
// basic_string::assign (0x004172e0) for the title where ours inlines it,
// copies g_lineSpace through the FPU and calls MERefPtr::Clear for the box
// (our explicit Clear there costs more than it gains).
// FUNCTION: GRACHTEN 0x0041c640
void CNewProfileMenu::VTable0x0c()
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
    g_world->AddChild(new MEBackground(g_colorWhite, "Background.bmp"));

    CTextBoxControl* box = new CTextBoxControl( // name guessed
        "textbox.bmp", "textbox_alpha.bmp", "Media\\textures\\Font_Shadow.bmp", g_unk0x5209f8, g_unk0x5209f0
    );
    MERefPtr<CTextBoxControl>& title = m_unk0x18; // name guessed
    title = box;
    title->m_unk0x139 = g_unk0x5209e8;
    title->m_unk0x13d = g_unk0x5209e8;
    title->m_unk0x124 = g_lineSpace;
    title->m_unk0xcc = MEVector2(
        g_border,
        g_border / ((float) (g_unk0x522e6c->m_viewport.bottom - g_unk0x522e6c->m_viewport.top) /
                    (g_unk0x522e6c->m_viewport.right - g_unk0x522e6c->m_viewport.left))
    );
    title->SetTitle(std::string(g_stringTable.GetString(0x27a6)), false);
    title->AddColumn(0.5f, 0, false);
    title->AddRow(g_unk0x5209ec, g_unk0x5209ec, true);
    MEVector2 size = title->GetSize(); // name guessed
    MEVector2 position((1.0f - size.m_x) * 0.5f, (1.0f - size.m_y) * 0.5f); // name guessed
    title->SetPosition(position);
    g_world->AddChild(m_unk0x18);

    CEditControl* edit = new CEditControl( // name guessed
        position.m_x + g_unk0x5209e0.m_x,
        position.m_y + g_unk0x5209e0.m_y,
        g_unk0x5209f8.m_x,
        g_unk0x5209f8.m_y,
        g_editUnk,
        g_unk0x520028,
        g_unk0x5209ec,
        "Media\\textures\\Font_Shadow.bmp",
        true,
        false,
        0,
        15
    );
    if (m_unk0x1c != edit) {
        if (m_unk0x1c) {
            m_unk0x1c->ReleaseCount();
            m_unk0x1c.m_ptr = NULL;
        }
        m_unk0x1c.m_ptr = edit;
        if (edit) {
            edit->AddRef();
        }
    }
    g_world->AddChild(m_unk0x1c);
    m_unk0x20 = new CShutterControl();
    g_world->AddChild(m_unk0x20);
}

// The same code as CStaticCreditsModule::VTable0x10 (0x0042fb00); the linker kept that copy.
void CNewProfileMenu::VTable0x10()
{
    if (g_world) {
        g_world->Release();
        g_world = NULL;
    }
}

// FUNCTION: GRACHTEN 0x0041c9e0
int CNewProfileMenu::UpdateMusic()
{
    CModule::UpdateMusic();
    g_game->Update();
    g_world->VTable0x08();
    g_unk0x522e6c->VTable0x38();
    g_world->VTable0x0c();
    g_unk0x522e6c->VTable0x3c();
    g_unk0x522e6c->VTable0x40();
    if (!m_unk0x24) {
        m_unk0x20->FUN_0044f290();
        m_unk0x24 = true;
    }
    if (m_unk0x1c->m_unk0x114) {
        theApp.FUN_00405d00(m_unk0x1c->m_unk0x10c);
    }
    if (m_unk0x1c->IsClosed()) {
        if (m_unk0x20->m_mode != 2 && m_unk0x20->m_mode != 3) {
            m_unk0x20->FUN_0044f2b0();
        }
        else if (m_unk0x20->m_mode == 3) {
            return m_unk0x1c->m_unk0x114 ? 0x8c : 0x8b;
        }
    }
    return 0;
}
