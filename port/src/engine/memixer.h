/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
#ifndef MEMIXER_H
#define MEMIXER_H

// The port's version of src/engine/memixer.h, the volume knobs of the Windows
// sound card. The port only has the one the game uses: 2, of the CD's music.
void MESetVolume(int p_line, float p_volume); // platform/mesdlaudio.cpp

#endif // MEMIXER_H
