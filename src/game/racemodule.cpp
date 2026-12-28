/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
#include "racemodule.h"
#include "grachtenapp.h"
#include "profilelist.h"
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
#include "boxlayout.h"
#include "screens.h"

// The title and row colours of the results. Several files have the same two.

// GLOBAL: GRACHTEN 0x00520a34
static MEColor g_raceTitleColor = MEColor(0xb1, 0xcd, 0xff);

// GLOBAL: GRACHTEN 0x00520a30
static MEColor g_raceRowColor = MEColor(0x7d, 0xad, 0xff);

// FUNCTION: GRACHTEN 0x004216e0
CRaceModule::CRaceModule() : m_countdownSound(NULL), m_goSound(NULL), m_waypointSound(NULL), m_lapSound(NULL), m_middleText(NULL)
{
}

// FUNCTION: GRACHTEN 0x00421710
CString CRaceModule::GetName()
{
    return "QuickGame";
}

// FUNCTION: GRACHTEN 0x00421740
undefined4 CRaceModule::GetHelpTextId()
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
void CRaceModule::Close()
{
    delete m_goSound;
    m_goSound = NULL;
    delete m_countdownSound;
    m_countdownSound = NULL;
    delete m_waypointSound;
    m_waypointSound = NULL;
    delete m_lapSound;
    m_lapSound = NULL;
    if (m_middleText) {
        m_middleText->Kill();
        m_middleText.Clear();
    }
    CGameModule::Close();
}

// Loads the race's four sounds, sets up the game and puts an empty text in
// the middle of the screen. names guessed
// FUNCTION: GRACHTEN 0x00421880
void CRaceModule::Open()
{
    m_countdownSound = g_audioManager->GetStereoSource("Media\\Countdown.wav", NULL, false);
    m_goSound = g_audioManager->GetStereoSource("Media\\Go!.wav", NULL, false);
    m_waypointSound = g_audioManager->GetStereoSource("Media\\Waypoint.wav", NULL, false);
    m_lapSound = g_audioManager->GetStereoSource("Media\\Lap.wav", NULL, false);
    CGameModule::Open();

    m_middleText = new METextControl(
        0.5f,
        0.25f,
        0.04f,
        0.05f,
        0.006f,
        "",
        g_colorWhite,
        "Media\\textures\\Font_Shadow.bmp",
        true,
        true,
        1
    );
    m_middleTextTime = 0;
    g_world->AddChild(m_middleText);

    if (theApp.GetProfile() && !theApp.GetProfile()->KnowsHelp("PickUp")) {
        m_explainsPickUps = true;
    }
    else {
        m_explainsPickUps = false;
    }
    m_hadPickUp = false;
    m_lastPickUp = 5;
}

// Set while the pause keys are down, so holding them pauses only once.
// name guessed
// GLOBAL: GRACHTEN 0x00520a38
static bool g_pauseKeyHeld;

