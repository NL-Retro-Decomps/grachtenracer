/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
#include "demomodule.h"
#include "directorcamera.h"
#include "ingameinfocontrol.h"
#include "shuttercontrol.h"
#include "game.h"
#include "gameinfo.h"
#include "grachtenapp.h"
#include "sound.h"
#include "screens.h"
#include "engine/meinput.h"

// The title and row colours of the high scores. Several files have the same two.

// GLOBAL: GRACHTEN 0x00520ca4
static MEColor g_highScoreTitleColor = MEColor(0xb1, 0xcd, 0xff);

// The high-score module's rows use it too.
// GLOBAL: GRACHTEN 0x00520ca0
MEColor g_highScoreRowColor = MEColor(0x7d, 0xad, 0xff);

// FUNCTION: GRACHTEN 0x0042ccc0
CDemoModule::CDemoModule() : m_savedDifficulty(1), m_duration(0), m_elapsed(0)
{
}

// FUNCTION: GRACHTEN 0x0042cd10
CDemoModule::~CDemoModule()
{
}

// FUNCTION: GRACHTEN 0x0042cd20
void CDemoModule::Close()
{
    CGameModule::Close();
    CProfile* p_entry = theApp.GetProfile(); // name guessed
    if (p_entry != NULL) {
        p_entry = theApp.GetProfile();
        p_entry->m_difficulty = m_savedDifficulty; // meaning guessed
    }
}

// The demo runs with a director camera instead of the boat's own, and
// with the player's setting at 0x08 of the app entry switched to 2 (kept in
// m_savedDifficulty to put back later).
// FUNCTION: GRACHTEN 0x0042cd50
void CDemoModule::Open()
{
    CGameModule::Open();
    m_shutter.m_ptr->ShowTexts(false);
    m_asksToQuit = false;
    m_canPause = false;
    if (m_camera.m_ptr) {
        m_camera.m_ptr->Kill();
        if (m_camera.m_ptr) {
            m_camera.m_ptr->ReleaseCount();
            m_camera.m_ptr = NULL;
        }
    }
    CDirectorCamera* camera = new CDirectorCamera(); // name guessed
    if (m_camera.m_ptr != camera) {
        if (m_camera.m_ptr) {
            m_camera.m_ptr->ReleaseCount();
            m_camera.m_ptr = NULL;
        }
        m_camera.m_ptr = camera;
        if (camera) {
            camera->AddRef();
        }
    }
    g_world->AddChild(m_camera.m_ptr);
    if (m_info.m_ptr) {
        m_info.m_ptr->Kill();
        if (m_info.m_ptr) {
            m_info.m_ptr->Release();
            m_info.m_ptr = NULL;
        }
    }
    if (theApp.GetProfile()) {
        m_savedDifficulty = theApp.GetProfile()->m_difficulty;
        theApp.GetProfile()->m_difficulty = 2;
    }
    else {
        m_savedDifficulty = 1;
    }
    g_game->Update();
    g_game->Update();
}

// FUNCTION: GRACHTEN 0x0042ce80
void CDemoModule::UpdateState()
{
    switch (m_state) {
    case 2:
        if (m_duration > 0) {
            m_elapsed += g_game->m_frameTime;
            if (m_elapsed > m_duration) {
                m_shutter.m_ptr->Lower();
                m_state = 6;
                return;
            }
        }
        break;
    case 6:
        if (m_shutter.m_ptr->m_mode == 3) {
            m_choice = CHOICE_NEXT_DEMO;
            m_state = 5;
            return;
        }
        break;
    }
    CGameModule::UpdateState();
}

// CGameModule's title and string ID are undone: the exe's table has
// CModule's two here again.
CString CDemoModule::GetName()
{
    return "";
}

undefined4 CDemoModule::GetHelpTextId()
{
    return 0;
}