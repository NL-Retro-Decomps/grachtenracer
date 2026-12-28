/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
#ifndef PORT_SHOW_H
#define PORT_SHOW_H

#include <SDL3/SDL.h>

class CGameInfo;

struct RaceLogOptions;

// Something for the window to show: the game, or a look at its things.
class Show {
public:
    virtual ~Show() {}
    virtual bool Open() = 0;                // loads the first one; false when it can't
    virtual bool HandleKey(SDL_Keycode p_key) { return p_key != SDLK_ESCAPE; } // false to stop
    virtual bool HandleEvent(const SDL_Event& p_event) // false to stop
    {
        return p_event.type != SDL_EVENT_QUIT && (p_event.type != SDL_EVENT_KEY_DOWN || HandleKey(p_event.key.key));
    }
    virtual bool WantsMouse() { return false; }  // hide the cursor and keep it in the window
    virtual bool Draw(float p_seconds) = 0; // one frame, p_seconds after the last one; false to stop
};

// The game with its menus, or only a race when p_track isn't -1: against the other boats
// of the track's championship. With p_autopilot the computer steers the player's boat
// too, for tests. With p_raceLog it writes down a race (compare/racelog.h).
Show* MakeGameShow(SDL_Window* p_window, CGameInfo* p_info, int p_track, int p_character, bool p_autopilot,
                   const RaceLogOptions* p_raceLog);

// The boats of the characters, one at a time.
Show* MakeBoatShow(CGameInfo* p_info, int p_boat);

// A track with everything on it, and a camera to fly through it.
Show* MakeTrackShow(CGameInfo* p_info, int p_track);

#endif // PORT_SHOW_H
