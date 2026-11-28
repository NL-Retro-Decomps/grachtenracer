#ifndef SOUND_H
#define SOUND_H

#include "decomp.h"

// Class name not known yet.
class CSoundPlayer {
public:
    void Play(int p_soundId);
};

extern CSoundPlayer g_soundPlayer;

#endif // SOUND_H
