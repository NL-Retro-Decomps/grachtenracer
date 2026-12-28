/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
#include "show.h"

#include "clock.h"
#include "compare/racelog.h"
#include "game/boatcontrol.h"
#include "game/editcontrol.h"
#include "game/gameinfo.h"
#include "game/grachtenapp.h"
#include "game/moviemodule.h"
#include "game/objectlist.h"
#include "game/racemodule.h"
#include "game/screens.h"
#include "game/sound.h"
#include "mesdlaudio.h"
#include "meframe.h"
#include "mesdlinput.h"
#include "mesdljoystick.h"
#include "text.h"
#ifndef __EMSCRIPTEN__
#include "engine/mecontrol.h"
#include "engine/meworld.h"
#include "licence.h"
#endif

extern undefined4 g_nextScreen; // game/grachtenapp.cpp
void SaveGame();                // the same

// The game itself, all of it the original code: the menus and what they lead to. Or only
// a quick race, without the menus.
class GameShow : public Show {
public:
    GameShow(SDL_Window* p_window, CGameInfo* p_info, int p_track, int p_character, bool p_autopilot,
             const RaceLogOptions* p_raceLog)
        : m_window(p_window), m_info(p_info), m_track(p_track), m_character(p_character), m_autopilot(p_autopilot),
          m_raceLog(p_raceLog),
          m_screen(-1), m_state(-1), m_laps(0), m_resultTime(0.0f), m_accepts(false), m_cancels(false)
    {
    }

    ~GameShow() { theApp.ExitInstance(); }

    bool Open()
    {
        theApp.InitInstance();
        if (m_raceLog) {
            g_nextScreen = SCREEN_NONE;
            theApp.Start();
            PortSetClock(RaceLogTick);
            return RaceLogBegin(*m_raceLog);
        }
        if (m_track < 0) {
            return theApp.Start();
        }
        g_nextScreen = SCREEN_NONE;
        theApp.Start();
        return StartRace();
    }

    bool HandleEvent(const SDL_Event& p_event)
    {
        if (CMovieModule* movie = dynamic_cast<CMovieModule*>(theApp.m_module)) {
            movie->HandleEvent(p_event);
        }
        switch (p_event.type) {
        case SDL_EVENT_QUIT:
            return !theApp.TryClose();
        case SDL_EVENT_WINDOW_FOCUS_GAINED:
            SetActive(true);
            break;
        case SDL_EVENT_WINDOW_FOCUS_LOST:
            SetActive(false);
            break;
        case SDL_EVENT_KEY_DOWN:
            // F5 is the other game, original or enhanced (settings.h), to compare them.
            // The rest is for the name of a new profile. Escape is the game's too: it asks whether to stop.
            if (p_event.key.key == SDLK_F5 && !p_event.key.repeat && !m_raceLog
                && dynamic_cast<CGameModule*>(theApp.m_module)) {
                g_portSettings.m_enhanced = !g_portSettings.m_enhanced;
                PortSaveSettings();
            }
#ifndef __EMSCRIPTEN__
            if (p_event.key.key == SDLK_L && !p_event.key.repeat && !g_activeEdit
                && m_screen == SCREEN_MAIN_MENU) {
                PortShowLicenceDialog(m_window);
            }
#endif
            if (g_activeEdit) {
                g_activeEdit->OnKeyDown(MEGetVirtualKey(p_event.key.key), 1, 0);
            }
            break;
        case SDL_EVENT_TEXT_INPUT:
            if (g_activeEdit) {
                AddText(g_activeEdit, p_event.text.text);
            }
            break;
        }
        return true;
    }

    bool Draw(float p_seconds)
    {
        // Around the menus there is nothing to show.
        static_cast<MEFrameAPI*>(g_3dAPI)->SetWide(dynamic_cast<CGameModule*>(theApp.m_module) != NULL);
        if (m_raceLog) {
            RaceLogBeforeFrame();
            theApp.m_module->Update();
            return RaceLogAfterFrame();
        }
        if (!theApp.m_active) {
#ifndef __EMSCRIPTEN__ // a browser waits by itself
            SDL_Delay(10);
#endif
            return true;
        }
        if (g_joystick) {
            UseJoystick();
        }
        int choice = theApp.m_module->Update();
        FollowRace(p_seconds);
        if (choice) {
            if (m_track >= 0) {
                return false;
            }
            theApp.HandleChoice(choice);
            if (!theApp.m_module) {
                fprintf(stderr, "Screen %d isn't in the port.\n", theApp.m_screen);
                return false;
            }
        }
        if (theApp.m_screen != m_screen) {
            m_screen = theApp.m_screen;
            m_state = -1;
            if (m_screen == SCREEN_MAIN_MENU) {
                SaveGame();
#ifndef __EMSCRIPTEN__
                if (g_world) {
                    g_world->AddChild(new METextControl(
                        0.02f, 0.945f, 0.0155f, 0.026f, 0.002f,
                        "NL Retro Decomps | GPL-3.0, geen garantie | L: Licentie & bron",
                        g_colorWhite, "Media\\Textures\\Font_Shadow.bmp", true, true, 0));
                }
#endif
            }
            printf("Screen %d\n", m_screen);
            fflush(stdout);
        }
        // Only there does the keyboard have to give text.
        if (SDL_TextInputActive(m_window) != (g_activeEdit != NULL)) {
            g_activeEdit ? SDL_StartTextInput(m_window) : SDL_StopTextInput(m_window);
        }
        return m_resultTime < 5.0f;
    }

private:
    // The game stands still while another window is active, and Windows kept it silent.
    void SetActive(bool p_active)
    {
        theApp.SetActive(p_active);
        if (MESDLAudioManager* sound = dynamic_cast<MESDLAudioManager*>(g_audioManager)) {
            sound->m_mixer.Pause(!p_active);
        }
    }

