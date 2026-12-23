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

// This file's copies of constants that several files define the same way.
// What they are for is not known yet.

// GLOBAL: GRACHTEN 0x00520ca4
static MEColor g_unk0x520ca4 = MEColor(0xb1, 0xcd, 0xff);

// The high-score module's rows use it too.
// GLOBAL: GRACHTEN 0x00520ca0
MEColor g_unk0x520ca0 = MEColor(0x7d, 0xad, 0xff);

// FUNCTION: GRACHTEN 0x0042ccc0
CDemoModule::CDemoModule() : m_unk0x60(1), m_unk0x64(0), m_unk0x68(0)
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
        p_entry->m_difficulty = m_unk0x60; // meaning guessed
    }
}

// The demo runs with a director camera instead of the boat's own, and
// with the player's setting at 0x08 of the app entry switched to 2 (kept in
// m_unk0x60 to put back later).
// FUNCTION: GRACHTEN 0x0042cd50
void CDemoModule::Open()
{
    CGameModule::Open();
    m_unk0x4c.m_ptr->FUN_0044f330(false);
    m_unk0x1c = false;
    m_unk0x19 = false;
    if (m_unk0x3c.m_ptr) {
        m_unk0x3c.m_ptr->VTable0x04();
        if (m_unk0x3c.m_ptr) {
            m_unk0x3c.m_ptr->ReleaseCount();
            m_unk0x3c.m_ptr = NULL;
        }
    }
    CDirectorCamera* camera = new CDirectorCamera(); // name guessed
    if (m_unk0x3c.m_ptr != camera) {
        if (m_unk0x3c.m_ptr) {
            m_unk0x3c.m_ptr->ReleaseCount();
            m_unk0x3c.m_ptr = NULL;
        }
        m_unk0x3c.m_ptr = camera;
        if (camera) {
            camera->AddRef();
        }
    }
    g_world->AddChild(m_unk0x3c.m_ptr);
    if (m_unk0x34.m_ptr) {
        m_unk0x34.m_ptr->VTable0x04();
        if (m_unk0x34.m_ptr) {
            m_unk0x34.m_ptr->Release();
            m_unk0x34.m_ptr = NULL;
        }
    }
    if (theApp.GetProfile()) {
        m_unk0x60 = theApp.GetProfile()->m_difficulty;
        theApp.GetProfile()->m_difficulty = 2;
    }
    else {
        m_unk0x60 = 1;
    }
    g_game->Update();
    g_game->Update();
}

// FUNCTION: GRACHTEN 0x0042ce80
void CDemoModule::UpdateState()
{
    switch (m_state) {
    case 2:
        if (m_unk0x64 > 0) {
            m_unk0x68 += g_game->m_frameTime;
            if (m_unk0x68 > m_unk0x64) {
                m_unk0x4c.m_ptr->FUN_0044f2b0();
                m_state = 6;
                return;
            }
        }
        break;
    case 6:
        if (m_unk0x4c.m_ptr->m_mode == 3) {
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