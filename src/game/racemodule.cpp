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
#include "shuttercontrol.h"
#include "ingameinfocontrol.h"
#include "engine/meinput.h"
#include "boatcontrol.h"
#include "waterarea.h"
#include "aicontroller.h"
#include "library/newxstring.h"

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

// Set while the pause keys are down, so holding them pauses only once.
// name guessed
// GLOBAL: GRACHTEN 0x00520a38
static bool g_pauseKeyHeld;

// The race's state: 1 waits for the shutter to close and shows the track
// name, 6 counts down from 3 with a beep a second and starts the boats, 7
// shows the results until a key is pressed, 8 waits for the shutter to open.
// The rest are the game module's. The middle text then counts down its
// own time. 94.8%: the original calls VTable0x24 through the vtable, our
// build directly (see racemodule.h). names guessed
// FUNCTION: GRACHTEN 0x00421a40
void CRaceModule::VTable0x20()
{
    float time = min(0.5f, g_game->m_frameTime * 0.001f); // name guessed
    switch (m_unk0x44) {
    case 1:
        if (m_unk0x18) {
            TogglePause();
        }
        if (m_unk0x4c.m_ptr->m_mode == 1) {
            m_unk0x4c.m_ptr->FUN_0044f330(false);
            if (theApp.m_unk0xc8[0]) {
                SetText(((CGameInfoRecord*) theApp.m_unk0xc8[0])->m_unk0x38, 3.5f);
            }
            m_unk0x68 = 1.0f;
            m_unk0x6c = 4;
            m_unk0x44 = 6;
        }
        break;
    case 6:
        if ((g_keyboard->IsKeyDown('P') || g_keyboard->IsKeyDown(VK_PAUSE) || g_keyboard->IsKeyDown(VK_TAB))
            && !g_pauseKeyHeld) {
            TogglePause();
            g_pauseKeyHeld = true;
        }
        else {
            g_pauseKeyHeld =
                g_keyboard->IsKeyDown('P') || g_keyboard->IsKeyDown(VK_PAUSE) || g_keyboard->IsKeyDown(VK_TAB);
        }
        m_unk0x68 -= time;
        if (m_unk0x68 <= 0.0f) {
            m_unk0x68 += 1.0f;
            if (--m_unk0x6c == 0) {
                m_unk0x74->VTable0x24();
                m_unk0x74->VTable0x2c();
                m_unk0x74->VTable0x1c(false);
            }
            else {
                m_unk0x70->VTable0x24();
                m_unk0x70->VTable0x2c();
                m_unk0x70->VTable0x1c(false);
            }
            if (m_unk0x34.m_ptr) {
                m_unk0x34.m_ptr->SetCountdown(m_unk0x6c);
            }
        }
        if (m_unk0x6c == 0) {
            if (m_unk0x34.m_ptr) {
                m_unk0x34.m_ptr->m_unk0x190 = true;
            }
            g_objectList.SwitchOnBoats();
            m_unk0x44 = 2;
        }
        break;
    case 7:
        if (m_unk0x34.m_ptr) {
            m_unk0x34.m_ptr->m_unk0x190 = false;
        }
        if (g_keyboard->IsKeyDown(VK_SPACE) || g_keyboard->IsKeyDown(VK_CONTROL) || g_keyboard->IsKeyDown(VK_RETURN)) {
            if (!m_unk0x64) {
                m_unk0x4c.m_ptr->FUN_0044f2b0();
                m_unk0x4c.m_ptr->FUN_0044f330(false);
                m_unk0x44 = 8;
            }
            m_unk0x64 = true;
        }
        else {
            m_unk0x64 = false;
        }
        ShowResults();
        VTable0x24();
        break;
    case 8:
        if (m_unk0x4c.m_ptr->m_mode == 3) {
            m_unk0x38 = 0x10;
            m_unk0x44 = 5;
        }
        break;
    default:
        CGameModule::VTable0x20();
        break;
    }
    if (m_unk0x84 >= 0.0f && !m_unk0x18) {
        m_unk0x84 -= time;
        m_unk0x80->m_unk0x19 = true;
    }
    else {
        m_unk0x80->m_unk0x19 = false;
    }
}

