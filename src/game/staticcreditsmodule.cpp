/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
#include "module.h"
#include "engine/me3dapi.h"
#include "engine/mecontrol.h"
#include "engine/meinput.h"
#include "game.h"
#include "screens.h"

// FUNCTION: GRACHTEN 0x0042f900
CStaticCreditsModule::CStaticCreditsModule() : m_shutterRaised(false)
{
}

// FUNCTION: GRACHTEN 0x0042f9b0
void CStaticCreditsModule::Open()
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
    m_shutter = new CShutterControl();
    g_world->AddChild(m_shutter);
}

// FUNCTION: GRACHTEN 0x0042fb00
void CStaticCreditsModule::Close()
{
    if (g_world) {
        g_world->Release();
        g_world = NULL;
    }
}

// FUNCTION: GRACHTEN 0x0042fb30
int CStaticCreditsModule::Update()
{
    CModule::Update();
    g_game->Update();
    g_world->Update();
    g_3dAPI->BeginScene();
    g_3dAPI->Clear(g_colorBlack);
    g_world->Draw();
    g_3dAPI->EndScene();
    g_3dAPI->Flip();
    MEReadInput();
    if (!m_shutterRaised) {
        m_shutter->Raise();
        m_shutterRaised = true;
    }
    if (g_keyboard->m_keysHeld[VK_CONTROL] && g_keyboard->m_keysHeld[VK_MENU] && g_keyboard->m_keysHeld['L'] && g_keyboard->m_keysHeld['B']) {
        return CHOICE_MOVING_CREDITS;
    }
    if (g_keyboard->IsKeyDown(VK_ESCAPE) && m_shutter->m_mode != 2 && m_shutter->m_mode != 3) {
        m_shutter->Lower();
    }
    return m_shutter->m_mode == 3 ? CHOICE_CREDITS_DONE : 0;
}
