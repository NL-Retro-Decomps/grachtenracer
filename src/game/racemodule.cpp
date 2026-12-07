#include "racemodule.h"
#include "grachtenapp.h"
#include "menu.h"
#include "unknowns.h"
#include "helptextcontrol.h"

// This file's copies of constants that several files define the same way.
// What they are for is not known yet.

// GLOBAL: GRACHTEN 0x00520a34
static MEColor g_unk0x520a34 = MEColor(0xb1, 0xcd, 0xff);

// GLOBAL: GRACHTEN 0x00520a30
static MEColor g_unk0x520a30 = MEColor(0x7d, 0xad, 0xff);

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

// Sets the middle text and the value that goes with it. name guessed
// FUNCTION: GRACHTEN 0x00421ce0
void CRaceModule::SetText(const CString& p_text, undefined4 p_value) // name guessed
{
    if (m_unk0x80) {
        ((METextControl*) ((CMenuControlHolder&) m_unk0x80).Get())->SetText(p_text);
        m_unk0x84 = p_value;
    }
}
