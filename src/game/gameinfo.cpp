#include "gameinfo.h"

#include "../engine/memath.h"
#include "../engine/meutil.h"

#include <mmsystem.h>
#include <tchar.h>

// The classes here have no RTTI and are not named in the exe: every name is a
// guess. The strings "\Media\GameInfo.iff" and
// "ERROR: %s, unexpected chunk %s, expected %s." show what it does: it reads
// the GINF chunk of Media\GameInfo.iff once, through the instance at
// 0x0051fc70.

DECOMP_SIZE_ASSERT(CGameInfoRecord, 0x3c)
DECOMP_SIZE_ASSERT(CGameInfoStrings, 0x50)
DECOMP_SIZE_ASSERT(CGameInfoPair, 0x44)
DECOMP_SIZE_ASSERT(CGameInfoWide, 0x8c)
DECOMP_SIZE_ASSERT(CGameInfoBlock, 0x6c)
DECOMP_SIZE_ASSERT(CGameInfoBlockKeys, 0x6c)
DECOMP_SIZE_ASSERT(CGameInfoFile, 0x18)
DECOMP_SIZE_ASSERT(CGameInfoParams, 0x38)
DECOMP_SIZE_ASSERT(CGameInfo, 0x10c)

// The one instance, made by GetGameInfo. name guessed
// GLOBAL: GRACHTEN 0x0051fc70
CGameInfo* g_gameInfo;

