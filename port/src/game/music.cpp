/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
#include "music.h"

#include <stdio.h>
#include <string>

#include "files.h"
#include "mesdlaudio.h"

// The port's version of src/game/music.cpp. The original plays the audio tracks of the
// CD. Here they are files next to the Media folder: Music\Track02.wav and so on, with
// the number that the track has on the CD. Without them there is no music, as in the
// original without the CD.

static MESDLAudioManager* GetManager()
{
    return dynamic_cast<MESDLAudioManager*>(g_audioManager);
}

// The one that plays. m_deviceId says which CMusic it is of, as the CD drive has only one.
static Voice* g_voice;
static unsigned int g_lastId;

CMusic::CMusic() : m_deviceId(0), m_from(0), m_length(0)
{
}

CMusic::~CMusic()
{
    Stop();
}

bool CMusic::Load(int p_track)
{
    Stop();
    MESDLAudioManager* manager = GetManager();
    if (!manager) {
        return false;
    }
    char name[32];
    sprintf(name, "C:\\Music\\Track%02d.wav", p_track);
    std::string path = PortFindFile(name);
    std::shared_ptr<Sound> sound;
    if (!path.empty()) {
        sound = manager->m_mixer.Load(path);
    }
    if (!sound) {
        return false;
    }
    if (g_voice) {
        manager->m_mixer.RemoveVoice(g_voice);
    }
    g_voice = manager->m_mixer.AddVoice();
    manager->m_mixer.Lock();
    g_voice->m_music = true;
    g_voice->m_sound = sound;
    manager->m_mixer.Unlock();
    m_deviceId = ++g_lastId;
    return true;
}

bool CMusic::Open(char, int p_track)
{
    return Load(p_track);
}

bool CMusic::Play()
{
    MESDLAudioManager* manager = GetManager();
    if (!manager || !g_voice || m_deviceId != g_lastId) {
        return false;
    }
    manager->m_mixer.Lock();
    g_voice->m_position = 0.0;
    g_voice->m_playing = true;
    manager->m_mixer.Unlock();
    return true;
}

// Also lets go of the track, which is big.
void CMusic::Stop()
{
    MESDLAudioManager* manager = GetManager();
    if (manager && g_voice && m_deviceId == g_lastId) {
        manager->m_mixer.RemoveVoice(g_voice);
        g_voice = NULL;
    }
    m_deviceId = 0;
}

bool CMusic::IsPlaying()
{
    MESDLAudioManager* manager = GetManager();
    if (!manager || !g_voice || m_deviceId != g_lastId) {
        return false;
    }
    manager->m_mixer.Lock();
    bool playing = g_voice->m_playing;
    manager->m_mixer.Unlock();
    return playing;
}
