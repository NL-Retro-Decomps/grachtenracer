/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
#ifndef MEMIXER_H
#define MEMIXER_H

#include <afx.h>
#include <mmsystem.h>
#include <new>

#include "decomp.h"

// One control of one line of the sound card's mixer, opened for as long as
// the object lives. The volume functions below make one on the stack. Class
// and member names guessed; the "MIXER:" messages come from Open.
class MEMixerLine { // SIZE 0x158
public:
    MEMixerLine() : m_mixer(NULL) { memset(&m_details, 0, sizeof(m_details)); }
    // The original keeps an out-of-line copy for the exception handlers.
    // FUNCTION: GRACHTEN 0x004720c0
    ~MEMixerLine() { Close(); }

    void Close() // name guessed
    {
        if (m_mixer) {
            mixerClose(m_mixer);
        }
        m_mixer = NULL;
        delete m_details.paDetails;
        m_details.paDetails = NULL;
    }

    // p_source 0x100b means the destination line itself.
    bool Open(DWORD p_destination, DWORD p_source, DWORD p_controlType); // name guessed
    float GetValue(int p_channel);                                       // name guessed: 0 to 1
    void SetValue(int p_channel, float p_value);                         // name guessed

    int GetChannels() const { return m_details.cChannels; } // name guessed

    HMIXER m_mixer;                // 0x00
    MIXERLINE m_line;              // 0x04
    MIXERCONTROL m_control;        // 0xac
    MIXERCONTROLDETAILS m_details; // 0x140
};

// The volume and mute of the lines in g_mixerLines, 0 to 1. names guessed
float MEGetVolume(int p_line);
void MESetVolume(int p_line, float p_volume);
bool MEIsMuted(int p_line);
void MESetMuted(int p_line, bool p_muted);

#endif // MEMIXER_H
