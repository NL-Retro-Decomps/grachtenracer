#include "racemodule.h"
#include "grachtenapp.h"
#include "menu.h"
#include "unknowns.h"
#include "helptextcontrol.h"
#include "textboxcontrol.h"
#include "objectlist.h"
#include "gameinfo.h"
#include "directorcamera.h"
#include "sound.h"
#include <string>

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

// At the end of a race: a director camera that keeps the old camera's
// target, a text box with seven columns and one row per boat, filled by
// ShowResults. The camera goes in and out through the out-of-line
// ReleaseCount (0x00404530) and AddRefHolder (0x00403f20). names guessed
// 42.82%: the original keeps the target in ebp, `this' in esi and 0 in ebx,
// and calls basic_string's _Tidy (0x00409a80) and assign (0x004172e0) for
// the title where our build inlines them.
// FUNCTION: GRACHTEN 0x00422790
void CRaceModule::ShowResultsBox()
{
    MEControl* target = m_unk0x3c->m_unk0xa0; // name guessed
    if (m_unk0x3c) {
        m_unk0x3c->VTable0x04();
        if (m_unk0x3c) {
            m_unk0x3c->ReleaseCount();
            m_unk0x3c = NULL;
            ((CRefHolder*) &m_unk0x3c)->AddRefHolder();
        }
    }
    MECameraControl* camera = new CDirectorCamera(); // name guessed
    if (m_unk0x3c != camera) {
        if (m_unk0x3c) {
            m_unk0x3c->ReleaseCount();
            m_unk0x3c = NULL;
        }
        m_unk0x3c = camera;
        ((CRefHolder*) &m_unk0x3c)->AddRefHolder();
    }
    g_world->AddChild(m_unk0x3c);
    m_unk0x3c->VTable0x44(target);

    FUN_00420b90(true);
    m_unk0x28->SetTitle(std::string(g_stringTable.GetString(0x275c)), false);
    m_unk0x28->AddColumn(0.05f, 0, false);
    m_unk0x28->AddColumn(0.3f, 0, false);
    m_unk0x28->AddColumn(0.05f, 0, false);
    m_unk0x28->AddColumn(0.04f, 1, false);
    m_unk0x28->AddColumn(0.04f, 1, false);
    m_unk0x28->AddColumn(0.035f, 1, false);
    m_unk0x28->AddColumn(0.05f, 0, false);
    for (unsigned long i = 0; i < ((std::vector<CObjectEntry>&) g_objectList.m_unk0x08).size(); i++) {
        m_unk0x28->AddRow(g_colorGreen, g_colorCyan, true);
    }
    ShowResults();
}

// Splits a time in seconds into minutes, seconds and hundredths; it sits
// with the pick-ups' code. names guessed
void SplitTime(float p_time, int& p_minutes, int& p_seconds, int& p_hundredths); // 0x00464e20

// One line per boat in the object list: the place and the name in column 1
// (the player's own profile name, in white), the time in columns 3 to 5.
// Then the box goes in the middle of the screen. names guessed
// 55.47%: the original calls basic_string::assign (0x004172e0) for the first
// cell's text and inlines it for the other three; our build does the
// reverse, and the frame differs from there on.
// FUNCTION: GRACHTEN 0x00422980
void CRaceModule::ShowResults()
{
    for (unsigned long i = 0; i < ((std::vector<CObjectEntry>&) g_objectList.m_unk0x08).size(); i++) {
        CString name; // name guessed
        if (g_objectList.m_block.m_first[i].m_unk0x00 == 1) {
            if (theApp.FUN_00405cc0()) {
                name.Format("%d. %s", i + 1, (const char*) theApp.FUN_00405cc0()->m_unk0x04);
            }
            m_unk0x28->SetRowColors(i, g_colorWhite, g_colorWhite);
        }
        else {
            name.Format("%d. %s", i + 1, (const char*) ((CGameInfoRecord*) g_objectList.m_block.m_first[i].m_unk0x04)->m_unk0x38);
            m_unk0x28->SetRowColors(i, g_unk0x520a30, g_unk0x520a30);
        }
        CString minutesText;    // name guessed
        CString secondsText;    // name guessed
        CString hundredthsText; // name guessed
        int minutes, seconds, hundredths; // name guessed
        SplitTime(*(float*) &g_objectList.m_block.m_first[i].m_unk0x0c[6], minutes, seconds, hundredths);
        minutesText.Format("%d:", minutes);
        secondsText.Format("%02d:", seconds);
        hundredthsText.Format("%02d", hundredths);
        m_unk0x28->SetCell(1, i, std::string(name));
        m_unk0x28->SetCell(3, i, std::string(minutesText));
        m_unk0x28->SetCell(4, i, std::string(secondsText));
        m_unk0x28->SetCell(5, i, std::string(hundredthsText));
    }
    // Both halves take the width; the original does too. names guessed
    CTextBoxControl* box = m_unk0x28;
    float left = 1.0f - box->GetSize().m_x;
    float top = 1.0f - box->GetSize().m_x;
    m_unk0x28->SetPosition(MEVector2(left * 0.5f, top * 0.5f));
}
