/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
#ifndef HIGHSCORESORT_H
#define HIGHSCORESORT_H

// The sort of the high-score lists, in a header of its own: grachtenapp.h
// would bring it into the menus' files, and any new name there moves a load
// in CTrackMenu::Open and CChampionshipMenu::Open.

#include "grachtenapp.h"

// Sorts a high-score list by time, fastest first: a shaker sort that runs
// up and down between the last swaps. ReadTrackHighScores (0x0040c580)
// and CHighScores::Sort inline it. names guessed
inline void SortByTime(CHighScoreEntry** p_first, CHighScoreEntry** p_end) // name guessed
{
    if (p_end - p_first > 1) {
        CHighScoreEntry** bottom = p_first; // name guessed
        CHighScoreEntry** last = p_end - 1; // name guessed
        CHighScoreEntry** top = p_end - 1; // name guessed
        while (bottom < top) {
            CHighScoreEntry** swapped = NULL; // name guessed
            CHighScoreEntry** p;
            for (p = bottom; p < top; p++) {
                CHighScoreEntry* next = p[1]; // name guessed
                CHighScoreEntry* entry = p[0]; // name guessed
                if (next->m_time < entry->m_time) {
                    p[0] = next;
                    p[1] = entry;
                    swapped = p;
                }
            }
            top = swapped;
            swapped = last;
            for (p = top; p > bottom; p--) {
                CHighScoreEntry* entry = p[0]; // name guessed
                CHighScoreEntry* previous = p[-1]; // name guessed
                if (entry->m_time < previous->m_time) {
                    p[-1] = entry;
                    p[0] = previous;
                    swapped = p;
                }
            }
            bottom = swapped;
        }
    }
}

#endif // HIGHSCORESORT_H
