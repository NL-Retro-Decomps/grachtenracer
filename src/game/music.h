/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
#ifndef MUSIC_H
#define MUSIC_H

#include "decomp.h"

// MCI music player (CD audio or MIDI). Class name not known yet.
// SIZE 0x0c
class CMusic {
public:
    CMusic();
    ~CMusic();
    bool Load(int p_track);                  // tries the drives C: to Y:
    bool Open(char p_drive, int p_track);    // name guessed: opens the CD in the drive at the track
    bool Play();
    void Stop();                             // name guessed
    bool IsPlaying();

    unsigned int m_deviceId; // 0x00
    unsigned long m_from;    // 0x04, name guessed: where Play starts
    unsigned long m_length;  // 0x08, name guessed: how far Play goes from m_from
};

#endif // MUSIC_H
