/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
#ifndef PORT_RACELOG_H
#define PORT_RACELOG_H

// Writes down a race, to compare the port with the original (see README.md here). This
// file goes into two programs: the port, and a build of src/ with Visual C++ 6.0. Both
// then run the same race: the clock goes on by the same time every frame, the random
// numbers are the same, and the computer or a fixed list of keys steers the boat.

struct RaceLogOptions {
    const char* m_file;
    int m_track;     // 0 for the first
    int m_character; // 0 for the first
    int m_step;      // milliseconds for a frame
    int m_frames;    // so many, and then it is over
    bool m_keys;     // the keys steer, not the computer
    float m_nudge;   // the player starts so many metres to the side
};

// Opens the race, in the place of the first menu. False when that can't be done.
bool RaceLogBegin(const RaceLogOptions& p_options);

// The time the game gets, in the place of GetTickCount.
unsigned long RaceLogTick();

// In the place of MERandomFloat for the drops of spray. When one is made a frame sooner
// or later, by rounding, the other random numbers of the race must stay the same.
float RaceLogSpray(float p_max);

void RaceLogBeforeFrame();
bool RaceLogAfterFrame(); // false when it is over

#endif // PORT_RACELOG_H
