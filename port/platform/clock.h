/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
#ifndef PORT_CLOCK_H
#define PORT_CLOCK_H

// The clock of the game, in milliseconds.
unsigned long PortGetTickCount();

// From now on the clock says what p_clock says; NULL for the real time.
void PortSetClock(unsigned long (*p_clock)());

// The random numbers of Visual C++: 0 to 32767, the same after the same seed.
int PortRandom();
void PortSetRandomSeed(unsigned int p_seed);

#endif // PORT_CLOCK_H