// Sets the middle text and the value that goes with it. name guessed
// FUNCTION: GRACHTEN 0x00421ce0
void CRaceModule::SetText(const CString& p_text, float p_value) // name guessed
{
    if (m_unk0x80) {
        ((METextControl*) ((CMenuControlHolder&) m_unk0x80).Get())->SetText(p_text);
        m_unk0x84 = p_value;
    }
}

// Once a frame: shows which power-up the player picked up (once, until the
// "PickUp" setting is noted), counts the boats' times, moves them past their
// waypoints and laps, keeps the player's lap records and ends the race after
// the last lap, and then sorts the entries into the race order. The entries'
// dwords at 0x0c: the lap, the lap time, the last lap's, the best lap's,
// the next waypoint, two running times, the points and where the boat was.
// 50.6%: the original calls the vector constructor (0x00413490) for the
// boat's position, the vector's insert(it, x) for the setting, and copies
// the entries in its two swaps partly through MERefPtr's operator= and
// CObjectEntry::operator=, where our build inlines or calls them the other
// way. names guessed
// FUNCTION: GRACHTEN 0x00421d50
void CRaceModule::VTable0x24()
{
    if (g_objectList.m_unk0x04->m_waypoints.size() < 2) {
        return;
    }
    long frameTime = g_game->m_frameTime; // name guessed
    float time = frameTime * 0.001f; // name guessed
    CObjectEntry* player = g_objectList.FindActive(); // name guessed
    if (player && player->m_unk0x08 && m_unk0x88) {
        CBoatControl* boat = (CBoatControl*) player->m_unk0x08; // name guessed
        if (boat->m_unk0xd0 && (!m_unk0x89 || m_unk0x8c != boat->m_unk0xd0->m_unk0x08)) {
            m_unk0x8c = boat->m_unk0xd0->m_unk0x08;
            {
                CString setting("PickUp"); // name guessed
                CAppEntry* profile = theApp.FUN_00405cc0(); // name guessed
                if (!profile->FUN_0040d5f0(setting)) {
                    profile->m_list.push_back(setting);
                }
            }
            switch (m_unk0x8c) {
            case 0:
                SetText(g_stringTable.GetString(0x2743), 3.0f);
                break;
            case 1:
                SetText(g_stringTable.GetString(0x2744), 3.0f);
                break;
            case 2:
                SetText(g_stringTable.GetString(0x2745), 3.0f);
                break;
            case 3:
                SetText(g_stringTable.GetString(0x2746), 3.0f);
                break;
            case 4:
                SetText(g_stringTable.GetString(0x2747), 3.0f);
                break;
            }
        }
        m_unk0x89 = ((CBoatControl*) player->m_unk0x08)->m_unk0xd0 != NULL;
    }

    unsigned long i;
    for (i = 0; i < ((std::vector<CObjectEntry>&) g_objectList.m_unk0x08).size(); i++) {
        if ((long) g_objectList.m_block.m_first[i].m_unk0x0c[0] >= g_objectList.m_unk0x04->m_unk0x04) {
            continue;
        }
        *(float*) &g_objectList.m_block.m_first[i].m_unk0x0c[1] += time;
        *(float*) &g_objectList.m_block.m_first[i].m_unk0x0c[5] += time;
        *(float*) &g_objectList.m_block.m_first[i].m_unk0x0c[6] += time;
        long waypoint = g_objectList.m_block.m_first[i].m_unk0x0c[4]; // name guessed
        MEVector2 from(*(float*) &g_objectList.m_block.m_first[i].m_unk0x0c[8], *(float*) &g_objectList.m_block.m_first[i].m_unk0x0c[9]); // name guessed
        MEVector3 position = ((MEControl*) g_objectList.m_block.m_first[i].m_unk0x08)->m_matrix.GetPosition(); // name guessed
        *(MEVector2*) &g_objectList.m_block.m_first[i].m_unk0x0c[8] = MEVector2(position.m_x, position.m_z);
        MEVector2 to(*(float*) &g_objectList.m_block.m_first[i].m_unk0x0c[8], *(float*) &g_objectList.m_block.m_first[i].m_unk0x0c[9]); // name guessed
        if (!g_objectList.m_unk0x04->m_waypoints[waypoint]->Crosses(from, to)) {
            continue;
        }
        if (waypoint == (long) g_objectList.m_unk0x04->m_waypoints.size() - 1) {
            g_objectList.m_block.m_first[i].m_unk0x0c[0]++;
            g_objectList.m_block.m_first[i].m_unk0x0c[4] = 0;
            if (*(float*) &g_objectList.m_block.m_first[i].m_unk0x0c[1] < *(float*) &g_objectList.m_block.m_first[i].m_unk0x0c[3]) {
                g_objectList.m_block.m_first[i].m_unk0x0c[3] = g_objectList.m_block.m_first[i].m_unk0x0c[1];
            }
            g_objectList.m_block.m_first[i].m_unk0x0c[2] = g_objectList.m_block.m_first[i].m_unk0x0c[1];
            g_objectList.m_block.m_first[i].m_unk0x0c[1] = 0;
            if (&g_objectList.m_block.m_first[i] != player) {
                continue;
            }
            if (theApp.FUN_00405cc0()->m_unk0x0e && (long) player->m_unk0x0c[0] != g_objectList.m_unk0x04->m_unk0x04) {
                CString text; // name guessed
                text.Format("%s %d", g_stringTable.GetString(0x2719), player->m_unk0x0c[0] + 1);
                SetText(text, 2.0f);
            }
            CInGameInfoControl* info = m_unk0x34.m_ptr; // name guessed
            if (info) {
                info->m_unk0x1a4 = ((CHighScoreTable&) theApp.m_unk0xe4).FUN_0040bd70((void*) theApp.m_unk0xc8[0], *(float*) &player->m_unk0x0c[2]);
                info->m_unk0x1a8 = 5.0f;
            }
            m_unk0x7c->VTable0x1c(false);
            ((CHighScoreTable&) theApp.m_unk0xe4).FUN_0040bdd0((void*) theApp.m_unk0xc8[0], *(float*) &player->m_unk0x0c[2], theApp.FUN_00405cc0()->m_unk0x04);
            if ((long) player->m_unk0x0c[0] == g_objectList.m_unk0x04->m_unk0x04) {
                FUN_00422da0((MEControl*) player->m_unk0x08);
                ((CHighScoreTable&) theApp.m_unk0xe4).FUN_0040bfe0((void*) theApp.m_unk0xc8[0], *(float*) &player->m_unk0x0c[6], theApp.FUN_00405cc0()->m_unk0x04);
                ShowResultsBox();
                m_unk0x44 = 7;
            }
        }
        else {
            g_objectList.m_block.m_first[i].m_unk0x0c[4]++;
            if (&g_objectList.m_block.m_first[i] == player) {
                m_unk0x78->VTable0x1c(false);
            }
        }
    }

    // Sorted into the race order, up and down the list.
    if (g_objectList.m_unk0x04 && g_objectList.m_block.m_last - g_objectList.m_block.m_first > 1) {
        CObjectEntry* low = g_objectList.m_block.m_first;       // name guessed
        CObjectEntry* last = g_objectList.m_block.m_last - 1;   // name guessed
        CObjectEntry* high = g_objectList.m_block.m_last - 1;   // name guessed
        while (low < high) {
            CObjectEntry* swapped = NULL; // name guessed
            CObjectEntry* p;
            for (p = low; p < high; p++) {
                if (SortItemLess((CSortItem*) (p + 1), (CSortItem*) p)) {
                    std::swap(p[0], p[1]);
                    swapped = p;
                }
            }
            high = swapped;
            swapped = last;
            for (p = high; p > low; p--) {
                if (SortItemLess((CSortItem*) p, (CSortItem*) (p - 1))) {
                    std::swap(p[-1], p[0]);
                    swapped = p;
                }
            }
            low = swapped;
        }
    }
    // The original ends with a call to CGameModule's empty slot 0x24; see
    // racemodule.h for why our CGameModule has none.
}

