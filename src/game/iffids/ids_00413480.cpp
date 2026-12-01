#include "engine/iffids/meiffid.h"

// Another copy of one chunk-ID global, at 0x00520680. Its initializer (0x00413480) sits
// before the code of our unknowns.cpp.
// The names are guesses, and `static` keeps the copies apart.

// GLOBAL: GRACHTEN 0x00520680
static MEIffID g_idLINK = mmioFOURCC('L', 'I', 'N', 'K'); // name guessed
