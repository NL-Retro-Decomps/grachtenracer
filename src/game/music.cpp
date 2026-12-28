/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
#include "music.h"

#include <windows.h>
#include <mmsystem.h>
#include <stdio.h>
#include <istream> // The MCI player has the same VC6 stream initializer as the engine audio modules.

DECOMP_SIZE_ASSERT(CMusic, 0x0c)

// FUNCTION: GRACHTEN 0x0048abe0
CMusic::CMusic() : m_deviceId(0), m_from(0), m_length(0)
{
}

// FUNCTION: GRACHTEN 0x0048abf0
CMusic::~CMusic()
{
    if (m_deviceId) {
        MCI_GENERIC_PARMS stopParms;
        MCI_GENERIC_PARMS closeParms;

        mciSendCommand(m_deviceId, MCI_STOP, 0, (DWORD) &stopParms);
        m_from = 0;
        m_length = 0;
        mciSendCommand(m_deviceId, MCI_CLOSE, 0, (DWORD) &closeParms);
        m_deviceId = 0;
    }
}

// FUNCTION: GRACHTEN 0x0048ac40
bool CMusic::Load(int p_track)
{
    for (char drive = 'C'; drive < 'Z'; drive++) {
        if (Open(drive, p_track)) {
            return true;
        }
    }
    return false;
}

// FUNCTION: GRACHTEN 0x0048ac80
bool CMusic::Open(char p_drive, int p_track)
{
    if (m_deviceId) {
        MCI_GENERIC_PARMS stopParms;
        MCI_GENERIC_PARMS closeParms;

        mciSendCommand(m_deviceId, MCI_STOP, 0, (DWORD) &stopParms);
        m_from = 0;
        m_length = 0;
        mciSendCommand(m_deviceId, MCI_CLOSE, 0, (DWORD) &closeParms);
        m_deviceId = 0;
    }

    char drive[4];
    sprintf(drive, "%c:", p_drive);

    MCI_OPEN_PARMS openParms;
    openParms.lpstrDeviceType = (LPCSTR) MCI_DEVTYPE_CD_AUDIO;
    openParms.lpstrElementName = drive;
    if (mciSendCommand(0, MCI_OPEN, MCI_OPEN_TYPE | MCI_OPEN_TYPE_ID | MCI_OPEN_ELEMENT, (DWORD) &openParms)) {
        return false;
    }
    m_deviceId = openParms.wDeviceID;

    MCI_SET_PARMS setParms;
    setParms.dwTimeFormat = MCI_FORMAT_MILLISECONDS;
    if (mciSendCommand(m_deviceId, MCI_SET, MCI_SET_TIME_FORMAT, (DWORD) &setParms)) {
        return false;
    }

    MCI_STATUS_PARMS statusParms;
    statusParms.dwItem = MCI_STATUS_POSITION;
    statusParms.dwTrack = p_track;
    if (mciSendCommand(m_deviceId, MCI_STATUS, MCI_STATUS_ITEM | MCI_TRACK, (DWORD) &statusParms)) {
        return false;
    }
    m_from = statusParms.dwReturn;

    statusParms.dwItem = MCI_STATUS_LENGTH;
    if (mciSendCommand(m_deviceId, MCI_STATUS, MCI_STATUS_ITEM | MCI_TRACK, (DWORD) &statusParms)) {
        return false;
    }
    m_length = statusParms.dwReturn;

    statusParms.dwItem = MCI_CDA_STATUS_TYPE_TRACK;
    if (mciSendCommand(m_deviceId, MCI_STATUS, MCI_STATUS_ITEM | MCI_TRACK, (DWORD) &statusParms)) {
        return false;
    }
    if (statusParms.dwReturn != MCI_CDA_TRACK_AUDIO) {
        return false;
    }
    return true;
}

// FUNCTION: GRACHTEN 0x0048adf0
bool CMusic::Play()
{
    if (!m_deviceId) {
        return false;
    }

    MCI_PLAY_PARMS playParms;
    playParms.dwFrom = m_from;
    playParms.dwTo = m_from + m_length;
    return mciSendCommand(m_deviceId, MCI_PLAY, MCI_FROM | MCI_TO, (DWORD) &playParms) == 0;
}

// FUNCTION: GRACHTEN 0x0048ae30
void CMusic::Stop()
{
    if (m_deviceId) {
        MCI_GENERIC_PARMS stopParms;
        mciSendCommand(m_deviceId, MCI_STOP, 0, (DWORD) &stopParms);
    }
}

// FUNCTION: GRACHTEN 0x0048ae50
bool CMusic::IsPlaying()
{
    if (!m_deviceId) {
        return false;
    }

    MCI_STATUS_PARMS statusParms;
    statusParms.dwItem = MCI_STATUS_MODE;
    if (mciSendCommand(m_deviceId, MCI_STATUS, MCI_STATUS_ITEM, (DWORD) &statusParms)) {
        return false;
    }
    return statusParms.dwReturn == MCI_MODE_PLAY;
}
