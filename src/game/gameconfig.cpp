#include "gameconfig.h"
#include "engine/me3dapi.h"

DECOMP_SIZE_ASSERT(CGameConfig, 0x5c)

// GLOBAL: GRACHTEN 0x0051ffa8
CGameConfig g_gameConfig;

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

// Writes the settings to the file whose name CGrachtenApp::ExitInstance
// (0x00405750) passes; the body is still a placeholder. name guessed
// STUB: GRACHTEN 0x00462020
void CGameConfig::FUN_00462020(const char* p_path)
{
    // TODO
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

// STUB: GRACHTEN 0x0047cb00
void CGameConfig::FUN_0047cb00(int p_unk)
{
    // TODO
}
