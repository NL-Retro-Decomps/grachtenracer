/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
#include "movie.h"

#include <stdint.h>
#include <stdio.h>
#include <vector>

#include "pl_mpeg.h" // needs the two above

struct Movie::Decoder {
    std::vector<unsigned char> m_file;
    plm_t* m_video = NULL;
    plm_frame_t* m_frame = NULL; // the picture now; it belongs to m_video
    int m_count = 0;             // of the pictures so far
    double m_rate = 0.0;         // pictures in a second
};

Movie::Movie() : m_decoder(NULL), m_width(0), m_height(0), m_soundLead(0.0), m_over(true)
{
}

Movie::~Movie()
{
    Close();
}

void Movie::Close()
{
    if (m_decoder) {
        plm_destroy(m_decoder->m_video);
        delete m_decoder;
        m_decoder = NULL;
    }
    m_sound.reset();
    m_soundLead = 0.0;
    m_width = 0;
    m_height = 0;
    m_over = true;
}

bool Movie::Open(const std::string& p_path)
{
    Close();
    size_t size = 0;
    void* data = SDL_LoadFile(p_path.c_str(), &size);
    if (!data) {
        return false;
    }
    m_decoder = new Decoder;
    m_decoder->m_file.assign((unsigned char*) data, (unsigned char*) data + size);
    SDL_free(data);

    m_decoder->m_video = plm_create_with_memory(m_decoder->m_file.data(), size, 0);
    plm_t* video = m_decoder->m_video;
    if (!plm_has_headers(video) || plm_get_num_video_streams(video) == 0) {
        Close();
        return false;
    }
    plm_set_audio_enabled(video, 0); // it has a decoder of its own
    m_decoder->m_rate = plm_get_framerate(video);
    m_width = plm_get_width(video);
    m_height = plm_get_height(video);
    // The renderers have no bigger textures.
    if (m_decoder->m_rate <= 0.0 || m_width < 2 || m_height < 2 || m_width > 2048 || m_height > 2048) {
        Close();
        return false;
    }
    m_over = false;
    Advance(0.0);
    if (!m_decoder->m_frame) {
        Close();
        return false;
    }
    ReadSound();
    return true;
}

void Movie::ReadSound()
{
    std::vector<unsigned char>& file = m_decoder->m_file;
    plm_t* audio = plm_create_with_memory(file.data(), file.size(), 0);
    plm_set_video_enabled(audio, 0);
    std::vector<float> samples;
    while (plm_samples_t* part = plm_decode_audio(audio)) {
        samples.insert(samples.end(), part->interleaved, part->interleaved + part->count * 2);
    }
    if (!samples.empty()) {
        m_sound = std::make_shared<Sound>(plm_get_samplerate(audio), 2, samples.data(), (int) samples.size() / 2);
    }
    plm_destroy(audio);

    // The decoders count from the start of their own stream, and those are not the same.
    double picture = PLM_PACKET_INVALID_TS;
    double sound = PLM_PACKET_INVALID_TS;
    plm_buffer_t* buffer = plm_buffer_create_with_memory(file.data(), file.size(), 0);
    plm_demux_t* demux = plm_demux_create(buffer, 1);
    while (picture == PLM_PACKET_INVALID_TS || sound == PLM_PACKET_INVALID_TS) {
        plm_packet_t* packet = plm_demux_decode(demux);
        if (!packet) {
            break;
        }
        if (packet->type == PLM_DEMUX_PACKET_VIDEO_1 && picture == PLM_PACKET_INVALID_TS) {
            picture = packet->pts;
        }
        else if (packet->type == PLM_DEMUX_PACKET_AUDIO_1 && sound == PLM_PACKET_INVALID_TS) {
            sound = packet->pts;
        }
    }
    plm_demux_destroy(demux);
    if (picture != PLM_PACKET_INVALID_TS && sound != PLM_PACKET_INVALID_TS) {
        m_soundLead = picture - sound;
    }
}

bool Movie::Advance(double p_time)
{
    bool changed = false;
    while (!m_over && m_decoder->m_count / m_decoder->m_rate <= p_time) {
        plm_frame_t* frame = plm_decode_video(m_decoder->m_video);
        if (!frame) {
            m_over = true;
            break;
        }
        m_decoder->m_frame = frame;
        m_decoder->m_count++;
        changed = true;
    }
    return changed;
}

void Movie::GetPixels(unsigned char* p_pixels) const
{
    if (m_decoder) {
        plm_frame_to_bgra(m_decoder->m_frame, p_pixels, m_width * 4);
    }
}
