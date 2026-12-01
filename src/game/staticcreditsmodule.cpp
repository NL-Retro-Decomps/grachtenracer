#include "module.h"
#include "engine/me3dapi.h"
#include "engine/mecontrol.h"
#include "engine/meinput.h"
#include "game.h"

// FUNCTION: GRACHTEN 0x0042f900
CStaticCreditsModule::CStaticCreditsModule() : m_unk0x1c(false)
{
}

// FUNCTION: GRACHTEN 0x0042f9b0
void CStaticCreditsModule::VTable0x0c()
{
    MEWorld* world = new MEWorld(); // name guessed
    if (g_world != world) {
        if (g_world) {
            g_world->Release();
        }
        g_world = world;
        if (world) {
            world->AddRef();
        }
    }
    g_world->AddChild(new MEBackground(g_colorWhite, "Credits.bmp"));
    m_unk0x18 = new CShutterControl();
    g_world->AddChild(m_unk0x18);
}

// FUNCTION: GRACHTEN 0x0042fb00
void CStaticCreditsModule::VTable0x10()
{
    if (g_world) {
        g_world->Release();
        g_world = NULL;
    }
}

// FUNCTION: GRACHTEN 0x0042fb30
int CStaticCreditsModule::UpdateMusic()
{
    CModule::UpdateMusic();
    g_game->FUN_00481610();
    g_world->VTable0x08();
    g_unk0x522e6c->VTable0x38();
    g_unk0x522e6c->VTable0x20(g_colorBlack);
    g_world->VTable0x0c();
    g_unk0x522e6c->VTable0x3c();
    g_unk0x522e6c->VTable0x40();
    MEReadInput();
    if (!m_unk0x1c) {
        m_unk0x18->FUN_0044f290();
        m_unk0x1c = true;
    }
    if (g_keyboard->m_unk0x30[VK_CONTROL] && g_keyboard->m_unk0x30[VK_MENU] && g_keyboard->m_unk0x30['L'] && g_keyboard->m_unk0x30['B']) {
        return 21;
    }
    if (g_keyboard->IsKeyDown(VK_ESCAPE) && m_unk0x18->m_mode != 2 && m_unk0x18->m_mode != 3) {
        m_unk0x18->FUN_0044f2b0();
    }
    return m_unk0x18->m_mode == 3 ? 22 : 0;
}
