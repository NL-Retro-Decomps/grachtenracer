#ifndef GAME_H
#define GAME_H

#include "decomp.h"

// Class name not known yet.
class CGame {
public:
    void SetPaused(bool p_paused); // name guessed

    undefined m_unk0x00[0x10]; // 0x00
    unsigned int m_time;       // 0x10, milliseconds
    bool m_paused;             // 0x14, name guessed
};

extern CGame* g_game;

#endif // GAME_H
