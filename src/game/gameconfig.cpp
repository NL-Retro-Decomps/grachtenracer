/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
#include "gameconfig.h"
#include "engine/me3dapi.h"
#include "engine/med3denum.h"

// In engine/mecpu.cpp.
int MEGetCPUInfo(int p_which);
unsigned int MEGetCPUSpeed();

DECOMP_SIZE_ASSERT(CGameConfig, 0x5c)

// FUNCTION: GRACHTEN 0x00461da0
CGameConfig::CGameConfig()
{
    m_viewDistance = 1;
    m_effects = 1;
    m_sceneryDetail = 1;
    m_waterDetail = 1;
    m_textureDetail = 1;
    m_profile = -1;
    m_useDirectX5 = false;
    m_skipVideos = false;
}

// Picks settings the machine can run: 640x480 on a hardware device, else
// 320x240 in software, and the detail levels from the processor and its
// speed.
// FUNCTION: GRACHTEN 0x004622d0
void CGameConfig::SetDefaults()
{
    bool hardware = false;
    EnumerateDevices();
    if (GetFirstDriver() != NULL) {
        for (DdDeviceData* device = GetFirstDriver()->m_firstDevice; device != NULL; device = device->m_next) {
            if (device->m_hardware != 0) {
                hardware = true;
                break;
            }
        }
    }
    if (!hardware) {
        m_display.m_api = 3;
        m_display.m_width = 320;
        m_display.m_height = 240;
    }
    else {
        m_display.m_api = 0;
        m_display.m_width = 640;
        m_display.m_height = 480;
    }
    m_display.m_bitDepth = 16;
    m_display.m_windowed = false;
    m_audio.m_driver = 1;
    m_audio.m_voices = 12;
    m_audio.m_musicVolume = 1.0f;
    m_audio.m_effectsVolume = 1.0f;
    int detail = 0;
    if (hardware) {
        switch (MEGetCPUInfo(1)) {
        case 4:
        case 12:
        case 13:
            detail = MEGetCPUSpeed() < 300 ? 0 : 1;
            break;
        case 5:
        case 6:
        case 7:
        case 14:
        case 15:
            detail = MEGetCPUSpeed() < 400 ? 1 : 2;
            break;
        }
    }
    switch (detail) {
    case 0:
        m_viewDistance = 0;
        m_effects = 0;
        m_sceneryDetail = 0;
        m_waterDetail = 0;
        m_textureDetail = 1;
        break;
    case 1:
        m_viewDistance = 1;
        m_effects = 1;
        m_sceneryDetail = 1;
        m_waterDetail = 1;
        m_textureDetail = 1;
        break;
    case 2:
        m_viewDistance = 2;
        m_effects = 2;
        m_sceneryDetail = 2;
        m_waterDetail = 2;
        m_textureDetail = 1;
        break;
    }
}

// FUNCTION: GRACHTEN 0x004623f0
void CGameConfig::UpdateAPI()
{
    if (m_useDirectX5) {
        if (m_display.m_api == 0) {
            m_display.m_api = 1;
        }
    }
    else {
        if (m_display.m_api == 1) {
            m_display.m_api = 0;
        }
    }
}

// FUNCTION: GRACHTEN 0x00462410
int CGameConfig::GetViewDistance() const
{
    return m_viewDistance;
}

// FUNCTION: GRACHTEN 0x00462420
void CGameConfig::SetViewDistance(int p_value)
{
    m_viewDistance = p_value;
}

// FUNCTION: GRACHTEN 0x00462430
int CGameConfig::GetEffects() const
{
    if (m_display.IsSoftwareMode()) {
        return 0;
    }
    return m_effects;
}

// FUNCTION: GRACHTEN 0x00462450
void CGameConfig::SetEffects(int p_value)
{
    m_effects = p_value;
}

// FUNCTION: GRACHTEN 0x00462460
int CGameConfig::GetSceneryDetail() const
{
    return m_sceneryDetail;
}

// FUNCTION: GRACHTEN 0x00462470
void CGameConfig::SetSceneryDetail(int p_value)
{
    m_sceneryDetail = p_value;
}

// FUNCTION: GRACHTEN 0x00462480
int CGameConfig::GetWaterDetail() const
{
    return m_waterDetail;
}

// FUNCTION: GRACHTEN 0x00462490
void CGameConfig::SetWaterDetail(int p_value)
{
    m_waterDetail = p_value;
}

// FUNCTION: GRACHTEN 0x004624a0
int CGameConfig::GetTextureDetail() const
{
    return m_textureDetail;
}

// FUNCTION: GRACHTEN 0x004624b0
void CGameConfig::SetTextureDetail(int p_value)
{
    m_textureDetail = p_value;
}

// FUNCTION: GRACHTEN 0x004624c0
void CGameConfig::SetSkipVideos(bool p_value)
{
    m_skipVideos = p_value;
}

// FUNCTION: GRACHTEN 0x004624d0
int CGameConfig::GetSkipVideos() const
{
    if (!m_skipVideos && MED3D::IsDirectDraw7Available()) {
        return 0;
    }
    return 1;
}
