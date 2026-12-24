#include "music.h"

// The port's version of src/game/music.cpp. The original plays the tracks of the
// CD; there is no music here yet.

CMusic::CMusic() : m_deviceId(0), m_from(0), m_length(0)
{
}

CMusic::~CMusic()
{
}

bool CMusic::Load(int)
{
    return false;
}

bool CMusic::Open(char, int)
{
    return false;
}

bool CMusic::Play()
{
    return false;
}

void CMusic::Stop()
{
}

bool CMusic::IsPlaying()
{
    return false;
}
