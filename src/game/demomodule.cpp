#include "demomodule.h"
#include "directorcamera.h"
#include "shuttercontrol.h"
#include "game.h"
#include "gameinfo.h"
#include "grachtenapp.h"
#include "sound.h"
#include "engine/meinput.h"

// This file's copies of constants that several files define the same way.
// What they are for is not known yet.

// GLOBAL: GRACHTEN 0x00520ca4
static MEColor g_unk0x520ca4 = MEColor(0xb1, 0xcd, 0xff);

// GLOBAL: GRACHTEN 0x00520ca0
static MEColor g_unk0x520ca0 = MEColor(0x7d, 0xad, 0xff);

// FUNCTION: GRACHTEN 0x0042ca10
CCreditsModule::CCreditsModule() : m_unk0x6c(NULL)
{
}

// FUNCTION: GRACHTEN 0x0042ca50
CCreditsModule::~CCreditsModule()
{
    if (m_unk0x6c) {
        m_unk0x6c->Release();
        m_unk0x6c = NULL;
    }
}

// The linker folds this one and CHighScoreModule's into a single copy, the
// same jump the vtables of both classes carry.
// FUNCTION: GRACHTEN 0x0042cac0
void CCreditsModule::VTable0x10()
{
    CDemoModule::VTable0x10();
}

void CHighScoreModule::VTable0x10()
{
    CDemoModule::VTable0x10();
}

// FUNCTION: GRACHTEN 0x0042cad0
void CCreditsModule::VTable0x0c()
{
    CDemoModule::VTable0x0c();
    m_unk0x70 = 0;
    m_unk0x74 = 10077;
    CRipplingTextControl* text = new CRipplingTextControl(); // name guessed
    if (m_unk0x6c != text) {
        if (m_unk0x6c) {
            m_unk0x6c->Release();
            m_unk0x6c = NULL;
        }
        m_unk0x6c = text;
        if (text) {
            text->AddRef();
        }
    }
    g_world->AddChild(m_unk0x6c);
    m_unk0x6c->FUN_0044d190("LBLogo.bmp", "LBLogo_alpha.bmp");
    m_unk0x6c->FUN_0044d190("XPLogo.bmp", "XPLogo_alpha.bmp");
}

// name guessed
inline void ShowLine(CRipplingTextControl* p_text, int p_id)
{
    p_text->FUN_0044d010(g_stringTable.GetString(p_id));
}

// Ctrl+Alt+L+I leaves the credits.
// FUNCTION: GRACHTEN 0x0042cbb0
void CCreditsModule::VTable0x20()
{
    if (g_keyboard->IsKeyDown(VK_CONTROL) && g_keyboard->IsKeyDown(VK_MENU) && g_keyboard->IsKeyDown('L') && g_keyboard->IsKeyDown('I')) {
        m_unk0x38 = 20;
        m_unk0x44 = 5;
        return;
    }
    if (m_unk0x6c->IsDone()) {
        m_unk0x74++;
        if (*g_stringTable.GetString(m_unk0x74) == '\0') {
            switch (m_unk0x70) {
            case 0:
                m_unk0x70 = 1;
                m_unk0x74 = 10089;
                break;
            case 1:
                m_unk0x70 = 0;
                m_unk0x74 = 10078;
                break;
            }
        }
        ShowLine(m_unk0x6c, m_unk0x74);
        switch (m_unk0x70) {
        case 0:
            m_unk0x6c->FUN_0044d190("LBLogo.bmp", "LBLogo_alpha.bmp");
            break;
        case 1:
            m_unk0x6c->FUN_0044d190("XPLogo.bmp", "XPLogo_alpha.bmp");
            break;
        }
    }
    CDemoModule::VTable0x20();
}

// FUNCTION: GRACHTEN 0x0042ccc0
CDemoModule::CDemoModule() : m_unk0x60(1), m_unk0x64(0), m_unk0x68(0)
{
}

// FUNCTION: GRACHTEN 0x0042cd10
CDemoModule::~CDemoModule()
{
}

// FUNCTION: GRACHTEN 0x0042cd20
void CDemoModule::VTable0x10()
{
    CGameModule::VTable0x10();
    CAppEntry* p_entry = theApp.FUN_00405cc0(); // name guessed
    if (p_entry != NULL) {
        p_entry = theApp.FUN_00405cc0();
        p_entry->m_unk0x08 = m_unk0x60; // meaning guessed
    }
}

