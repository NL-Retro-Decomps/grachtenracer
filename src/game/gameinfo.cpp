#include "gameinfo.h"

#include "../engine/meutil.h"

#include <mmsystem.h>

// The classes here have no RTTI and are not named in the exe: every name is a
// guess. The strings "\Media\GameInfo.iff" and
// "ERROR: %s, unexpected chunk %s, expected %s." show what it does: it reads
// the GINF chunk of Media\GameInfo.iff once, through the instance at
// 0x0051fc70.

DECOMP_SIZE_ASSERT(CGameInfoRecord, 0x3c)
DECOMP_SIZE_ASSERT(CGameInfoStrings, 0x50)
DECOMP_SIZE_ASSERT(CGameInfoFile, 0x18)
DECOMP_SIZE_ASSERT(CGameInfoParams, 0x38)
DECOMP_SIZE_ASSERT(CGameInfo, 0x10c)

// FUNCTION: GRACHTEN 0x00401870
CGameInfo::CGameInfo() :
    m_unk0x00(KeyDefaults().rgch),
    m_unk0x10(KeyDefaults().rgch),
    m_unk0x5c(KeyDefaults().rgch),
    m_unk0x6c(KeyDefaults().rgch),
    m_unk0x7c(KeyDefaults().rgch + 1),
    m_unk0xc8(KeyDefaults().rgch + 1),
    m_unk0xd8(KeyDefaults().rgch),
    m_unk0xe8(KeyDefaults().rgch + 2),
    m_unk0xfc(KeyDefaults().rgch + 2)
{
    unsigned char bLoaded = 0;

    CString strPath = GetModulePath();
    CString strFull = JoinModuleFile(strPath, "\\Media\\GameInfo.iff");

    CGameInfoParams params((const char*) strFull);
    if (params.m_unk0x00 == 0) {
        // Nothing to load.
    }
    else {
        params.SetRange(0, 0.1f);

        CGameInfoFile file(params);
        if (file.m_unk0x00.m_id != g_idGINF.m_id) {
            CString strExpected = g_idGINF.GetIdString();
            CString strGot = file.m_unk0x04.GetIdString();
            MEDebugPrint(
                "ERROR: %s, unexpected chunk %s, expected %s.",
                (const char*) strFull,
                (const char*) strGot,
                (const char*) strExpected
            );
        }
        else {
            params.ReadGameInfo(file, this);
            file.Close();
            bLoaded = 1;
        }
    }

    m_unk0xf8 = bLoaded;
}

// FUNCTION: GRACHTEN 0x00401c70
CGameInfoStrings::~CGameInfoStrings()
{
}

// FUNCTION: GRACHTEN 0x00401df0
unsigned long CGameInfo::GetUnk() // name guessed
{
    unsigned long* p_a = (unsigned long*) m_unk0x00.m_unk0x04; // name guessed
    unsigned long* p_b = (unsigned long*) *p_a; // name guessed
    return *(unsigned long*) p_b[0x40 / 4];
}

// STUB: GRACHTEN 0x00401f20
void CGameInfoParams::ReadGameInfo(CGameInfoFile& p_file, CGameInfo* p_info)
{
    // TODO
}

// STUB: GRACHTEN 0x00403040
CString MEIffID::GetIdString()
{
    // TODO
    return CString();
}

// STUB: GRACHTEN 0x00464f20
CGameInfoParams::CGameInfoParams(const char* p_name)
{
    // TODO
}

// STUB: GRACHTEN 0x00465160
CGameInfoParams::~CGameInfoParams()
{
    // TODO
}

// FUNCTION: GRACHTEN 0x00465230
void CGameInfoParams::SetRange(int p_a, float p_b)
{
    m_unk0x2c = p_a;
    m_unk0x30 = p_b;
}

// STUB: GRACHTEN 0x004658a0
CGameInfoFile::CGameInfoFile(CGameInfoParams& p_params)
{
    // TODO
}

// STUB: GRACHTEN 0x00465b90
void CGameInfoFile::Close()
{
    // TODO
}

// STUB: GRACHTEN 0x00469ae0
CString GetModulePath()
{
    // TODO
    return CString();
}

// STUB: GRACHTEN 0x004d72b7
CString __stdcall JoinModuleFile(const CString& p_path, const char* p_fileName)
{
    // TODO
    return CString();
}
