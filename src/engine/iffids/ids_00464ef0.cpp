#include "engine/iffids/meiffid.h"

// Three more chunk-ID globals, at 0x005225a8-0x005225b0. Their initializers
// (0x00464ef0-0x00464f10) sit between the pick-up code and the game info code.
// The names and this file are guesses.

// GLOBAL: GRACHTEN 0x005225ac
static MEIffID g_idLINK = mmioFOURCC('L', 'I', 'N', 'K'); // name guessed

// GLOBAL: GRACHTEN 0x005225a8
static MEIffID g_idLKID = mmioFOURCC('L', 'K', 'I', 'D'); // name guessed

// GLOBAL: GRACHTEN 0x005225b0
static MEIffID g_idFORM = mmioFOURCC('F', 'O', 'R', 'M'); // name guessed
