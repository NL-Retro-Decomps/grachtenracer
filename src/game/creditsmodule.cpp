/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
#include "demomodule.h"
#include "directorcamera.h"
#include "shuttercontrol.h"
#include "game.h"
#include "gameinfo.h"
#include "grachtenapp.h"
#include "sound.h"
#include "screens.h"
#include "engine/meinput.h"

// FUNCTION: GRACHTEN 0x0042ca10
CCreditsModule::CCreditsModule() : m_text(NULL)
{
}

// FUNCTION: GRACHTEN 0x0042ca50
CCreditsModule::~CCreditsModule()
{
    if (m_text) {
        m_text->Release();
        m_text = NULL;
    }
}

// The linker folds this one and CHighScoreModule's into a single copy, the
// same jump the vtables of both classes carry.
// FUNCTION: GRACHTEN 0x0042cac0
void CCreditsModule::Close()
{
    CDemoModule::Close();
}

void CHighScoreModule::Close()
{
    CDemoModule::Close();
}

// FUNCTION: GRACHTEN 0x0042cad0
void CCreditsModule::Open()
{
    CDemoModule::Open();
    m_logo = 0;
    m_line = 10077;
    CRipplingTextControl* text = new CRipplingTextControl(); // name guessed
    if (m_text != text) {
        if (m_text) {
            m_text->Release();
            m_text = NULL;
        }
        m_text = text;
        if (text) {
            text->AddRef();
        }
    }
    g_world->AddChild(m_text);
    m_text->SetLogo("LBLogo.bmp", "LBLogo_alpha.bmp");
    m_text->SetLogo("XPLogo.bmp", "XPLogo_alpha.bmp");
}

// name guessed
inline void ShowLine(CRipplingTextControl* p_text, int p_id)
{
    p_text->SetText(g_stringTable.GetString(p_id));
}

// Ctrl+Alt+L+I leaves the credits.
// FUNCTION: GRACHTEN 0x0042cbb0
void CCreditsModule::UpdateState()
{
    if (g_keyboard->IsKeyDown(VK_CONTROL) && g_keyboard->IsKeyDown(VK_MENU) && g_keyboard->IsKeyDown('L') && g_keyboard->IsKeyDown('I')) {
        m_choice = CHOICE_EASTER_EGGS;
        m_state = 5;
        return;
    }
    if (m_text->IsDone()) {
        m_line++;
        if (*g_stringTable.GetString(m_line) == '\0') {
            switch (m_logo) {
            case 0:
                m_logo = 1;
                m_line = 10089;
                break;
            case 1:
                m_logo = 0;
                m_line = 10078;
                break;
            }
        }
        ShowLine(m_text, m_line);
        switch (m_logo) {
        case 0:
            m_text->SetLogo("LBLogo.bmp", "LBLogo_alpha.bmp");
            break;
        case 1:
            m_text->SetLogo("XPLogo.bmp", "XPLogo_alpha.bmp");
            break;
        }
    }
    CDemoModule::UpdateState();
}