// The results box. name guessed
static inline CTextBoxControl* TextBoxOf(CGameModule* p_module)
{
    return p_module->m_unk0x28;
}

// name guessed
static inline MEControl* CameraOf(CGameModule* p_module)
{
    return p_module->m_unk0x3c;
}

// Takes p_camera into p_ref through the out-of-line ReleaseCount (0x00404530)
// and AddRefHolder (0x00403f20). names guessed
static inline void SetCamera(MECameraControl*& p_ref, MECameraControl* p_camera)
{
    if (p_ref != p_camera) {
        if (p_ref) {
            p_ref->ReleaseCount();
            p_ref = NULL;
        }
        p_ref = p_camera;
        ((CRefHolder*) &p_ref)->AddRefHolder();
    }
}

// At the end of a race: a director camera that keeps the old camera's
// target, a text box with seven columns and one row per boat, filled by
// ShowResults. names guessed
// The two SetCamera expansions and the TextBoxOf sites leave the title the
// share of VC6's inline budget that makes it call _Tidy and assign, as the exe
// does. CameraOf loads the camera for AddChild into eax, as the exe does; the
// member written out loads it into ecx (98.69%).
// FUNCTION: GRACHTEN 0x00422790
void CRaceModule::ShowResultsBox()
{
    MEControl* target = m_unk0x3c.m_ptr->m_unk0xa0; // name guessed
    if (m_unk0x3c.m_ptr) {
        m_unk0x3c.m_ptr->VTable0x04();
        SetCamera(m_unk0x3c.m_ptr, NULL);
    }
    SetCamera(m_unk0x3c.m_ptr, new CDirectorCamera());
    g_world->AddChild(CameraOf(this));
    m_unk0x3c.m_ptr->VTable0x44(target);

    FUN_00420b90(true);
    TextBoxOf(this)->SetTitle(std::string(g_stringTable.GetString(0x275c)), false);
    TextBoxOf(this)->AddColumn(0.05f, 0, false);
    TextBoxOf(this)->AddColumn(0.3f, 0, false);
    TextBoxOf(this)->AddColumn(0.05f, 0, false);
    TextBoxOf(this)->AddColumn(0.04f, 1, false);
    TextBoxOf(this)->AddColumn(0.04f, 1, false);
    TextBoxOf(this)->AddColumn(0.035f, 1, false);
    TextBoxOf(this)->AddColumn(0.05f, 0, false);
    for (unsigned long i = 0; i < ((std::vector<CObjectEntry>&) g_objectList.m_unk0x08).size(); i++) {
        TextBoxOf(this)->AddRow(g_colorGreen, g_colorCyan, true);
    }
    ShowResults();
}

