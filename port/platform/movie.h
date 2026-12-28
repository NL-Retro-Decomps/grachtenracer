/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
#ifndef PORT_MOVIE_H
#define PORT_MOVIE_H

#include <memory>
#include <string>

#include "mixer.h"

// A video of the game: an MPEG-1 file, decoded by third_party/pl_mpeg. It knows nothing of
// the game; src/game/moviemodule.cpp shows the pictures and plays the sound. Like the mixer
// it has no containers in here (compat/vc6.h).
class Movie {
public:
    Movie();
    ~Movie();

    bool Open(const std::string& p_path); // false when it isn't such a file
    void Close();

    int GetWidth() const { return m_width; }
    int GetHeight() const { return m_height; }
    // All of its sound at once; empty when it has none.
    std::shared_ptr<Sound> GetSound() const { return m_sound; }
    // How much sound there is before the first picture, in seconds. Below 0 it starts later.
    double GetSoundLead() const { return m_soundLead; }

    // Goes on to the picture at this time, in seconds from the first one. False when that is
    // the one it had.
    bool Advance(double p_time);
    bool IsOver() const { return m_over; } // that time was after the last picture
    // The picture, from the top left: blue, green, red and a byte that stays as it is.
    void GetPixels(unsigned char* p_pixels) const;

private:
    Movie(const Movie&);
    Movie& operator=(const Movie&);
    void ReadSound();

    struct Decoder;
    Decoder* m_decoder;
    int m_width;
    int m_height;
    std::shared_ptr<Sound> m_sound;
    double m_soundLead;
    bool m_over;
};

#endif // PORT_MOVIE_H
