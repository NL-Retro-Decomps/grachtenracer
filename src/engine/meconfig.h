/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
#ifndef MECONFIG_H
#define MECONFIG_H

#include <afx.h>

#include "decomp.h"

// The display choices the video dialog and the game's settings keep: which 3D
// API, the screen mode, the device and the OpenGL library. The functions are in
// engine/medisplayconfig.cpp.
// The 3D APIs m_api chooses from, in the order of CreateAPI's switch.
enum MEAPIType {
    ME_API_D3D,     // MED3D
    ME_API_DX5,     // MEDX5
    ME_API_OPENGL,  // MEOpenGL
    ME_API_GENESIS, // MEGenesis
    ME_API_GDI      // MEGDI
};

struct MEDisplayConfig { // SIZE 0x2c
    MEDisplayConfig();
    bool IsSoftwareMode() const; // true when m_api is not Direct3D or OpenGL
    void CreateAPI(HWND p_hwnd); // makes the chosen 3D API, falling back to others

    int m_api;              // 0x00
    int m_width;            // 0x04
    int m_height;           // 0x08
    int m_bitDepth;         // 0x0c
    bool m_windowed;        // 0x10
    GUID m_device;          // 0x14
    CString m_glLibrary;    // 0x24, "opengl32.dll"
    bool m_no8BitTextures; // 0x28, the 16-bit format instead
    bool m_noMipMapping;    // 0x29
};

// The audio choices the audio dialog and the game's settings keep. The
// constructor is in engine/audio/meaudioconfig.cpp.
struct MEAudioConfig { // SIZE 0x10
    MEAudioConfig();
    void CreateManager(HWND p_hwnd, const char* p_configFile); // makes the audio manager the choices ask for

    int m_driver;          // 0x00, 0 is no sound, 1 is A3D
    int m_voices;          // 0x04, how many sounds play at once
    float m_musicVolume;   // 0x08, 0 to 1, of the CD
    float m_effectsVolume; // 0x0c, 0 to 1
};

// The readers of the 3DST and AUST chunks, in engine/iffids/ids_0047c510.cpp
// and engine/iffids/ids_00474ba0.cpp.
class MEIFFReader;
class MEIFFReadChunk;
void ReadDisplayConfig(MEIFFReader& p_reader, MEIFFReadChunk& p_chunk, MEDisplayConfig* p_config); // 0x0047c9d0
void ReadAudioConfig(MEIFFReader& p_reader, MEIFFReadChunk& p_chunk, MEAudioConfig* p_config);     // 0x00475020

#endif // MECONFIG_H
