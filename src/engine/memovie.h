/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
#ifndef MEMOVIE_H
#define MEMOVIE_H

#include <afx.h>
#include <ddraw.h> // after afx.h, which MFC wants first
#include <mmsystem.h> // WAVEFORMATEX, which amstream.h needs
#include <mmstream.h>
#include <amstream.h>
#include <ddstream.h>

#include "decomp.h"

// Plays a video file through DirectShow's multimedia streams and draws its
// frames on the 3D API's back buffer. The error messages call it "MEMovie2";
// that class name and all member names are guesses.
// SIZE 0x34
class MEMovie {
public:
    MEMovie();
    ~MEMovie();

    BOOL Open(const char* p_file);
    void Close();              // name guessed
    BOOL Update();             // name guessed: draws the next frame
    BOOL Play();               // name guessed: from the start

    BOOL m_open;                             // 0x00, name guessed
    BOOL m_playing;                          // 0x04, name guessed
    RECT m_rect;                             // 0x08, name guessed
    IUnknown* m_unk0x18;                     // 0x18
    IAMMultiMediaStream* m_stream;           // 0x1c, name guessed
    IMediaStream* m_mediaStream;             // 0x20, name guessed
    IDirectDrawMediaStream* m_videoStream;   // 0x24, name guessed
    IDirectDrawStreamSample* m_sample;       // 0x28, name guessed
    IDirectDrawSurface* m_sampleSurface;     // 0x2c, name guessed
    IDirectDrawSurface* m_surface;           // 0x30, name guessed
};

#endif // MEMOVIE_H
