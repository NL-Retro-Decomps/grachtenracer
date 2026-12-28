/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
#ifndef PORT_MIXER_H
#define PORT_MIXER_H

#include <SDL3/SDL.h>

#include <memory>
#include <string>

// Mixes the sounds that play and gives them to SDL. It knows nothing of the game;
// mesdlaudio.cpp is what the game sees. The files of the game have other containers than
// the standard ones (compat/vc6.h), so there are none in here.

struct Sound {
    Sound(int p_rate, int p_channels, const float* p_samples, int p_length); // copies them
    ~Sound() { delete[] m_samples; }

    int m_rate;
    int m_channels; // 1 or 2
    int m_length;   // in samples, for each channel
    float* m_samples; // -1 to 1, left and right in turns when there are two

private:
    Sound(const Sound&);
    Sound& operator=(const Sound&);
};

// How a sound plays. Change it only between Lock and Unlock.
struct Voice {
    std::shared_ptr<Sound> m_sound; // may be empty
    bool m_playing = false;
    bool m_loop = false;
    bool m_music = false; // follows the volume of the music, not of the effects
    bool m_ownVolume = false; // follows neither: that of a video
    double m_position = 0.0; // in samples
    float m_pitch = 1.0f;
    float m_left = 1.0f;
    float m_right = 1.0f;

private:
    friend class Mixer;
    // What is heard now. It moves to what is asked, so that nothing clicks.
    bool m_started = false;
    float m_pitchNow = 1.0f;
    float m_leftNow = 0.0f;
    float m_rightNow = 0.0f;
};

class Mixer {
public:
    static const int c_rate = 48000;

    Mixer();
    ~Mixer();

    bool Open(); // starts the sound device; false when there is none
    void Pause(bool p_pause);

    // A .wav file; empty when it can't be read. The same file is read only once
    // while something uses it.
    std::shared_ptr<Sound> Load(const std::string& p_path);

    Voice* AddVoice();
    void RemoveVoice(Voice* p_voice);
    void Lock() { SDL_LockMutex(m_mutex); }
    void Unlock() { SDL_UnlockMutex(m_mutex); }

    void SetVolume(float p_volume); // of all but the music
    float GetVolume() const { return m_volume; }
    void SetMusicVolume(float p_volume);

    void Mix(float* p_out, int p_frames); // left and right in turns; the device calls it

private:
    static void SDLCALL Fill(void* p_mixer, SDL_AudioStream* p_stream, int p_bytes, int p_total);
    void MixVoice(Voice& p_voice, float p_volume, float* p_out, int p_frames);

    SDL_Mutex* m_mutex;
    SDL_AudioStream* m_stream;
    struct Lists;
    Lists* m_lists;
    float m_volume;
    float m_musicVolume;
};

#endif // PORT_MIXER_H
