/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
#ifndef MOVIEMODULE_H
#define MOVIEMODULE_H

#include <SDL3/SDL.h>

#include "module.h"
#include "movie.h"
#include "screens.h"

class METexture;

// The port's version of src/game/moviemodule.h, which plays the videos through DirectShow
// and has the renderer of the game make place for that. Without the file, or when the
// settings say to skip the videos, it is over at once.
class CMovieModule : public CModule {
public:
    CMovieModule(const char* p_file);
    ~CMovieModule();
    void Open();
    void Close();
    int Update();

    // Space, Escape, Enter or a click ends it.
    void HandleEvent(const SDL_Event& p_event);
    bool IsSkipped() const { return m_skipped; }

private:
    void KeepTime();
    void MakePicture();

    CString m_file;
    Movie m_movie;
    Voice* m_voice; // its sound; NULL when there is none
    METexture* m_picture;
    double m_time;   // in seconds, from the first picture
    Uint64 m_last;   // when KeepTime last ran, in milliseconds
    bool m_pressed;  // a mouse button went down
    bool m_skipped;
};

#endif // MOVIEMODULE_H
