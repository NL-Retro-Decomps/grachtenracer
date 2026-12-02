#ifndef SOUND_H
#define SOUND_H

#include "decomp.h"

// The game's table of texts, looked up by number (10000 to 10004 are the
// pick-up names; the set-up dialogs use 100, 200 and numbers from 10145 on).
// It was first taken for a sound player. The class name is not known yet.
class CStringTable { // name guessed
public:
    const char* GetString(int p_id); // name guessed
};

extern CStringTable g_stringTable; // name guessed

#endif // SOUND_H
