#include "module.h"
#include "engine/mecontrol.h"
#include "engine/me3dapi.h"
#include "game.h"
#include "grachtenapp.h"
#include "hudstyle.h"
#include "textboxcontrol.h"
#include "sound.h"
#include "unknowns.h"

// The two text sizes, row and title colours, and the inset of the name field.

// GLOBAL: GRACHTEN 0x005209f8
static MESize2 g_unk0x5209f8 = MESize2(0.03125f, 0.041666668f);

// GLOBAL: GRACHTEN 0x005209f0
static MESize2 g_unk0x5209f0 = MESize2(0.03125f, 0.041666668f);

// GLOBAL: GRACHTEN 0x005209ec
static MEColor g_unk0x5209ec = MEColor(0xff, 0xff, 0xff);

// GLOBAL: GRACHTEN 0x005209e8
static MEColor g_unk0x5209e8 = MEColor(0xb1, 0xcd, 0xff);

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
CNewProfileMenu::CNewProfileMenu() : m_unk0x24(false)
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
    return p_menu->m_unk0x18;
}

// name guessed
static inline void SetLineSpace(CTextBoxControl* p_box, float p_space)
{
    p_box->m_unk0x124 = p_space;
}

// Size the border in viewport coordinates. name guessed
static inline void SetBoxBorder(CTextBoxControl* p_box, const RECT& p_viewport)
{
    MEVector2 border;
    border.m_y = g_border / ((float) (p_viewport.bottom - p_viewport.top) / (p_viewport.right - p_viewport.left));
    border.m_x = g_border;
    p_box->m_unk0xcc = border;
}

// name guessed
static inline void PlaceBox(CTextBoxControl* p_box, const MEVector2& p_position)
{
    p_box->m_unk0xb0 = true;
    p_box->m_position = p_position;
}

// Builds the menu's world: the background, a text box with the title and,
// on top of it, the field the name is typed in, and the shutter. names guessed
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
    MenuWorld()->AddChild(new MEBackground(g_colorWhite, "Background.bmp"));

    CTextBoxControl* box = new CTextBoxControl( // name guessed
        "textbox.bmp", "textbox_alpha.bmp", "Media\\textures\\Font_Shadow.bmp", g_unk0x5209f8, g_unk0x5209f0
    );
    MERefPtr<CTextBoxControl>& title = m_unk0x18; // name guessed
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
    colors->m_unk0x139 = g_unk0x5209e8;
    colors->m_unk0x13d = g_unk0x5209e8;
    SetLineSpace(TitleBox(this), g_lineSpace);
    SetBoxBorder(TitleBox(this), g_unk0x522e6c->m_viewport);
    TitleBox(this)->SetTitle(std::string(g_stringTable.GetString(0x27a6)), false);
    TitleBox(this)->AddColumn(0.5f, 0, false);
    TitleBox(this)->AddRow(g_unk0x5209ec, g_unk0x5209ec, true);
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
    MenuWorld()->AddChild(m_unk0x1c);
    m_unk0x20 = new CShutterControl();
    MenuWorld()->AddChild(m_unk0x20);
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
