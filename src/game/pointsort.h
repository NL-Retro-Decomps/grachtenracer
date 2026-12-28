/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
#ifndef POINTSORT_H
#define POINTSORT_H

#include "objectlist.h"

// Sort by signed points, highest first. As in SortByTime, each pass
// narrows the remaining range to the last pair that changed places.
// names guessed
inline void SortByPoints(CObjectEntry** p_first, CObjectEntry** p_end) // name guessed
{
    if (p_end - p_first > 1) {
        CObjectEntry** bottom = p_first; // name guessed
        CObjectEntry** last = p_end - 1; // name guessed
        CObjectEntry** top = p_end - 1; // name guessed
        while (bottom < top) {
            CObjectEntry** swapped = NULL; // name guessed
            CObjectEntry** p;
            for (p = bottom; p < top; p++) {
                CObjectEntry* next = p[1]; // name guessed
                CObjectEntry* entry = p[0]; // name guessed
                if ((long) next->m_raceWords[7] > (long) entry->m_raceWords[7]) {
                    p[0] = next;
                    p[1] = entry;
                    swapped = p;
                }
            }
            top = swapped;
            swapped = last;
            for (p = top; p > bottom; p--) {
                CObjectEntry* previous = p[-1]; // name guessed
                CObjectEntry* entry = p[0]; // name guessed
                if ((long) entry->m_raceWords[7] > (long) previous->m_raceWords[7]) {
                    p[-1] = entry;
                    p[0] = previous;
                    swapped = p;
                }
            }
            bottom = swapped;
        }
    }
}

#endif