// Splits a time in seconds into minutes, seconds and hundredths; it sits
// with the pick-ups' code. names guessed
void SplitTime(float p_time, int& p_minutes, int& p_seconds, int& p_hundredths); // 0x00464e20

// The room the screen leaves beside a box. name guessed
static inline float RoomBeside(CTextBoxControl* p_box)
{
    return 1.0f - p_box->GetSize().m_x;
}

// VC6 evaluates the left margin first. Passing both margins in one call
// keeps the two GetSize results in separate slots. Copying the position
// as a vector sends both products through the stack here. The shared
// SetPosition copies the components separately for other callers.
// names guessed
static inline void CenterResults(CTextBoxControl* p_box, float p_top, float p_left)
{
    MEVector2 position;
    position.m_x = (p_left * 0.5f);
    position.m_y = p_top * 0.5f;
    p_box->m_unk0xb0 = true;
    p_box->m_position = position;
}

// One line per boat in the object list: the place and the name in column 1
// (the player's own profile name, in white), the time in columns 3 to 5.
// Then the box goes in the middle of the screen. names guessed
// FUNCTION: GRACHTEN 0x00422980
void CRaceModule::ShowResults()
{
    for (unsigned long i = 0; i < ((std::vector<CObjectEntry>&) g_objectList.m_unk0x08).size(); i++) {
        CString name; // name guessed
        if (g_objectList.m_block.m_first[i].m_unk0x00 == 1) {
            if (theApp.FUN_00405cc0()) {
                name.Format("%d. %s", i + 1, (const char*) theApp.FUN_00405cc0()->m_unk0x04);
            }
            TextBoxOf(this)->SetRowColors(i, g_colorWhite, g_colorWhite);
        }
        else {
            name.Format("%d. %s", i + 1, (const char*) ((CGameInfoRecord*) g_objectList.m_block.m_first[i].m_unk0x04)->m_unk0x38);
            TextBoxOf(this)->SetRowColors(i, g_unk0x520a30, g_unk0x520a30);
        }
        CString minutesText;    // name guessed
        CString secondsText;    // name guessed
        CString hundredthsText; // name guessed
        int minutes, seconds, hundredths; // name guessed
        std::vector<CObjectEntry>& entries = (std::vector<CObjectEntry>&) g_objectList.m_unk0x08; // name guessed
        SplitTime(*(float*) &entries[i].m_unk0x0c[6], minutes, seconds, hundredths);
        minutesText.Format("%d:", minutes);
        secondsText.Format("%02d:", seconds);
        hundredthsText.Format("%02d", hundredths);
        TextBoxOf(this)->SetCell(1, i, std::string(name));
        TextBoxOf(this)->SetCell(3, i, std::string(minutesText));
        TextBoxOf(this)->SetCell(4, i, std::string(secondsText));
        TextBoxOf(this)->SetCell(5, i, std::string(hundredthsText));
    }
    // Both halves take the width; the original does too. names guessed
    CTextBoxControl* box = TextBoxOf(this);
    CenterResults(TextBoxOf(this), RoomBeside(box), RoomBeside(box));
}