    bool StartRace()
    {
        int left = m_track;
        theApp.m_track = NULL;
        for (int i = 0; i < (int) m_info->GetChampionships().size() && !theApp.m_track; i++) {
            CChampionshipInfo* championship = m_info->GetChampionships()[i];
            int count = (int) championship->GetTracks().size();
            if (left < count) {
                theApp.m_championship = championship;
                theApp.m_track = championship->GetTracks()[left];
            }
            left -= count;
        }
        if (!theApp.m_track || m_character < 0 || m_character >= (int) m_info->GetCharacters().size()) {
            fprintf(stderr, "There is no such track or character.\n");
            return false;
        }
        theApp.m_character = m_info->GetCharacters()[m_character];
        printf("Race: %s, %s\n", ToUtf8(theApp.m_track->m_name).c_str(), ToUtf8(theApp.m_character->m_name).c_str());
        fflush(stdout);
        theApp.ChooseRacers(true);
        theApp.OpenScreen(SCREEN_QUICK_RACE);
        return true;
    }

    void UseJoystick()
    {
        MESDLJoystick* joystick = static_cast<MESDLJoystick*>(g_joystick);
        CGameModule* game = dynamic_cast<CGameModule*>(theApp.m_module);
        // 2 is the race, 6 the countdown.
        bool drives = game && (game->m_state == 2 || game->m_state == 6) && !game->m_showsHelp && !game->m_showsQuestion;
        joystick->UpdateKeys(drives ? ME_PAD_DRIVE : ME_PAD_MENU);
        bool accepts = joystick->IsKeyDown(VK_RETURN);
        bool cancels = joystick->IsKeyDown(VK_ESCAPE);
        // The name of a new profile comes from events, not from the keys that are down. Without
        // a keyboard there is no way to type one, so there is a name to accept.
        if (g_activeEdit && accepts && !m_accepts) {
            if (g_activeEdit->m_editText.IsEmpty()) {
                g_activeEdit->m_editText = g_stringTable.GetString(10147); // "Speler"
            }
            else {
                g_activeEdit->OnKeyDown(VK_RETURN, 1, 0);
            }
        }
        if (g_activeEdit && cancels && !m_cancels) {
            g_activeEdit->OnKeyDown(VK_ESCAPE, 1, 0);
        }
        m_accepts = accepts;
        m_cancels = cancels;
    }

    // Reports how the race goes, and lets the computer steer if that was asked.
    void FollowRace(float p_seconds)
    {
        CRaceModule* race = dynamic_cast<CRaceModule*>(theApp.m_module);
        CObjectEntry* player = g_objectList.FindPlayer();
        if (!race || !player) {
            return;
        }
        if (m_autopilot && race->m_state == 2 && m_state != 2) {
            race->HandToComputer(player->m_boat);
        }
        if (race->m_state != m_state || player->m_race.m_laps != m_laps) {
            m_state = race->m_state;
            m_laps = player->m_race.m_laps;
            printf("Race state %d, %ld laps, %.2f seconds\n", m_state, (long) m_laps, player->m_race.m_raceTime);
            fflush(stdout);
        }
        // Nobody is there to press a key at the results.
        if (m_autopilot && m_track >= 0 && m_state == 7) {
            m_resultTime += p_seconds;
        }
    }

    // Of the code page 1252 only what is the same in Unicode.
    static void AddText(CEditControl* p_edit, const char* p_text)
    {
        while (Uint32 character = SDL_StepUTF8(&p_text, NULL)) {
            bool known = (character >= 0x20 && character < 0x7f) || (character >= 0xa0 && character <= 0xff);
            if (known && !p_edit->IsClosed() && p_edit->m_editText.GetLength() < (int) p_edit->m_maxLength) {
                p_edit->m_editText += (char) character;
            }
        }
    }

    SDL_Window* m_window;
    CGameInfo* m_info;
    int m_track; // -1 for the menus
    int m_character;
    bool m_autopilot;
    const RaceLogOptions* m_raceLog;
    int m_screen;
    int m_state;
    long m_laps;
    float m_resultTime; // seconds since the finish
    bool m_accepts;     // with a button of the gamepad, in the last frame
    bool m_cancels;
};

Show* MakeGameShow(SDL_Window* p_window, CGameInfo* p_info, int p_track, int p_character, bool p_autopilot,
                   const RaceLogOptions* p_raceLog)
{
    return new GameShow(p_window, p_info, p_track, p_character, p_autopilot, p_raceLog);
}
