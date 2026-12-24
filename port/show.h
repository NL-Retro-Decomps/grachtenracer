#ifndef PORT_SHOW_H
#define PORT_SHOW_H

#include <SDL3/SDL.h>

class CGameInfo;

// Something for the window to show, until the game itself runs in it.
class Show {
public:
    virtual ~Show() {}
    virtual bool Open() = 0;                // loads the first one; false when it can't
    virtual bool HandleKey(SDL_Keycode p_key) { return p_key != SDLK_ESCAPE; } // false to stop
    virtual bool WantsMouse() { return false; }  // hide the cursor and keep it in the window
    virtual bool Draw(float p_seconds) = 0; // one frame, p_seconds after the last one; false to stop
};

// A race against the other boats of the track's championship. With p_autopilot
// the computer steers the player's boat too, for tests.
Show* MakeRaceShow(CGameInfo* p_info, int p_track, int p_character, bool p_autopilot);

// The boats of the characters, one at a time.
Show* MakeBoatShow(CGameInfo* p_info, int p_boat);

// A track with everything on it, and a camera to fly through it.
Show* MakeTrackShow(CGameInfo* p_info, int p_track);

#endif // PORT_SHOW_H
