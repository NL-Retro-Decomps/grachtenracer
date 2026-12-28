/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
#include "moviemodule.h"

#include <math.h>

#include "engine/meimage.h"
#include "files.h"
#include "grachtenapp.h"
#include "meframe.h"
#include "mesdlaudio.h"

static MESDLAudioManager* GetManager()
{
    return dynamic_cast<MESDLAudioManager*>(g_audioManager);
}

CMovieModule::CMovieModule(const char* p_file)
    : m_file(p_file), m_voice(NULL), m_picture(NULL), m_time(0.0), m_last(0), m_pressed(false), m_skipped(false)
{
}

CMovieModule::~CMovieModule()
{
    Close();
}

void CMovieModule::Open()
{
    if (theApp.m_config.GetSkipVideosByte()) {
        return;
    }
    // The installer leaves the videos on the CD.
    std::string path = PortFindFile(m_file);
    if (path.empty()) {
        path = PortFindFileOnCD(m_file);
    }
    if (path.empty()) {
        return;
    }
    if (!m_movie.Open(path)) {
        MEDebugPrint("Movie::Could not play %s\n", path.c_str());
        return;
    }
    MakePicture();
    MESDLAudioManager* manager = GetManager();
    if (manager && m_movie.GetSound()) {
        m_voice = manager->m_mixer.AddVoice();
        manager->m_mixer.Lock();
        m_voice->m_ownVolume = true;
        m_voice->m_sound = m_movie.GetSound();
        manager->m_mixer.Unlock();
    }
    m_last = SDL_GetTicks();
}

void CMovieModule::Close()
{
    MESDLAudioManager* manager = GetManager();
    if (manager && m_voice) {
        manager->m_mixer.RemoveVoice(m_voice);
    }
    m_voice = NULL;
    delete m_picture;
    m_picture = NULL;
    m_movie.Close();
}

// The clock moves the video on, and what is heard corrects it: the clock of the sound
// device is a little different, and the sound counts in steps. When the two are far apart
// the sound moves instead. That is also what happens when there is no sound at first, as
// in a browser that waits for a click.
void CMovieModule::KeepTime()
{
    Uint64 now = SDL_GetTicks();
    // The game stands still while its window isn't active, and so does the video.
    m_time += SDL_min((now - m_last) * 0.001, 0.1);
    m_last = now;
    if (!m_voice) {
        return;
    }
    Mixer& mixer = GetManager()->m_mixer;
    const Sound& sound = *m_voice->m_sound;
    double wanted = m_time + m_movie.GetSoundLead();
    if (wanted < 0.0 || wanted * sound.m_rate >= sound.m_length) {
        return; // before it starts, or after its end
    }
    mixer.Lock();
    double difference = m_voice->m_position / sound.m_rate - wanted;
    if (!m_voice->m_playing || fabs(difference) > 0.15) {
        m_voice->m_position = wanted * sound.m_rate;
        m_voice->m_playing = true;
    }
    else {
        m_time += difference * 0.05;
    }
    mixer.Unlock();
}

void CMovieModule::MakePicture()
{
    MEColor* pixels = new MEColor[m_movie.GetWidth() * m_movie.GetHeight()]; // the image deletes it
    m_movie.GetPixels((unsigned char*) pixels);
    MEImage image(m_movie.GetWidth(), m_movie.GetHeight(), pixels, false);
    std::vector<MEImage*> images(1, &image);
    METextureOptions options = {};
    delete m_picture;
    m_picture = g_3dAPI->CreateTexture();
    m_picture->Create(images, options);
}

int CMovieModule::Update()
{
    if (m_skipped || m_movie.IsOver()) {
        return CHOICE_MOVIE_DONE;
    }
    KeepTime();
    if (m_movie.Advance(m_time)) {
        MakePicture();
    }
    if (g_3dAPI->BeginScene()) {
        static_cast<MEFrameAPI*>(g_3dAPI)->DrawPicture(m_picture);
        g_3dAPI->EndScene();
    }
    g_3dAPI->Flip();
    return 0;
}

// A click counts when the button goes up, or the menu that comes next would get it too.
void CMovieModule::HandleEvent(const SDL_Event& p_event)
{
    switch (p_event.type) {
    case SDL_EVENT_KEY_DOWN:
        // Not a key that was held already, for something in the screen before this one.
        if (!p_event.key.repeat) {
            switch (p_event.key.key) {
            case SDLK_SPACE:
            case SDLK_ESCAPE:
            case SDLK_RETURN:
            case SDLK_KP_ENTER:
                m_skipped = true;
                break;
            }
        }
        break;
    case SDL_EVENT_MOUSE_BUTTON_DOWN:
    case SDL_EVENT_JOYSTICK_BUTTON_DOWN:
        m_pressed = true;
        break;
    case SDL_EVENT_MOUSE_BUTTON_UP:
    case SDL_EVENT_JOYSTICK_BUTTON_UP:
        m_skipped = m_skipped || m_pressed;
        break;
    }
}
