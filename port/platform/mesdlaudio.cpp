/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
#include "mesdlaudio.h"

#include <math.h>
#include <string.h>

#include "engine/memixer.h"
#include "engine/meutil.h"
#include "files.h"

MESDLListener::MESDLListener() : m_position(0.0f, 0.0f, 0.0f), m_right(1.0f, 0.0f, 0.0f), m_velocity(0.0f, 0.0f, 0.0f)
{
}

void MESDLListener::SetPosition(float p_x, float p_y, float p_z)
{
    m_position = MEVector3(p_x, p_y, p_z);
}

// The game's coordinates are left-handed: up x front is right.
void MESDLListener::SetOrientation(float p_frontX, float p_frontY, float p_frontZ, float p_upX, float p_upY, float p_upZ)
{
    m_right = MEVector3(p_upY * p_frontZ - p_upZ * p_frontY, p_upZ * p_frontX - p_upX * p_frontZ,
                        p_upX * p_frontY - p_upY * p_frontX);
}

void MESDLListener::SetVelocity(float p_x, float p_y, float p_z)
{
    m_velocity = MEVector3(p_x, p_y, p_z);
}

MESDLAudioManager::MESDLAudioManager(const char* p_configFile) : MEAudioManager(p_configFile)
{
    m_updateTimer = 0; // the original leaves it as it is
    m_volumeBeforeMute = 1.0f;
    m_ready = m_mixer.Open();
    if (!m_ready) {
        MEDebugPrint("SDLAudio::No sound: %s\n", SDL_GetError());
    }
    delete g_audioManager;
    g_audioManager = this;
}

MESDLAudioManager::~MESDLAudioManager()
{
    DeleteSources();
}

CString MESDLAudioManager::GetName()
{
    return "SDL Audiomanager";
}

MEListener* MESDLAudioManager::GetListener()
{
    if (!m_listener) {
        m_listener = new MESDLListener;
    }
    return m_listener;
}

void MESDLAudioManager::SetVolume(float p_volume)
{
    m_mixer.SetVolume(p_volume);
}

float MESDLAudioManager::GetVolume()
{
    return m_mixer.GetVolume();
}

void MESDLAudioManager::Flush()
{
    const MESDLListener& listener = *static_cast<MESDLListener*>(GetListener());
    for (unsigned int i = 0; i < m_sources.size(); i++) {
        if (MESDL3DAudioSource* source = dynamic_cast<MESDL3DAudioSource*>(m_sources[i])) {
            source->Place(listener);
        }
    }
}

ME3DAudioSource* MESDLAudioManager::Create3DSource(const char* p_name, MEObject* p_object)
{
    return new MESDL3DAudioSource(m_mixer, p_name, p_object);
}

ME3DAudioSource* MESDLAudioManager::Clone3DSource(ME3DAudioSource* p_source, MEObject* p_object)
{
    return new MESDL3DAudioSource(static_cast<MESDL3DAudioSource*>(p_source), p_object);
}

// The mixer reads a file at once, so it is all the same whether it was to be streamed.
MEStereoAudioSource* MESDLAudioManager::CreateStereoSource(const char* p_name, MEObject* p_object, bool)
{
    return new MESDLStereoAudioSource(m_mixer, p_name, p_object);
}

MEStereoAudioSource* MESDLAudioManager::CloneStereoSource(MEStereoAudioSource* p_source, MEObject* p_object)
{
    return new MESDLStereoAudioSource(static_cast<MESDLStereoAudioSource*>(p_source), p_object);
}

void MESetVolume(int, float p_volume)
{
    if (MESDLAudioManager* manager = dynamic_cast<MESDLAudioManager*>(g_audioManager)) {
        manager->m_mixer.SetMusicVolume(p_volume);
    }
}

MESDLVoice::MESDLVoice(Mixer& p_mixer) : m_mixer(p_mixer), m_voice(p_mixer.AddVoice())
{
}

