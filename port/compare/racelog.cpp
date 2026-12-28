/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
#include "racelog.h"

#include "engine/mecontrol.h"
#include "engine/meinput.h"
#include "game/boatcontrol.h"
#include "game/gameinfo.h"
#include "game/grachtenapp.h"
#include "game/objectlist.h"
#include "game/racemodule.h"
#include "game/screens.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Visual C++ 6.0 compiles this too: no newer C++.

static RaceLogOptions g_options;
static FILE* g_file;
static unsigned long g_tick = 1000000;
static int g_frame;
static int g_raceFrame; // since the boats may go
static bool g_steered;

// Holds keys down by the frame, whatever is on the real keyboard.
class RaceLogKeyboard : public MEKeyboard {
public:
    CString GetName() { return "Race log"; }
    bool SetActive(bool) { return true; }
    bool Read()
    {
        Clear();
        if (g_options.m_keys && g_raceFrame > 0) {
            int part = g_raceFrame / 25 % 12;
            Hold(VK_UP, part != 7);
            Hold(VK_LEFT, part == 2 || part == 6);
            Hold(VK_RIGHT, part == 4 || part == 9);
            Hold(VK_DOWN, part == 7);
            Hold(VK_SPACE, g_raceFrame % 200 < 5);
        }
        return MEKeyboard::Read();
    }

private:
    void Hold(int p_key, bool p_down)
    {
        m_keysHeld[p_key] = p_down ? 0x80 : 0;
        m_keysPressed[p_key] = p_down;
    }
};

unsigned long RaceLogTick()
{
    return g_tick;
}

float RaceLogSpray(float p_max)
{
    static unsigned long s_random = 1; // the generator of Visual C++
    if (p_max <= 0.0f) {
        return 0.0f;
    }
    s_random = s_random * 214013 + 2531011;
    return (s_random >> 16 & 0x7fff) % 1000 * p_max * 0.001f;
}

bool RaceLogBegin(const RaceLogOptions& p_options)
{
    g_options = p_options;
    CGameInfo* info = GetGameInfo();
    int left = p_options.m_track;
    theApp.m_track = NULL;
    for (unsigned int i = 0; i < info->GetChampionships().size() && !theApp.m_track; i++) {
        CChampionshipInfo* championship = info->GetChampionships()[i];
        int count = (int) championship->GetTracks().size();
        if (left < count) {
            theApp.m_championship = championship;
            theApp.m_track = championship->GetTracks()[left];
        }
        left -= count;
    }
    if (!theApp.m_track || p_options.m_character >= (int) info->GetCharacters().size()) {
        return false;
    }
    theApp.m_character = info->GetCharacters()[p_options.m_character];
    theApp.GetProfile()->m_difficulty = 1;
    theApp.GetProfile()->m_useJoystick = false;
    theApp.GetProfile()->m_extraHelp = false; // it would stop the race for a text
#ifdef PORT_VC6_H
#undef fopen // the port's is for the files of the game
#endif
    g_file = fopen(p_options.m_file, "wb");
    if (!g_file) {
        return false;
    }
    new RaceLogKeyboard; // becomes g_keyboard
    g_activeInput = g_keyboard;
    srand(1);
    theApp.ChooseRacers(true);
    theApp.OpenScreen(SCREEN_QUICK_RACE);
    return true;
}

void RaceLogBeforeFrame()
{
    g_tick += g_options.m_step;
}

static void Write(const void* p_data, int p_size)
{
    fwrite(p_data, 1, p_size, g_file);
}

static void WriteNumber(long p_value)
{
    int value = (int) p_value;
    Write(&value, 4);
}

// One frame: its number, the state of the race, the next random number, the number of
// boats, and for each of them RECORD in compare.py.
bool RaceLogAfterFrame()
{
    CRaceModule* race = dynamic_cast<CRaceModule*>(theApp.m_module);
    if (!race) {
        return false;
    }
    if (race->m_state == 2) {
        g_raceFrame++;
        if (!g_steered) {
            g_objectList.FindPlayer()->m_boat->m_matrix.m_values[3] += g_options.m_nudge;
        }
        if (!g_steered && !g_options.m_keys) {
            race->HandToComputer(g_objectList.FindPlayer()->m_boat);
        }
        g_steered = true;
    }
    int count = g_objectList.m_block.m_last - g_objectList.m_block.m_first;
    WriteNumber(g_frame++);
    WriteNumber(race->m_state);
    WriteNumber(rand());
    WriteNumber(count);
    // The race sorts its list, so the characters' own order is used.
    std::vector<CCharacterInfo*>& characters = GetGameInfo()->GetCharacters();
    for (unsigned int i = 0; i < characters.size(); i++) {
        for (int j = 0; j < count; j++) {
            CObjectEntry& entry = g_objectList.m_block.m_first[j];
            if (entry.m_character != characters[i]) {
                continue;
            }
            WriteNumber(i);
            WriteNumber(entry.m_race.m_laps);
            WriteNumber(entry.m_race.m_waypoint);
            Write(&entry.m_race.m_raceTime, 4);
            Write(&entry.m_boat->m_matrix.m_values, 48);
            Write(&entry.m_boat->m_velocity, 12);
        }
    }
    if (g_frame < g_options.m_frames) {
        return true;
    }
    fclose(g_file);
    g_file = NULL;
    return false;
}
