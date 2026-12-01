#include "engine/iffids/meiffid.h"

// Another copy of two chunk-ID globals, at 0x00520f48-0x00520f4c. Their initializers
// (0x0043e490-0x0043e4a0) sit in the chase camera's file.
// The names are guesses, and `static` keeps the copies apart.

// GLOBAL: GRACHTEN 0x00520f4c
static MEIffID g_idLINK = mmioFOURCC('L', 'I', 'N', 'K'); // name guessed

// GLOBAL: GRACHTEN 0x00520f48
static MEIffID g_idLKID = mmioFOURCC('L', 'K', 'I', 'D'); // name guessed
