/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
#ifndef RACEMODULE_H
#define RACEMODULE_H

#include "module.h"
#include "game.h"
#include "engine/mecontrol.h"
#include "engine/audio/meaudio.h"

// The game module hierarchy comes from RTTI. Member names are guessed.

class CShutterControl;
class CTextBoxControl;
class CInGameInfoControl;

// VTABLE: GRACHTEN 0x004ece1c
class CGameModule : public CModule {
public:
    // FUNCTION: GRACHTEN 0x0041f980
    // CGameModule::`scalar deleting destructor'
    CGameModule(); // 0x0041f860
    virtual ~CGameModule();

    // FUNCTION: GRACHTEN 0x0041f160
    void OnActivate(bool p_active) // vtable+0x04, pauses the game while the window is inactive
    {
        if (g_game) {
            g_game->SetPaused(!p_active);
        }
    }

    void Open();                // vtable+0x0c, sets up the world for a race
    void Close();               // vtable+0x10, takes the race down again
    int Update();               // vtable+0x14, advances and renders a frame of the race
    CString GetName();          // vtable+0x18
    undefined4 GetHelpTextId(); // vtable+0x1c
    virtual void UpdateState(); // vtable+0x20
    // Shared empty method at 0x004b58e0, annotated in engine/audio/menullaudio.h.
    virtual void UpdateRace() {}   // vtable+0x24, overridden by CRaceModule

    void ShowHelp(bool p_show);       // 0x00421160, name guessed
    void TogglePause();               // 0x00420eb0, name guessed
    void MakeResultsBox(bool p_open); // 0x00420b90
    void HandleQuestionKeys();        // 0x00420920, the arrow keys move the text box's highlight
    void HandleKeys();                // 0x004209b0, name guessed: pause, exit, help and debug text
    void ShowQuestion(bool p_show);   // 0x00421300, shows or removes a question with two answers
    void PreloadModels();             // 0x0041ff40, loads the effects and power-up models ahead
    void PreloadSounds();             // 0x00420130, loads the power-ups' sounds ahead

    bool m_paused;                           // 0x18, set while paused or showing help or the exit question
    bool m_canPause;                         // 0x19, cleared in a demo
    bool m_showsHelp;                        // 0x1a, set while the help text is shown
    bool m_showsQuestion;                    // 0x1b, set while ShowQuestion's question is shown
    bool m_asksToQuit;                       // 0x1c, escape asks first; cleared in a demo, where it leaves at once
    undefined m_unk0x1d[0x03];               // 0x1d
    MERefPtr<MEControl> m_debugText;         // 0x20, a small red text in the corner, reference counted
    MERefPtr<MEControl> m_help;              // 0x24, the help text, reference counted
    MERefPtr<CTextBoxControl> m_resultsBox;  // 0x28, the results, reference counted
    MERefPtr<CTextBoxControl> m_messageBox;  // 0x2c, the one-line box under it, also "paused", reference counted
    MERefPtr<CTextBoxControl> m_questionBox; // 0x30, the exit question
    MERefPtr<CInGameInfoControl> m_info;     // 0x34, reference counted
    int m_choice;                            // 0x38, CDemoModule sets 0x1a here
    MERefPtr<MECameraControl> m_camera;      // 0x3c, the camera: CDemoModule puts a CDirectorCamera here
    float m_viewDistance;                    // 0x40, 100, 150 or 200 by the game setting at 0x44
    int m_state;                             // 0x44, a state; CDemoModule knows 2, 5 and 6
    undefined4 m_unk0x48;                    // 0x48
    MERefPtr<CShutterControl> m_shutter;     // 0x4c
    std::vector<MEAudioSource*> m_sounds;    // 0x50, the power-ups' sounds, loaded ahead
};

// VTABLE: GRACHTEN 0x004ece6c
class CRaceModule : public CGameModule {
public:
    CRaceModule();
    // FUNCTION: GRACHTEN 0x00421750
    // CRaceModule::`scalar deleting destructor'
    virtual ~CRaceModule();
    void Open();                                        // vtable+0x0c
    void Close();                                       // vtable+0x10
    CString GetName();                                  // vtable+0x18
    undefined4 GetHelpTextId();                         // vtable+0x1c
    void UpdateState();                                 // vtable+0x20, the countdown, the race and the results
    void UpdateRace();                                  // vtable+0x24, the laps, the waypoints and the order of the boats
    void HandToComputer(MEControl* p_boat);             // 0x00422da0: an AI controller takes the player's boat over at the finish
    void SetText(const CString& p_text, float p_value); // 0x00421ce0, name guessed
    void ShowResultsBox();                              // 0x00422790, name guessed: the director camera and the box ShowResults fills
    void ShowResults();                                 // 0x00422980, name guessed: fills the second text box with the boats' places and times

    undefined m_unk0x60[0x04];             // 0x60
    bool m_keyWasDown;                     // 0x64, a key was down while the results were shown
    undefined m_unk0x65[0x03];             // 0x65
    float m_countdownTime;                 // 0x68, seconds to the next countdown beep
    int m_countdown;                       // 0x6c, the countdown, from 4
    MEStereoAudioSource* m_countdownSound; // 0x70, Media\Countdown.wav
    MEStereoAudioSource* m_goSound;        // 0x74, Media\Go!.wav
    MEStereoAudioSource* m_waypointSound;  // 0x78, Media\Waypoint.wav
    MEStereoAudioSource* m_lapSound;       // 0x7c, Media\Lap.wav
    MERefPtr<METextControl> m_middleText;  // 0x80, a text in the middle of the screen
    float m_middleTextTime;                // 0x84, seconds the middle text stays
    bool m_explainsPickUps;                // 0x88, true when the profile has the "PickUp" setting off
    bool m_hadPickUp;                      // 0x89
    int m_lastPickUp;                      // 0x8c
};

// VTABLE: GRACHTEN 0x004ecd94
class CChampionshipRaceModule : public CRaceModule {
public:
    CChampionshipRaceModule();
    // FUNCTION: GRACHTEN 0x0041f1c0
    // CChampionshipRaceModule::`scalar deleting destructor'
    virtual ~CChampionshipRaceModule();
    CString GetName();          // vtable+0x18
    undefined4 GetHelpTextId(); // vtable+0x1c
    void UpdateState();         // vtable+0x20, the championship's results

    void ShowStandings(); // 0x0041f360, name guessed: the boats by their points, in the text box
};

#endif // RACEMODULE_H