// The exe inlines this but calls MEVector3::LengthSquared and operator*
// inside it. name guessed
#pragma inline_depth(0)
static inline MEVector3 UnitOf(const MEVector3& p_vector)
{
    float scale = 1.0f / (float) sqrt(p_vector.LengthSquared()); // name guessed
    return p_vector * scale;
}
#pragma inline_depth()

// When the player finishes, an AI controller takes the boat over. It starts
// on the leg of the route graph, at one of the two ends of the finish line
// (the last waypoint), that points most the way the boat is facing.
// 65.94%: the exe calls MEVector2::operator- out of line for the right end
// (0x004231f0, the inline budget). Our header keeps the operator inline in
// the assignment form the matched path code needs; the exe's copy returns
// MEVector2(x, y), and that form costs five matched functions in path.cpp,
// memath.cpp and canalbounds.cpp. The pragma below gives the call, but also
// an out-of-line MEVector2 constructor.
// FUNCTION: GRACHTEN 0x00422da0
void CRaceModule::FUN_00422da0(MEControl* p_boat)
{
    if (p_boat == NULL) {
        return;
    }

    CRacerAIController* pAI = new CRacerAIController; // name guessed
    if (pAI == NULL) {
        return;
    }
    pAI->VTable0x0c(g_objectList.m_unk0x04->m_unk0x28);

    CWaterArea* finish = g_objectList.m_unk0x04->m_waypoints[g_objectList.m_unk0x04->m_waypoints.size() - 1]; // name guessed
    if (finish) {
        MEVector2 left = finish->m_position + MEVector2(-finish->m_size.m_y, finish->m_size.m_x) * finish->m_unk0x10 * 0.5f; // name guessed
#pragma inline_depth(0)
        MEVector2 right = finish->m_position - MEVector2(-finish->m_size.m_y, finish->m_size.m_x) * finish->m_unk0x10 * 0.5f; // name guessed
#pragma inline_depth()

        CPathHit hitLeft;  // name guessed
        CPathHit hitRight; // name guessed
        g_objectList.m_unk0x04->m_unk0x28->FindNearest(left, hitLeft);
        g_objectList.m_unk0x04->m_unk0x28->FindNearest(right, hitRight);

        MEVector3 axis = p_boat->m_matrix.GetAxisZ(); // name guessed
        MEVector3 forward = -UnitOf(axis); // name guessed
        MEVector2 heading(forward.m_x, forward.m_z); // name guessed

        if (heading.Dot(hitLeft.GetDirection()) > heading.Dot(hitRight.GetDirection())) {
            pAI->m_unk0x10.Reset(hitLeft.m_from);
        }
        else {
            pAI->m_unk0x10.Reset(hitRight.m_from);
        }
    }

    ((CBoatControl*) p_boat)->SetController(pAI);
}
