#ifndef MECONFIG_H
#define MECONFIG_H

#include <afx.h>

#include "decomp.h"

// The display choices the video dialog and the game's settings keep: which 3D
// API, the screen mode, the device and the OpenGL library. The functions are in
// engine/medisplayconfig.cpp. All names guessed.
// The 3D APIs m_api chooses from, in the order of CreateAPI's switch. names
// guessed
enum MEAPIType {
    ME_API_D3D,     // MED3D
    ME_API_DX5,     // MEDX5
    ME_API_OPENGL,  // MEOpenGL
    ME_API_GENESIS, // MEGenesis
    ME_API_GDI      // MEGDI
};

struct MEDisplayConfig { // SIZE 0x2c
    MEDisplayConfig();
    bool HasNoAPI() const; // name guessed: true when m_api is not one of the three APIs
    void CreateAPI(HWND p_hwnd); // name guessed: makes the chosen 3D API, falling back to others

    int m_api;           // 0x00, name guessed
    int m_width;         // 0x04, name guessed
    int m_height;        // 0x08, name guessed
    int m_bitDepth;      // 0x0c, name guessed
    bool m_unk0x10;      // 0x10
    GUID m_device;       // 0x14, name guessed
    CString m_glLibrary; // 0x24, name guessed: "opengl32.dll"
    bool m_unk0x28;      // 0x28
    bool m_unk0x29;      // 0x29
};

// The audio choices the audio dialog and the game's settings keep. The
// constructor is in engine/audio/meaudioconfig.cpp. All names guessed.
struct MEAudioConfig { // SIZE 0x10
    MEAudioConfig();
    void CreateManager(HWND p_hwnd, const char* p_configFile); // name guessed: makes the audio manager the choices ask for

    int m_unk0x00;   // 0x00
    int m_unk0x04;   // 0x04
    float m_unk0x08; // 0x08
    float m_unk0x0c; // 0x0c
};

// The readers of the 3DST and AUST chunks, in engine/iffids/ids_0047c510.cpp
// and engine/iffids/ids_00474ba0.cpp. names guessed
class CGameInfoParams;
class CGameInfoFile;
void ReadDisplayConfig(CGameInfoParams& p_params, CGameInfoFile& p_file, MEDisplayConfig* p_config); // 0x0047c9d0
void ReadAudioConfig(CGameInfoParams& p_params, CGameInfoFile& p_file, MEAudioConfig* p_config);     // 0x00475020

#endif // MECONFIG_H
