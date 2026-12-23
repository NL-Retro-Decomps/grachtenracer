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
void CCreditsModule::UpdateState()
{
    if (g_keyboard->IsKeyDown(VK_CONTROL) && g_keyboard->IsKeyDown(VK_MENU) && g_keyboard->IsKeyDown('L') && g_keyboard->IsKeyDown('I')) {
        m_choice = CHOICE_EASTER_EGGS;
        m_state = 5;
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
    CDemoModule::UpdateState();
}
