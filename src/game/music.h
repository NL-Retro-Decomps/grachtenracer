#ifndef MUSIC_H
#define MUSIC_H

#include "decomp.h"

// MCI music player (CD audio or MIDI). Class name not known yet.
// SIZE 0x0c
class CMusic {
public:
    CMusic();
    ~CMusic();
    void Load(int p_track);
    void Play();
    bool IsPlaying();

    unsigned int m_deviceId; // 0x00
    undefined4 m_unk0x04;    // 0x04
    undefined4 m_unk0x08;    // 0x08
};

#endif // MUSIC_H
