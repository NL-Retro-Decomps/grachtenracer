#ifndef PORT_SHOW_H
#define PORT_SHOW_H

#include <SDL3/SDL.h>

class CGameInfo;

// Something for the window to show, until the game itself runs in it.
class Show {
public:
    virtual ~Show() {}
    virtual bool Open() = 0;                // loads the first one; false when it can't
    virtual void HandleKey(SDL_Keycode) {}
    virtual void Draw(float p_seconds) = 0; // one frame, p_seconds after the last one
};

// The boats of the characters, one at a time.
Show* MakeBoatShow(CGameInfo* p_info, int p_boat);

// A track with everything on it, and a camera to fly through it.
Show* MakeTrackShow(CGameInfo* p_info, int p_track);

#endif // PORT_SHOW_H
