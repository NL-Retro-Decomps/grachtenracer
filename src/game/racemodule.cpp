#include "racemodule.h"
#include "grachtenapp.h"
#include "unknowns.h"
#include "helptextcontrol.h"

// This file's copies of constants that several files define the same way.
// What they are for is not known yet.

// GLOBAL: GRACHTEN 0x00520a34
static MEColor g_unk0x520a34 = MEColor(0xb1, 0xcd, 0xff);

// GLOBAL: GRACHTEN 0x00520a30
static MEColor g_unk0x520a30 = MEColor(0x7d, 0xad, 0xff);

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

// FUNCTION: GRACHTEN 0x004216e0
CRaceModule::CRaceModule() : m_unk0x70(NULL), m_unk0x74(NULL), m_unk0x78(NULL), m_unk0x7c(NULL), m_unk0x80(NULL)
{
}

// FUNCTION: GRACHTEN 0x00421710
CString CRaceModule::VTable0x18()
{
    return "QuickGame";
}

// FUNCTION: GRACHTEN 0x00421740
undefined4 CRaceModule::VTable0x1c()
{
    return 0x2733;
}

// FUNCTION: GRACHTEN 0x00421770
CRaceModule::~CRaceModule()
{
}

// The module drops its four controls and lets go of the counted object at
// 0x80 after calling its slot 0x04. name guessed
// FUNCTION: GRACHTEN 0x004217f0
void CRaceModule::VTable0x10()
{
    delete m_unk0x74;
    m_unk0x74 = NULL;
    delete m_unk0x70;
    m_unk0x70 = NULL;
    delete m_unk0x78;
    m_unk0x78 = NULL;
    delete m_unk0x7c;
    m_unk0x7c = NULL;
    if (m_unk0x80) {
        m_unk0x80->VTable0x04();
        m_unk0x80.Clear();
    }
    CGameModule::VTable0x10();
}

// Loads the race's four sounds, sets up the game and puts an empty text in
// the middle of the screen. names guessed
// FUNCTION: GRACHTEN 0x00421880
void CRaceModule::VTable0x0c()
{
    m_unk0x70 = g_audioManager->GetStereoSource("Media\\Countdown.wav", NULL, false);
    m_unk0x74 = g_audioManager->GetStereoSource("Media\\Go!.wav", NULL, false);
    m_unk0x78 = g_audioManager->GetStereoSource("Media\\Waypoint.wav", NULL, false);
    m_unk0x7c = g_audioManager->GetStereoSource("Media\\Lap.wav", NULL, false);
    CGameModule::VTable0x0c();

    m_unk0x80 = new METextControl(
        0.5f,
        0.25f,
        0.04f,
        0.05f,
        0.006f,
        g_unk0x520028,
        g_colorWhite,
        "Media\\textures\\Font_Shadow.bmp",
        true,
        true,
        1
    );
    m_unk0x84 = 0;
    g_world->AddChild(m_unk0x80);

    if (theApp.FUN_00405cc0() && !theApp.FUN_00405cc0()->FUN_0040d5f0("PickUp")) {
        m_unk0x88 = true;
    }
    else {
        m_unk0x88 = false;
    }
    m_unk0x89 = false;
    m_unk0x8c = 5;
}