// One more level of inline expansion than /O2 gives by default: the original
// inlines the block constructors, and through them the key slot that is built
// in the class body, but still calls CKeyDef's out-of-line one.
#pragma inline_depth(2)
// FUNCTION: GRACHTEN 0x00401870
CGameInfo::CGameInfo() :
    m_unk0x00(KeyDefaults().rgch),
    m_unk0x10(KeyDefaults().rgch),
    m_unk0x20(KeyDefaults().rgch, KeyDefaults().rgch, KeyDefaults().rgch + 1),
    m_unk0x8c(KeyDefaults().rgch + 1, KeyDefaults().rgch, KeyDefaults().rgch + 2),
    m_unk0xfc(KeyDefaults().rgch + 2)
{
    unsigned char bLoaded = 0;

    CString strPath = GetModulePath();
    CString strFull = strPath + "\\Media\\GameInfo.iff";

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
#pragma inline_depth()

// Deletes the two lists the loader filled, last entry first, and lets the
// compiler destruct the members. The entries in the lists were allocated by
// the loader, so ~CGameInfo really does delete them. name guessed
// FUNCTION: GRACHTEN 0x00401b00
CGameInfo::~CGameInfo()
{
    std::vector<CGameInfoStrings*>& strings =
        *(std::vector<CGameInfoStrings*>*) &m_unk0x10; // name guessed
    while (strings.size() != 0) {
        delete strings.back();
        strings.back() = NULL;
        strings.erase(strings.end() - 1);
    }

    std::vector<CGameInfoBlock*>& blocks =
        *(std::vector<CGameInfoBlock*>*) &m_unk0x00; // name guessed
    while (blocks.size() != 0) {
        delete blocks.back();
        blocks.back() = NULL;
        blocks.pop_back();
    }
}

// FUNCTION: GRACHTEN 0x00401c70
CGameInfoStrings::~CGameInfoStrings()
{
}

// FUNCTION: GRACHTEN 0x00401d50
CGameInfo* GetGameInfo()
{
    if (g_gameInfo == NULL) {
        g_gameInfo = new CGameInfo;
    }
    return g_gameInfo;
}

// FUNCTION: GRACHTEN 0x00401dc0
void DeleteGameInfo() // name guessed
{
    delete g_gameInfo;
    g_gameInfo = NULL;
}

// FUNCTION: GRACHTEN 0x00401df0
unsigned long CGameInfo::GetUnk() // name guessed
{
    unsigned long* p_a = (unsigned long*) m_unk0x00.m_unk0x04; // name guessed
    unsigned long* p_b = (unsigned long*) *p_a; // name guessed
    return *(unsigned long*) p_b[0x40 / 4];
}

// The first CGameInfoBlock of the list at 0x04, taken through the vector
// header of m_unk0x00. name guessed
// FUNCTION: GRACHTEN 0x00401e00
CGameInfoBlock* CGameInfo::GetFirstBlock()
{
    return (CGameInfoBlock*) * (unsigned long*) m_unk0x00.m_unk0x04;
}

// The first CGameInfoString of the list at 0x14, same trick through the
// vector header of m_unk0x10. name guessed
// FUNCTION: GRACHTEN 0x00401e10
CGameInfoStrings* CGameInfo::GetFirstString()
{
    return (CGameInfoStrings*) * (unsigned long*) m_unk0x10.m_unk0x04;
}

// FUNCTION: GRACHTEN 0x00401e20
int CGameInfo::FindValue(unsigned long p_value) // name guessed
{
    std::vector<unsigned long>& rItems = *(std::vector<unsigned long>*) &m_unk0x00; // name guessed
    unsigned int i = 0;
    while (i < rItems.size()) {
        if (rItems[i] == p_value) {
            return i;
        }
        i++;
    }
    return -1;
}

// FUNCTION: GRACHTEN 0x00401e60
int CGameInfo::FindIndexByName(const CString& p_name) // name guessed
{
    std::vector<CGameInfoBlock*>& rItems = *(std::vector<CGameInfoBlock*>*) &m_unk0x00; // name guessed
    unsigned int i = 0;
    while (i < rItems.size()) {
        if (_tcscmp(rItems[i]->m_unk0x00.m_unk0x38, p_name) == 0) {
            return i;
        }
        i++;
    }
    return -1;
}

// FUNCTION: GRACHTEN 0x00401eb0
unsigned long CGameInfo::GetRandomValue() // name guessed
{
    std::vector<unsigned long>& rItems = *(std::vector<unsigned long>*) &m_unk0x00; // name guessed
    return rItems[MERandom(rItems.size())];
}

// FUNCTION: GRACHTEN 0x00401ee0
bool CGameInfo::HasValue(unsigned long p_value) // name guessed
{
    std::vector<unsigned long>& rItems = *(std::vector<unsigned long>*) &m_unk0xfc; // name guessed
    unsigned int i = 0;
    while (i < rItems.size()) {
        if (((unsigned long*) m_unk0xfc.m_unk0x04)[i] == p_value) { // name guessed
            return true;
        }
        i++;
    }
    return false;
}

// STUB: GRACHTEN 0x00401f20
void CGameInfoParams::ReadGameInfo(CGameInfoFile& p_file, CGameInfo* p_info)
{
    // The original keeps one out-of-line copy of the CGameInfoRecord
    // constructor (0x00402e10); the record objects it creates (for example
    // at 0x00402a42) call it. Until this stub is filled in the compiler
    // would inline the constructor away, so build a small array here:
    // an array's constructor is called out of line.
    CGameInfoRecord rgRecords[2];
    rgRecords[0].m_unk0x34 = 0; // keep the array "used"
    // TODO
}

// The loader builds these with operator new (0x00401fef); the base class's
// constructor is inlined here, the five own strings and the second transform
// are not.
// FUNCTION: GRACHTEN 0x00402460
CGameInfoWide::CGameInfoWide()
{
}

// Deletes the records behind the first key slot (the first key slot holds the
// four dwords of a std::vector of CGameInfoPair pointers), then lets the
// compiler free the three key slot buffers and destruct the strings of the
// record. The original expands one less level of inline here than this build
// does by default: its ~CGameInfoPair leaves the record's own destructor as a
// call. names guessed
// ponytail: inline depth chosen so ~CGameInfoPair expands but CGameInfoRecord's does not
#pragma inline_depth(2)
// FUNCTION: GRACHTEN 0x004027b0
CGameInfoBlock::~CGameInfoBlock()
{
    std::vector<CGameInfoPair*>& items =
        *(std::vector<CGameInfoPair*>*) &m_unk0x3c; // name guessed
    while (items.size() != 0) {
        delete items.back();
        items.back() = NULL;
        items.pop_back();
    }
}

// The same code as ~CGameInfoBlock; the linker kept one copy for both.
CGameInfoBlockKeys::~CGameInfoBlockKeys()
{
    std::vector<CGameInfoPair*>& items =
        *(std::vector<CGameInfoPair*>*) &m_unk0x3c; // name guessed
    while (items.size() != 0) {
        delete items.back();
        items.back() = NULL;
        items.pop_back();
    }
}
#pragma inline_depth()

// FUNCTION: GRACHTEN 0x004028e0
bool CGameInfoBlock::HasValue(unsigned long p_value) // name guessed
{
    std::vector<unsigned long>& rItems = *(std::vector<unsigned long>*) &m_unk0x5c; // name guessed
    unsigned int i = 0;
    while (i < rItems.size()) {
        if (((unsigned long*) m_unk0x5c.m_unk0x04)[i] == p_value) { // name guessed
            return true;
        }
        i++;
    }
    return false;
}

// FUNCTION: GRACHTEN 0x00402920
unsigned long CGameInfoBlock::GetRandomValue() // name guessed
{
    return ((std::vector<unsigned long>&) m_unk0x3c)[
        MERandom(((std::vector<unsigned long>&) m_unk0x3c).size())];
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