MESDLVoice::~MESDLVoice()
{
    m_mixer.RemoveVoice(m_voice);
}

void MESDLVoice::Load(const CString& p_name)
{
    std::string path = PortFindFile(p_name);
    std::shared_ptr<Sound> sound;
    if (!path.empty()) {
        sound = m_mixer.Load(path);
    }
    if (!sound) {
        MEDebugPrint("SDLAudio::Could not load %s\n", (const char*) p_name);
    }
    m_mixer.Lock();
    m_voice->m_playing = false;
    m_voice->m_position = 0.0;
    m_voice->m_sound.swap(sound);
    m_mixer.Unlock();
}

void MESDLVoice::SetPitch(float p_pitch)
{
    m_mixer.Lock();
    m_voice->m_pitch = SDL_clamp(p_pitch, 0.0f, 8.0f);
    m_mixer.Unlock();
}

// What plays already goes on. What was stopped goes on where it was: the game calls
// Rewind when it wants the start.
void MESDLVoice::Play(bool p_loop)
{
    m_mixer.Lock();
    m_voice->m_playing = m_voice->m_sound != NULL;
    m_voice->m_loop = p_loop;
    m_mixer.Unlock();
}

bool MESDLVoice::IsPlaying()
{
    m_mixer.Lock();
    bool playing = m_voice->m_playing;
    m_mixer.Unlock();
    return playing;
}

void MESDLVoice::Stop()
{
    m_mixer.Lock();
    m_voice->m_playing = false;
    m_mixer.Unlock();
}

void MESDLVoice::SetPlayTime(float p_seconds)
{
    m_mixer.Lock();
    if (m_voice->m_sound) {
        m_voice->m_position = SDL_max(p_seconds, 0.0f) * m_voice->m_sound->m_rate;
    }
    m_mixer.Unlock();
}

MESDLStereoAudioSource::MESDLStereoAudioSource(Mixer& p_mixer, const char* p_name, MEObject* p_object)
    : MEStereoAudioSource(p_name, p_object), m_voice(p_mixer), m_volume(1.0f), m_left(1.0f), m_right(1.0f)
{
    if (p_name) {
        SetName(GetName());
    }
}

MESDLStereoAudioSource::MESDLStereoAudioSource(MESDLStereoAudioSource* p_source, MEObject* p_object)
    : MEStereoAudioSource(p_source, p_object), m_voice(p_source->m_voice.m_mixer), m_volume(1.0f), m_left(1.0f),
      m_right(1.0f)
{
    m_voice.m_voice->m_sound = p_source->m_voice.m_voice->m_sound;
}

bool MESDLStereoAudioSource::SetName(const char* p_name)
{
    MEAudioSource::SetName(p_name);
    m_voice.Load(GetName());
    return m_voice.m_voice->m_sound != NULL;
}

void MESDLStereoAudioSource::Place()
{
    m_voice.m_mixer.Lock();
    m_voice.m_voice->m_left = m_volume * m_left;
    m_voice.m_voice->m_right = m_volume * m_right;
    m_voice.m_mixer.Unlock();
}

void MESDLStereoAudioSource::SetVolume(float p_volume)
{
    m_volume = p_volume;
    Place();
}

void MESDLStereoAudioSource::SetPan(float p_left, float p_right)
{
    m_left = SDL_clamp(p_left, 0.0f, 1.0f);
    m_right = SDL_clamp(p_right, 0.0f, 1.0f);
    Place();
}

MESDL3DAudioSource::MESDL3DAudioSource(Mixer& p_mixer, const char* p_name, MEObject* p_object)
    : ME3DAudioSource(p_name, p_object), m_voice(p_mixer), m_position(0.0f, 0.0f, 0.0f), m_velocity(0.0f, 0.0f, 0.0f),
      m_volume(1.0f), m_pitch(1.0f), m_dopplerScale(1.0f), m_distanceScale(1.0f), m_min(1.0f), m_max(5000.0f),
      m_audible(true)
{
    if (p_name) {
        SetName(GetName());
    }
}

