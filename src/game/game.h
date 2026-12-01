#ifndef GAME_H
#define GAME_H

#include <afx.h>

#include "decomp.h"

// Class name not known yet.
class CGame { // SIZE 0x20
public:
    CGame();
    ~CGame();
    void SetPaused(bool p_paused); // name guessed
    void FUN_00481610();           // 0x00481610, not decompiled yet; once a frame

    undefined4 m_unk0x00;      // 0x00
    DWORD m_lastTick;          // 0x04, name guessed: GetTickCount when it was made
    int m_frameTime;           // 0x08, milliseconds since the last frame (name guessed)
    undefined4 m_unk0x0c;      // 0x0c
    unsigned int m_time;       // 0x10, milliseconds
    bool m_paused;             // 0x14, name guessed
    bool m_unk0x15;            // 0x15
    CString m_unk0x18[2];      // 0x18
};

extern CGame* g_game;

#endif // GAME_H
