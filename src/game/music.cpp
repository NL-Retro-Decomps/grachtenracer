#include "music.h"

#include <windows.h>
#include <mmsystem.h>

DECOMP_SIZE_ASSERT(CMusic, 0x0c)

// FUNCTION: GRACHTEN 0x0048abe0
CMusic::CMusic() : m_deviceId(0), m_unk0x04(0), m_unk0x08(0)
{
}

// FUNCTION: GRACHTEN 0x0048abf0
CMusic::~CMusic()
{
    if (m_deviceId) {
        MCI_GENERIC_PARMS stopParms;
        MCI_GENERIC_PARMS closeParms;

        mciSendCommand(m_deviceId, MCI_STOP, 0, (DWORD) &stopParms);
        m_unk0x04 = 0;
        m_unk0x08 = 0;
        mciSendCommand(m_deviceId, MCI_CLOSE, 0, (DWORD) &closeParms);
        m_deviceId = 0;
    }
}

// STUB: GRACHTEN 0x0048ac40
void CMusic::Load(int p_track)
{
    // TODO
}

// STUB: GRACHTEN 0x0048adf0
void CMusic::Play()
{
    // TODO
}

// STUB: GRACHTEN 0x0048ae50
bool CMusic::IsPlaying()
{
    // TODO
    return false;
}