MESDL3DAudioSource::MESDL3DAudioSource(MESDL3DAudioSource* p_source, MEObject* p_object)
    : ME3DAudioSource(p_source, p_object), m_voice(p_source->m_voice.m_mixer), m_position(0.0f, 0.0f, 0.0f),
      m_velocity(0.0f, 0.0f, 0.0f), m_volume(1.0f), m_pitch(1.0f), m_dopplerScale(1.0f), m_distanceScale(1.0f),
      m_min(1.0f), m_max(5000.0f), m_audible(true)
{
    m_voice.m_voice->m_sound = p_source->m_voice.m_voice->m_sound;
}

bool MESDL3DAudioSource::SetName(const char* p_name)
{
    MEAudioSource::SetName(p_name);
    m_voice.Load(GetName());
    return m_voice.m_voice->m_sound != NULL;
}

void MESDL3DAudioSource::SetPosition(float p_x, float p_y, float p_z)
{
    m_position = MEVector3(p_x, p_y, p_z);
}

void MESDL3DAudioSource::SetVelocity(float p_x, float p_y, float p_z)
{
    m_velocity = MEVector3(p_x, p_y, p_z);
}

void MESDL3DAudioSource::SetMinMaxDistance(float p_min, float p_max, bool p_audible)
{
    m_min = p_min;
    m_max = p_max;
    m_audible = p_audible;
}

// The manager places the sounds only now and then. A new one can't wait for that.
void MESDL3DAudioSource::Play(bool p_loop)
{
    if (!IsPlaying()) {
        Update();
        Place(*static_cast<MESDLListener*>(g_audioManager->GetListener()));
    }
    m_voice.Play(p_loop);
}

// How A3D did this isn't known in detail. This is the usual way: half as loud at twice
// the distance, which the distance scale makes slower or faster; a shift in pitch by the
// speeds along the line between the two; and left and right by the angle.
void MESDL3DAudioSource::Place(const MESDLListener& p_listener)
{
    const float speedOfSound = 343.0f;
    MEVector3 way = m_position - p_listener.m_position;
    float distance = sqrtf(way.Dot(way));

    float loudness = m_volume;
    if (distance > m_max && !m_audible) {
        loudness = 0.0f;
    }
    else {
        float heard = SDL_clamp(distance, m_min, m_max);
        loudness *= m_min / (m_min + m_distanceScale * (heard - m_min));
    }

    float side = 0.0f; // -1 left, 1 right
    float shift = 1.0f;
    if (distance > 0.001f) {
        MEVector3 direction = way * (1.0f / distance);
        side = direction.Dot(p_listener.m_right) * SDL_min(distance, 1.0f);
        float limit = 0.5f * speedOfSound;
        float listener = SDL_clamp(p_listener.m_velocity.Dot(direction) * m_dopplerScale, -limit, limit);
        float source = SDL_clamp(m_velocity.Dot(direction) * m_dopplerScale, -limit, limit);
        shift = (speedOfSound + listener) / (speedOfSound + source);
    }
    // The other ear always hears something too.
    float angle = (SDL_clamp(side, -1.0f, 1.0f) * 0.8f + 1.0f) * (SDL_PI_F / 4.0f);

    m_voice.m_mixer.Lock();
    m_voice.m_voice->m_left = loudness * SDL_min(1.0f, SDL_sqrtf(2.0f) * cosf(angle));
    m_voice.m_voice->m_right = loudness * SDL_min(1.0f, SDL_sqrtf(2.0f) * sinf(angle));
    m_voice.m_voice->m_pitch = SDL_clamp(m_pitch * shift, 0.0f, 8.0f);
    m_voice.m_mixer.Unlock();
}
