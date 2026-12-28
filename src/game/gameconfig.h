/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
#ifndef GAMECONFIG_H
#define GAMECONFIG_H

#include "decomp.h"
#include "engine/meconfig.h"

// The game's settings: the display and audio choices plus the profile
// and the values of the detail and troubleshooting dialogs. The class name is
// ours; the member names follow the labels in those dialogs (gamestrings.cpp).
class CGameConfig { // SIZE 0x5c
public:
    CGameConfig();
    void UpdateAPI();   // moves m_api between 0 and 1 to follow m_useDirectX5
    int GetViewDistance() const;
    void SetViewDistance(int p_value);
    int GetEffects() const; // 0 in software mode
    void SetEffects(int p_value);
    int GetSceneryDetail() const;
    void SetSceneryDetail(int p_value);
    int GetWaterDetail() const;
    void SetWaterDetail(int p_value);
    int GetTextureDetail() const;
    void SetTextureDetail(int p_value);
    void SetSkipVideos(bool p_value);
    int GetSkipVideos() const; // 1 when m_skipVideos is set or DirectDraw 7 is missing

    // Same value read as a single byte, which is how the game code uses it.
    char GetSkipVideosByte() const { return (char)GetSkipVideos(); }
    bool Load(const char* p_path); // 0x00461e10, the 3DST, AUST and PROP chunks
    void SetDefaults();            // 0x004622d0, CGrachtenApp calls it when Load fails
    bool Save(const char* p_path); // 0x00462020; CGrachtenApp passes "\GrachtenRacer.cfg"

    MEDisplayConfig m_display; // 0x00
    MEAudioConfig m_audio;     // 0x2c
    int m_profile;             // 0x3c, the index of the profile that plays, -1 for none
    bool m_useDirectX5;        // 0x40, instead of DirectX 7
    int m_viewDistance;        // 0x44, 0 to 2, low to high
    int m_effects;             // 0x48, 0 to 2, few to many
    int m_sceneryDetail;       // 0x4c, 0 to 2, low to high; 3 is no scenery
    int m_waterDetail;         // 0x50, 0 to 2, low to high
    int m_textureDetail;       // 0x54, 0 to 2, low to high
    bool m_skipVideos;         // 0x58
};

// The one settings object is CGrachtenApp's member at 0xf8 (theApp.m_config):
// only the application's constructor calls CGameConfig's (0x00461da0).

// The destructor is the compiler's. The exe's copy has the same code as
// MEDisplayConfig's, so the name is a guess between the two.
// FUNCTION: GRACHTEN 0x00404f20
// CGameConfig::~CGameConfig

#endif // GAMECONFIG_H
