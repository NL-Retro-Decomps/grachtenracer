/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
#include "mixer.h"

#include <math.h>
#include <string.h>

#include <list>
#include <map>

struct Mixer::Lists {
    std::list<Voice> m_voices;
    std::map<std::string, std::weak_ptr<Sound>> m_files;
};

Sound::Sound(int p_rate, int p_channels, const float* p_samples, int p_length)
    : m_rate(p_rate), m_channels(p_channels), m_length(p_length), m_samples(new float[p_channels * p_length])
{
    memcpy(m_samples, p_samples, p_channels * p_length * sizeof(float));
}

Mixer::Mixer() : m_mutex(SDL_CreateMutex()), m_stream(NULL), m_lists(new Lists), m_volume(1.0f), m_musicVolume(1.0f)
{
}

Mixer::~Mixer()
{
    if (m_stream) {
        SDL_DestroyAudioStream(m_stream); // also closes the device
        SDL_QuitSubSystem(SDL_INIT_AUDIO);
    }
    delete m_lists;
    SDL_DestroyMutex(m_mutex);
}

bool Mixer::Open()
{
    if (!SDL_InitSubSystem(SDL_INIT_AUDIO)) {
        return false;
    }
    SDL_AudioSpec spec = {SDL_AUDIO_F32, 2, c_rate};
    m_stream = SDL_OpenAudioDeviceStream(SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK, &spec, Fill, this);
    if (!m_stream) {
        SDL_QuitSubSystem(SDL_INIT_AUDIO);
        return false;
    }
    SDL_ResumeAudioStreamDevice(m_stream);
    return true;
}

void Mixer::Pause(bool p_pause)
{
    if (m_stream) {
        p_pause ? SDL_PauseAudioStreamDevice(m_stream) : SDL_ResumeAudioStreamDevice(m_stream);
    }
}

std::shared_ptr<Sound> Mixer::Load(const std::string& p_path)
{
    std::weak_ptr<Sound>& file = m_lists->m_files[p_path];
    std::shared_ptr<Sound> sound = file.lock();
    if (sound) {
        return sound;
    }
    SDL_AudioSpec from;
    Uint8* data;
    Uint32 size;
    if (!SDL_LoadWAV(p_path.c_str(), &from, &data, &size)) {
        return NULL;
    }
    SDL_AudioSpec to = {SDL_AUDIO_F32, from.channels > 1 ? 2 : 1, from.freq};
    Uint8* converted;
    int convertedSize;
    if (SDL_ConvertAudioSamples(&from, data, (int) size, &to, &converted, &convertedSize)) {
        int length = convertedSize / (int) sizeof(float) / to.channels;
        sound = std::make_shared<Sound>(to.freq, to.channels, (const float*) converted, length);
        file = sound;
        SDL_free(converted);
    }
    SDL_free(data);
    return sound;
}

Voice* Mixer::AddVoice()
{
    Lock();
    m_lists->m_voices.emplace_back();
    Voice* voice = &m_lists->m_voices.back();
    Unlock();
    return voice;
}

void Mixer::RemoveVoice(Voice* p_voice)
{
    Lock();
    for (std::list<Voice>::iterator it = m_lists->m_voices.begin(); it != m_lists->m_voices.end(); ++it) {
        if (&*it == p_voice) {
            m_lists->m_voices.erase(it);
            break;
        }
    }
    Unlock();
}

void Mixer::SetVolume(float p_volume)
{
    Lock();
    m_volume = SDL_clamp(p_volume, 0.0f, 1.0f);
    Unlock();
}

void Mixer::SetMusicVolume(float p_volume)
{
    Lock();
    m_musicVolume = SDL_clamp(p_volume, 0.0f, 1.0f);
    Unlock();
}

void Mixer::MixVoice(Voice& p_voice, float p_volume, float* p_out, int p_frames)
{
    if (!p_voice.m_playing || !p_voice.m_sound || p_voice.m_sound->m_length == 0) {
        p_voice.m_playing = false;
        p_voice.m_started = false;
        return;
    }
    const Sound& sound = *p_voice.m_sound;
    const int length = sound.m_length;
    const float left = p_voice.m_left * p_volume;
    const float right = p_voice.m_right * p_volume;
    if (!p_voice.m_started) {
        p_voice.m_started = true;
        p_voice.m_pitchNow = p_voice.m_pitch;
        p_voice.m_leftNow = left;
        p_voice.m_rightNow = right;
    }
    const float glide = 1.0f / (0.02f * c_rate); // most of the way in 20 ms
    const double rate = (double) sound.m_rate / c_rate;
    const float* samples = sound.m_samples;
    for (int i = 0; i < p_frames; i++) {
        if (p_voice.m_position >= length) {
            if (!p_voice.m_loop) {
                p_voice.m_playing = false;
                p_voice.m_started = false;
                p_voice.m_position = 0.0;
                return;
            }
            p_voice.m_position = fmod(p_voice.m_position, length);
        }
        p_voice.m_pitchNow += (p_voice.m_pitch - p_voice.m_pitchNow) * glide;
        p_voice.m_leftNow += (left - p_voice.m_leftNow) * glide;
        p_voice.m_rightNow += (right - p_voice.m_rightNow) * glide;

        int at = (int) p_voice.m_position;
        int next = at + 1 < length ? at + 1 : p_voice.m_loop ? 0 : at;
        float part = (float) (p_voice.m_position - at);
        if (sound.m_channels == 2) {
            p_out[0] += (samples[at * 2] + (samples[next * 2] - samples[at * 2]) * part) * p_voice.m_leftNow;
            p_out[1] += (samples[at * 2 + 1] + (samples[next * 2 + 1] - samples[at * 2 + 1]) * part) * p_voice.m_rightNow;
        }
        else {
            float value = samples[at] + (samples[next] - samples[at]) * part;
            p_out[0] += value * p_voice.m_leftNow;
            p_out[1] += value * p_voice.m_rightNow;
        }
        p_out += 2;
        p_voice.m_position += rate * p_voice.m_pitchNow;
    }
}

// Many boats together get louder than a sound can be. So everything is made softer by the
// same amount, and what is still too loud is bent, which is less harsh than cutting it off.
static const float c_headroom = 0.5f;

static float Limit(float p_value)
{
    const float knee = 0.8f;
    float size = fabsf(p_value);
    if (size <= knee) {
        return p_value;
    }
    size = knee + (1.0f - knee) * tanhf((size - knee) / (1.0f - knee));
    return p_value < 0.0f ? -size : size;
}

void Mixer::Mix(float* p_out, int p_frames)
{
    memset(p_out, 0, p_frames * 2 * sizeof(float));
    Lock();
    for (Voice& voice : m_lists->m_voices) {
        MixVoice(voice, voice.m_ownVolume ? 1.0f : voice.m_music ? m_musicVolume : m_volume, p_out, p_frames);
    }
    Unlock();
    for (int i = 0; i < p_frames * 2; i++) {
        p_out[i] = Limit(p_out[i] * c_headroom);
    }
}

void SDLCALL Mixer::Fill(void* p_mixer, SDL_AudioStream* p_stream, int p_bytes, int)
{
    float buffer[512 * 2];
    while (p_bytes > 0) {
        static_cast<Mixer*>(p_mixer)->Mix(buffer, 512);
        SDL_PutAudioStreamData(p_stream, buffer, sizeof(buffer));
        p_bytes -= sizeof(buffer);
    }
}
