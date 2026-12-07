#include "module.h"
#include "engine/mecontrol.h"
#include "engine/me3dapi.h"
#include "game.h"
#include "grachtenapp.h"
#include "hudstyle.h"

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