// The demo runs with a director camera instead of the boat's own, and
// with the player's setting at 0x08 of the app entry switched to 2 (kept in
// m_unk0x60 to put back later).
// FUNCTION: GRACHTEN 0x0042cd50
void CDemoModule::VTable0x0c()
{
    CGameModule::VTable0x0c();
    m_unk0x4c->FUN_0044f330(false);
    m_unk0x1c = false;
    m_unk0x19 = false;
    if (m_unk0x3c) {
        m_unk0x3c->VTable0x04();
        if (m_unk0x3c) {
            m_unk0x3c->ReleaseCount();
            m_unk0x3c = NULL;
        }
    }
    CDirectorCamera* camera = new CDirectorCamera(); // name guessed
    if (m_unk0x3c != camera) {
        if (m_unk0x3c) {
            m_unk0x3c->ReleaseCount();
            m_unk0x3c = NULL;
        }
        m_unk0x3c = camera;
        if (camera) {
            camera->AddRef();
        }
    }
    g_world->AddChild(m_unk0x3c);
    if (m_unk0x34) {
        m_unk0x34->VTable0x04();
        if (m_unk0x34) {
            m_unk0x34->Release();
            m_unk0x34 = NULL;
        }
    }
    if (theApp.FUN_00405cc0()) {
        m_unk0x60 = theApp.FUN_00405cc0()->m_unk0x08;
        theApp.FUN_00405cc0()->m_unk0x08 = 2;
    }
    else {
        m_unk0x60 = 1;
    }
    g_game->Update();
    g_game->Update();
}

// FUNCTION: GRACHTEN 0x0042ce80
void CDemoModule::VTable0x20()
{
    switch (m_unk0x44) {
    case 2:
        if (m_unk0x64 > 0) {
            m_unk0x68 += g_game->m_frameTime;
            if (m_unk0x68 > m_unk0x64) {
                m_unk0x4c->FUN_0044f2b0();
                m_unk0x44 = 6;
                return;
            }
        }
        break;
    case 6:
        if (m_unk0x4c->m_mode == 3) {
            m_unk0x38 = 0x1a;
            m_unk0x44 = 5;
            return;
        }
        break;
    }
    CGameModule::VTable0x20();
}

// FUNCTION: GRACHTEN 0x0042cf50
CHighScoreModule::CHighScoreModule() : m_unk0x6c(0), m_unk0x70(0), m_unk0x74(0), m_unk0x78(1000)
{
}

// FUNCTION: GRACHTEN 0x0042cfa0
CHighScoreModule::~CHighScoreModule()
{
}

// FUNCTION: GRACHTEN 0x0042cfb0
void CHighScoreModule::VTable0x0c()
{
    CDemoModule::VTable0x0c();
}


// FUNCTION: GRACHTEN 0x0042cfc0
void CHighScoreModule::VTable0x20()
{
    m_unk0x78 -= g_game->m_frameTime;
    if (m_unk0x78 <= 0) {
        m_unk0x78 = 5000;
        FUN_0042cff0();
    }
    CDemoModule::VTable0x20();
}

// CGameInfo's member at 0x00 has the layout of a vector of entries. name guessed
static inline std::vector<CGameInfoEntry*>& GetEntries(CGameInfo* p_info)
{
    return *(std::vector<CGameInfoEntry*>*) &p_info->m_unk0x00;
}

// FUNCTION: GRACHTEN 0x0042cff0
void CHighScoreModule::FUN_0042cff0()
{
    if (GetGameInfo()) {
        int entryIndex = m_unk0x6c;                                  // name guessed
        CGameInfoEntry* entry = GetEntries(GetGameInfo())[entryIndex]; // name guessed
        undefined4 value = entry->m_unk0x3c[m_unk0x70];               // name guessed
        if (m_unk0x74 == 0) {
            m_unk0x74 = 1;
        }
        else {
            m_unk0x74 = 0;
            m_unk0x70++;
            if (m_unk0x70 >= entry->m_unk0x3c.size()) {
                m_unk0x70 = 0;
                m_unk0x6c++;
                if (m_unk0x6c >= GetEntries(GetGameInfo()).size()) {
                    m_unk0x6c = 0;
                }
            }
        }
        FUN_0042d090(value, m_unk0x74);
    }
}

#pragma auto_inline(off) // a stub: the original's body is too big to inline
// STUB: GRACHTEN 0x0042d090
void CHighScoreModule::FUN_0042d090(undefined4 p_unk, int p_page)
{
    // TODO
}
#pragma auto_inline(on)
