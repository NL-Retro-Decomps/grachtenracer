/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
#include "engine/iffids/meiffid.h"

// Another copy of two chunk-ID globals, at 0x00522250-0x00522254. Their initializers
// (0x0045f8d0-0x0045f8e0) sit in the racer AI's file.
// The names are guesses, and `static` keeps the copies apart.

// GLOBAL: GRACHTEN 0x00522254
static MEIffID g_idLINK = mmioFOURCC('L', 'I', 'N', 'K'); // name guessed

// GLOBAL: GRACHTEN 0x00522250
static MEIffID g_idLKID = mmioFOURCC('L', 'K', 'I', 'D'); // name guessed
