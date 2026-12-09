#include "racemodule.h"
#include "hudstyle.h"
#include "grachtenapp.h"
#include "unknowns.h"
#include "helptextcontrol.h"
#include "textboxcontrol.h"
#include "shuttercontrol.h"
#include "engine/meinput.h"

// This file's copies of the text sizes and colours. names guessed

// GLOBAL: GRACHTEN 0x00520a20
static MESize2 g_textSizeSmall = MESize2(0.03f, 0.05f);

// GLOBAL: GRACHTEN 0x00520a18
static MESize2 g_textSizeLarge = MESize2(0.04f, 0.06f);

// GLOBAL: GRACHTEN 0x00520a14
static MEColor g_textColor = MEColor(0x7d, 0xad, 0xff);

// GLOBAL: GRACHTEN 0x00520a10
static MEColor g_textColorLight = MEColor(0xb1, 0xcd, 0xff);

// STUB: GRACHTEN 0x0041f860
CGameModule::CGameModule()
{
    // TODO
}

// FUNCTION: GRACHTEN 0x0041f940
CString CGameModule::VTable0x18()
{
    return "SightGame";
}

// FUNCTION: GRACHTEN 0x0041f970
undefined4 CGameModule::VTable0x1c()
{
    return 0x2731;
}

// STUB: GRACHTEN 0x0041f9a0
CGameModule::~CGameModule()
{
    // TODO
}

// STUB: GRACHTEN 0x0041faf0
void CGameModule::VTable0x10()
{
    // TODO
}

// STUB: GRACHTEN 0x0041fbf0
void CGameModule::VTable0x0c()
{
    // TODO
}

// Moves the text box's highlight with the arrow keys and takes the selection
// with space or return; nothing in the exe calls it. names guessed
// FUNCTION: GRACHTEN 0x00420920
void CGameModule::FUN_00420920()
{
    if (g_unk0x5226d4 && g_keyboard) {
        if (g_keyboard->IsKeyDown(VK_UP)) {
            m_unk0x30->SetHighlight(0);
        }
        if (g_keyboard->IsKeyDown(VK_DOWN)) {
            m_unk0x30->SetHighlight(1);
        }
        if (g_keyboard->IsKeyDown(VK_SPACE) || g_keyboard->IsKeyDown(VK_RETURN)) {
            if (m_unk0x30->m_unk0x14c == 0) {
                m_unk0x4c->FUN_0044f2b0();
                m_unk0x4c->FUN_0044f330(false);
                m_unk0x44 = 4;
            }
            FUN_00421300(false);
        }
    }
}

// Shows the module's help text, once the module has a name, and notes in the
// profile that it has been seen; or takes it away again. The sound is muted
// while it is shown. names guessed
// 76.75%: the original passes the name on through the pointer the call
// returns and keeps its frame registers for the inner block; ours addresses
// the temporary on the stack and sets up a zero register at the start.
// FUNCTION: GRACHTEN 0x00421160
void CGameModule::ShowHelp(bool p_show)
{
    if (p_show) {
        if (!VTable0x18().IsEmpty()) {
            if (theApp.FUN_00405cc0()) {
                const CString& name = VTable0x18(); // name guessed
                CAppEntry* entry = theApp.FUN_00405cc0(); // name guessed
                if (!entry->FUN_0040d5f0(name)) {
                    entry->m_list.push_back(name);
                }
            }
            CHelpTextControl* help = new CHelpTextControl(VTable0x1c()); // name guessed
            if (m_unk0x24 != help) {
                if (m_unk0x24) {
                    m_unk0x24->ReleaseCount();
                    m_unk0x24 = NULL;
                }
                m_unk0x24 = help;
                ((CRefHolder*) &m_unk0x24)->AddRefHolder();
            }
            g_world->AddChild(m_unk0x24);
            if (g_audioManager) {
                g_audioManager->SetMute(true);
            }
            m_unk0x18 = true;
            m_unk0x1a = true;
            return;
        }
    }
    if (m_unk0x24) {
        m_unk0x24->VTable0x04();
        if (m_unk0x24) {
            m_unk0x24->Release();
            m_unk0x24 = NULL;
        }
    }
    if (g_audioManager) {
        g_audioManager->SetMute(false);
    }
    m_unk0x18 = false;
    m_unk0x1a = false;
}

#pragma auto_inline(off) // a stub: FUN_00420920's call must stay out of line
// STUB: GRACHTEN 0x00421300
void CGameModule::FUN_00421300(bool p_unk) // name guessed
{
    // TODO
}
#pragma auto_inline(on)