// The race's state: 1 waits for the shutter to close and shows the track
// name, 6 counts down from 3 with a beep a second and starts the boats, 7
// shows the results until a key is pressed, 8 waits for the shutter to open.
// The rest are the game module's. The middle text then counts down its
// own time. names guessed
// FUNCTION: GRACHTEN 0x00421a40
void CRaceModule::UpdateState()
{
    float time = min(0.5f, g_game->m_frameTime * 0.001f); // name guessed
    switch (m_state) {
    case 1:
        if (m_paused) {
            TogglePause();
        }
        if (m_shutter.m_ptr->m_mode == 1) {
            m_shutter.m_ptr->ShowTexts(false);
            if (theApp.m_track) {
                SetText(theApp.m_track->m_name, 3.5f);
            }
            m_countdownTime = 1.0f;
            m_countdown = 4;
            m_state = 6;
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
        m_countdownTime -= time;
        if (m_countdownTime <= 0.0f) {
            m_countdownTime += 1.0f;
            if (--m_countdown == 0) {
                m_goSound->Stop();
                m_goSound->Rewind();
                m_goSound->Play(false);
            }
            else {
                m_countdownSound->Stop();
                m_countdownSound->Rewind();
                m_countdownSound->Play(false);
            }
            if (m_info.m_ptr) {
                m_info.m_ptr->SetCountdown(m_countdown);
            }
        }
        if (m_countdown == 0) {
            if (m_info.m_ptr) {
                m_info.m_ptr->m_shown = true;
            }
            g_objectList.SwitchOnBoats();
            m_state = 2;
        }
        break;
    case 7:
        if (m_info.m_ptr) {
            m_info.m_ptr->m_shown = false;
        }
        if (g_keyboard->IsKeyDown(VK_SPACE) || g_keyboard->IsKeyDown(VK_CONTROL) || g_keyboard->IsKeyDown(VK_RETURN)) {
            if (!m_keyWasDown) {
                m_shutter.m_ptr->Lower();
                m_shutter.m_ptr->ShowTexts(false);
                m_state = 8;
            }
            m_keyWasDown = true;
        }
        else {
            m_keyWasDown = false;
        }
        ShowResults();
        UpdateRace();
        break;
    case 8:
        if (m_shutter.m_ptr->m_mode == 3) {
            m_choice = CHOICE_RACE_DONE;
            m_state = 5;
        }
        break;
    default:
        CGameModule::UpdateState();
        break;
    }
    if (m_middleTextTime >= 0.0f && !m_paused) {
        m_middleTextTime -= time;
        m_middleText->m_visible = true;
    }
    else {
        m_middleText->m_visible = false;
    }
}

// Sets the middle text and the value that goes with it. name guessed
// FUNCTION: GRACHTEN 0x00421ce0
void CRaceModule::SetText(const CString& p_text, float p_value) // name guessed
{
    if (m_middleText) {
        ((METextControl*) ((CMenuControlHolder&) m_middleText).Get())->SetText(p_text);
        m_middleTextTime = p_value;
    }
}

// In the backwards pass the second assignment is a call. Names guessed.
static inline void SwapEntries(CObjectEntry& p_left, CObjectEntry& p_right)
{
    CObjectEntry temp(p_left); // name guessed
    p_left = p_right;
#pragma inline_depth(1)
    p_right = temp;
#pragma inline_depth()
}

// The active boat and its current pickup. names guessed
static inline CBoatControl* PlayerBoat(CObjectEntry* p_entry)
{
    return (CBoatControl*) p_entry->m_boat.m_ptr;
}

// name guessed
static inline int PlayerPickUp(CObjectEntry* p_entry)
{
    const CPickUp* pickup = PlayerBoat(p_entry)->m_pickUp; // name guessed
    return pickup->m_type;
}

// name guessed
static inline CTrackInfo* RaceTrack()
{
    return theApp.m_track;
}

// One more inline level here leaves the two-argument vector insert as
// a call. ShowHelp inlines it down to the three-argument insert. Name guessed.
static inline void NotePickUp()
{
    AddToList(theApp.GetProfile(), "PickUp");
}

// names guessed
static inline void SetLapRecord(CInGameInfoControl* p_info, bool p_record)
{
    p_info->m_lapNoteTime = 5.0f;
    p_info->m_isRecord = p_record;
}

// Once a frame: shows which power-up the player picked up (once, until the
// "PickUp" setting is noted), counts the boats' times, moves them past their
// waypoints and laps, keeps the player's lap records and ends the race after
// the last lap, and then sorts the entries into the race order. Names guessed.
// FUNCTION: GRACHTEN 0x00421d50
void CRaceModule::UpdateRace()
{
    if (g_objectList.m_stage->m_waypoints.size() < 2) {
        return;
    }
    long frameTime = g_game->m_frameTime; // name guessed
    float time = frameTime * 0.001f; // name guessed
    CObjectEntry* player = g_objectList.FindPlayer(); // name guessed
    if (player && player->m_boat.m_ptr && m_explainsPickUps) {
        if (PlayerBoat(player)->m_pickUp && (!m_hadPickUp || m_lastPickUp != PlayerPickUp(player))) {
            m_lastPickUp = PlayerPickUp(player);
            NotePickUp();
            switch (m_lastPickUp) {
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
        m_hadPickUp = PlayerBoat(player)->m_pickUp != NULL;
    }

    unsigned long i;
    std::vector<CObjectEntry>& entries = (std::vector<CObjectEntry>&) g_objectList.m_allocator;
    for (i = 0; i < entries.size(); i++) {
        if (entries[i].m_race.m_laps >= g_objectList.m_stage->m_laps) {
            continue;
        }
        entries[i].m_race.m_lapTime += time;
        entries[i].m_race.m_unk0x14 += time;
        entries[i].m_race.m_raceTime += time;
        long waypoint = entries[i].m_race.m_waypoint; // name guessed
        const MEVector2& previous = entries[i].m_position; // name guessed
        MEVector2 from; // name guessed
        from.m_x = previous.m_x;
        from.m_y = previous.m_y;
        MEControl* control = entries[i].m_boat.m_ptr; // name guessed
#pragma inline_depth(0)
        MEVector3 position(control->m_matrix.m_values[3], control->m_matrix.m_values[7], control->m_matrix.m_values[11]);
#pragma inline_depth()
        MEVector2& current = entries[i].m_position; // name guessed
        current = MEVector2(position.m_x, position.m_z);
        MEVector2 to; // name guessed
        to.m_x = current.m_x;
        to.m_y = current.m_y;
        if (!g_objectList.m_stage->m_waypoints[waypoint]->Crosses(from, to)) {
            continue;
        }
        if (waypoint == (long) g_objectList.m_stage->m_waypoints.size() - 1) {
            entries[i].m_race.m_laps++;
            entries[i].m_race.m_waypoint = 0;
            if (entries[i].m_race.m_lapTime < entries[i].m_race.m_bestLap) {
                entries[i].m_race.m_bestLap = entries[i].m_race.m_lapTime;
            }
            entries[i].m_race.m_lastLap = entries[i].m_race.m_lapTime;
            entries[i].m_race.m_lapTime = 0.0f;
            if (&entries[i] != player) {
                continue;
            }
            if (theApp.GetProfile()->m_extraHelp && player->m_race.m_laps != g_objectList.m_stage->m_laps) {
                CString text; // name guessed
                text.Format("%s %d", g_stringTable.GetString(0x2719), (int) player->m_race.m_laps + 1);
                SetText(text, 2.0f);
            }
            CInGameInfoControl* info = m_info.m_ptr; // name guessed
            if (info) {
                CTrackInfo* track = RaceTrack(); // name guessed
                SetLapRecord(info, ((CHighScoreTable&) theApp.m_highScores).IsLapRecord(track, player->m_race.m_lastLap));
            }
            m_lapSound->Play(false);
            ((CHighScoreTable&) theApp.m_highScores).AddLapTime(RaceTrack(), player->m_race.m_lastLap, theApp.GetProfile()->m_name);
            if (player->m_race.m_laps == g_objectList.m_stage->m_laps) {
                HandToComputer(player->m_boat.m_ptr);
                ((CHighScoreTable&) theApp.m_highScores).AddRaceTime(RaceTrack(), player->m_race.m_raceTime, theApp.GetProfile()->m_name);
                ShowResultsBox();
                m_state = 7;
            }
        }
        else {
            entries[i].m_race.m_waypoint++;
            if (&entries[i] == player) {
                m_waypointSound->Play(false);
            }
        }
    }

    CObjectEntry* first = g_objectList.m_block.m_first; // name guessed
    CObjectEntry* end = g_objectList.m_block.m_last; // name guessed
    // Sorted into the race order, up and down the list.
    if (g_objectList.m_stage && end - first > 1) {
        CObjectEntry* low = first;       // name guessed
        CObjectEntry* last = end - 1;   // name guessed
        CObjectEntry* high = end - 1;   // name guessed
        while (low < high) {
            CObjectEntry* swapped = NULL; // name guessed
            CObjectEntry* p;
            for (p = low; p < high; p++) {
                if (SortItemLess(p + 1, p)) {
                    std::swap(p[0], p[1]);
                    swapped = p;
                }
            }
            high = swapped;
            swapped = last;
            for (p = high; p > low; p--) {
                if (SortItemLess(p, p - 1)) {
                    SwapEntries(p[-1], p[0]);
                    swapped = p;
                }
            }
            low = swapped;
        }
    }
#pragma inline_depth(0)
    CGameModule::UpdateRace();
#pragma inline_depth()
}

// The results box. name guessed
static inline CTextBoxControl* TextBoxOf(CGameModule* p_module)
{
    return p_module->m_resultsBox;
}

// name guessed
static inline MEControl* CameraOf(CGameModule* p_module)
{
    return p_module->m_camera;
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
    MEControl* target = m_camera.m_ptr->m_target;
    if (m_camera.m_ptr) {
        m_camera.m_ptr->Kill();
        SetCamera(m_camera.m_ptr, NULL);
    }
    SetCamera(m_camera.m_ptr, new CDirectorCamera());
    g_world->AddChild(CameraOf(this));
    m_camera.m_ptr->SetTarget(target);

    MakeResultsBox(true);
    TextBoxOf(this)->SetTitle(std::string(g_stringTable.GetString(0x275c)), false);
    TextBoxOf(this)->AddColumn(0.05f, 0, false);
    TextBoxOf(this)->AddColumn(0.3f, 0, false);
    TextBoxOf(this)->AddColumn(0.05f, 0, false);
    TextBoxOf(this)->AddColumn(0.04f, 1, false);
    TextBoxOf(this)->AddColumn(0.04f, 1, false);
    TextBoxOf(this)->AddColumn(0.035f, 1, false);
    TextBoxOf(this)->AddColumn(0.05f, 0, false);
    for (unsigned long i = 0; i < ((std::vector<CObjectEntry>&) g_objectList.m_allocator).size(); i++) {
        TextBoxOf(this)->AddRow(g_colorGreen, g_colorCyan, true);
    }
    ShowResults();
}

// Splits a time in seconds into minutes, seconds and hundredths; it sits
// with the pick-ups' code. names guessed
void SplitTime(float p_time, int& p_minutes, int& p_seconds, int& p_hundredths); // 0x00464e20

// (the player's own profile name, in white), the time in columns 3 to 5.
// Then the box goes in the middle of the screen. names guessed
// FUNCTION: GRACHTEN 0x00422980
void CRaceModule::ShowResults()
{
    for (unsigned long i = 0; i < ((std::vector<CObjectEntry>&) g_objectList.m_allocator).size(); i++) {
        CString name; // name guessed
        if (g_objectList.m_block.m_first[i].m_kind == 1) {
            if (theApp.GetProfile()) {
                name.Format("%d. %s", i + 1, (const char*) theApp.GetProfile()->m_name);
            }
            TextBoxOf(this)->SetRowColors(i, g_colorWhite, g_colorWhite);
        }
        else {
            name.Format("%d. %s", i + 1, (const char*) g_objectList.m_block.m_first[i].m_character->m_name);
            TextBoxOf(this)->SetRowColors(i, g_raceRowColor, g_raceRowColor);
        }
        CString minutesText;    // name guessed
        CString secondsText;    // name guessed
        CString hundredthsText; // name guessed
        int minutes, seconds, hundredths; // name guessed
        std::vector<CObjectEntry>& entries = (std::vector<CObjectEntry>&) g_objectList.m_allocator;
        SplitTime(entries[i].m_race.m_raceTime, minutes, seconds, hundredths);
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
// FUNCTION: GRACHTEN 0x00422da0
void CRaceModule::HandToComputer(MEControl* p_boat)
{
    if (p_boat == NULL) {
        return;
    }

    CRacerAIController* pAI = new CRacerAIController; // name guessed
    if (pAI == NULL) {
        return;
    }
    pAI->SetGraph(g_objectList.m_stage->m_graph);

    CWaterArea* finish = g_objectList.m_stage->m_waypoints[g_objectList.m_stage->m_waypoints.size() - 1]; // name guessed
    if (finish) {
        MEVector2 left = finish->m_position + MEVector2(-finish->m_size.m_y, finish->m_size.m_x) * finish->m_width * 0.5f; // name guessed
        MEVector2 right = finish->m_position.Difference(MEVector2(-finish->m_size.m_y, finish->m_size.m_x) * finish->m_width * 0.5f); // name guessed

        CPathHit hitLeft;  // name guessed
        CPathHit hitRight; // name guessed
        g_objectList.m_stage->m_graph->FindNearest(left, hitLeft);
        g_objectList.m_stage->m_graph->FindNearest(right, hitRight);

        MEVector3 forward = -UnitOf(p_boat->m_matrix.GetAxisZ()); // name guessed
        MEVector2 heading(forward.m_x, forward.m_z); // name guessed

        if (heading.Dot(hitLeft.GetDirection()) > heading.Dot(hitRight.GetDirection())) {
            pAI->m_path.Reset(hitLeft.m_from);
        }
        else {
            pAI->m_path.Reset(hitRight.m_from);
        }
    }

    ((CBoatControl*) p_boat)->SetController(pAI);
}
