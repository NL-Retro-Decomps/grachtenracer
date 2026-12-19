#include "gameconfig.h"
#include "engine/me3dapi.h"
#include "engine/med3denum.h"

// In engine/mecpu.cpp. names guessed
int MEGetCPUInfo(int p_which);
unsigned int MEGetCPUSpeed();

DECOMP_SIZE_ASSERT(CGameConfig, 0x5c)

// FUNCTION: GRACHTEN 0x00461da0
CGameConfig::CGameConfig()
{
    m_unk0x44 = 1;
    m_unk0x48 = 1;
    m_unk0x4c = 1;
    m_unk0x50 = 1;
    m_unk0x54 = 1;
    m_unk0x3c = -1;
    m_unk0x40 = false;
    m_unk0x58 = false;
}

// Picks settings the machine can run: 640x480 on a hardware device, else
// 320x240 in software, and the detail levels from the processor and its
// speed. names guessed
// FUNCTION: GRACHTEN 0x004622d0
void CGameConfig::SetDefaults()
{
    bool hardware = false; // name guessed
    EnumerateDevices();
    if (GetFirstDriver() != NULL) {
        for (DdDeviceData* device = GetFirstDriver()->m_firstDevice; device != NULL; device = device->m_next) { // name guessed
            if (device->m_unk0x114 != 0) {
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
    m_display.m_unk0x10 = false;
    m_audio.m_unk0x00 = 1;
    m_audio.m_unk0x04 = 12;
    m_audio.m_unk0x08 = 1.0f;
    m_audio.m_unk0x0c = 1.0f;
    int detail = 0; // name guessed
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
        m_unk0x44 = 0;
        m_unk0x48 = 0;
        m_unk0x4c = 0;
        m_unk0x50 = 0;
        m_unk0x54 = 1;
        break;
    case 1:
        m_unk0x44 = 1;
        m_unk0x48 = 1;
        m_unk0x4c = 1;
        m_unk0x50 = 1;
        m_unk0x54 = 1;
        break;
    case 2:
        m_unk0x44 = 2;
        m_unk0x48 = 2;
        m_unk0x4c = 2;
        m_unk0x50 = 2;
        m_unk0x54 = 1;
        break;
    }
}

// FUNCTION: GRACHTEN 0x004623f0
void CGameConfig::UpdateAPI()
{
    if (m_unk0x40) {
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
int CGameConfig::GetUnk0x44() const
{
    return m_unk0x44;
}

// FUNCTION: GRACHTEN 0x00462420
void CGameConfig::SetUnk0x44(int p_value)
{
    m_unk0x44 = p_value;
}

// FUNCTION: GRACHTEN 0x00462430
int CGameConfig::GetUnk0x48() const
{
    if (m_display.HasNoAPI()) {
        return 0;
    }
    return m_unk0x48;
}

// FUNCTION: GRACHTEN 0x00462450
void CGameConfig::SetUnk0x48(int p_value)
{
    m_unk0x48 = p_value;
}

// FUNCTION: GRACHTEN 0x00462460
int CGameConfig::GetUnk0x4c() const
{
    return m_unk0x4c;
}

// FUNCTION: GRACHTEN 0x00462470
void CGameConfig::SetUnk0x4c(int p_value)
{
    m_unk0x4c = p_value;
}

// FUNCTION: GRACHTEN 0x00462480
int CGameConfig::GetUnk0x50() const
{
    return m_unk0x50;
}

// FUNCTION: GRACHTEN 0x00462490
void CGameConfig::SetUnk0x50(int p_value)
{
    m_unk0x50 = p_value;
}

// FUNCTION: GRACHTEN 0x004624a0
int CGameConfig::GetUnk0x54() const
{
    return m_unk0x54;
}

// FUNCTION: GRACHTEN 0x004624b0
void CGameConfig::SetUnk0x54(int p_value)
{
    m_unk0x54 = p_value;
}

// FUNCTION: GRACHTEN 0x004624c0
void CGameConfig::SetUnk0x58(bool p_value)
{
    m_unk0x58 = p_value;
}

// FUNCTION: GRACHTEN 0x004624d0
int CGameConfig::GetUnk0x58() const
{
    if (!m_unk0x58 && MED3D::IsDirectDraw7Available()) {
        return 0;
    }
    return 1;
}
