#include "gameinfo.h"

#include "../engine/memath.h"
#include "../engine/meutil.h"

#include <mmsystem.h>
#include <ostream>
#include <streambuf> // std::basic_streambuf, for CSbInitHolder below
#include <fstream>   // std::basic_filebuf, for CSbCloseHolder below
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
DECOMP_SIZE_ASSERT(CKeySlot, 0x10)
DECOMP_SIZE_ASSERT(CGameInfoFile, 0x18)
DECOMP_SIZE_ASSERT(CGameInfoParams, 0x38)
DECOMP_SIZE_ASSERT(CGameInfo, 0x10c)

// The one instance, made by GetGameInfo. name guessed
// GLOBAL: GRACHTEN 0x0051fc70
CGameInfo* g_gameInfo;

// The exe keeps an out-of-line copy of std::locale's default constructor
// (0x0040b080) in the game's code: the shape inlining off gives, with the
// incref of the global locale inlined into it. The CRT library's copy of the
// constructor has the opposite shape, so this unused function keeps the
// game's shape in the build; nothing in the game calls it. name guessed
#pragma inline_depth(0)
void FUN_0040b080_holder() // name guessed
{
    std::locale loc; // name guessed
    (void) loc;
}
#pragma inline_depth()

// The exe keeps an out-of-line copy of std::basic_streambuf's _Init
// (0x00409b10): a filebuf-shaped stream constructor calls it. The template's
// other users inline it away, so this unused function takes its address to
// keep the game's copy in the build; nothing in the game calls it. name guessed
class CSbInitHolder : public std::basic_streambuf<char, std::char_traits<char> > { // name guessed
public:
    typedef void (CSbInitHolder::*InitFn)(); // name guessed
    static InitFn GetInit() { return &CSbInitHolder::_Init; }
};

// name guessed
CSbInitHolder::InitFn FUN_00409b10_holder() // name guessed
{
    return CSbInitHolder::GetInit();
}

// The exe keeps an out-of-line copy of std::basic_filebuf's close
// (0x00409b70): it closes the file, runs the streambuf _Init above through
// _Init(0, _Closefl) and returns this or 0. The template's other users inline
// it away, so this unused function takes its address to keep the game's copy
// in the build; nothing in the game calls it. name guessed
class CSbCloseHolder { // name guessed
public:
    typedef std::basic_filebuf<char, std::char_traits<char> > CFbuf; // name guessed
    typedef CFbuf* (CFbuf::*CloseFn)(); // name guessed
    static CloseFn GetClose() { return &CFbuf::close; }
};

// name guessed
CSbCloseHolder::CloseFn FUN_00409b70_holder() // name guessed
{
    return CSbCloseHolder::GetClose();
}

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

#pragma auto_inline(off) // a stub: the original's body is too big to inline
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

    // Likewise one copy of the key slot's vector destructor has to stay in the
    // build (0x00402fe0); inline_depth(0) stops it being expanded away here.
#pragma inline_depth(0)
    CKeySlot slot;
    slot.~CKeySlot();
#pragma inline_depth()
    // TODO
}
#pragma auto_inline(on)

// The loader builds these with operator new (0x00401fef); the base class's
// constructor is inlined here, the five own strings and the second transform
// are not.
// FUNCTION: GRACHTEN 0x00402460
CGameInfoWide::CGameInfoWide()
{
}

// The chunk list behind a GCHR chunk, read into p_record: the NAME string,
// three DESC strings, three PROP numbers, the GMOB string, and twice six
// numbers (rotation, then position) with a string: MNOB for the record's own
// transform, CHOB for the second one. Like ReadGameInfoTrack, any other chunk
// clears the byte at 0x34, but nothing sets it first. names guessed
// FUNCTION: GRACHTEN 0x00402500
void ReadGameInfoCharacter(CGameInfoParams& p_params, CGameInfoFile& p_file,
                           CGameInfoWide* p_record) // name guessed
{
    if (p_file.m_unk0x10 != 0 && p_file.m_unk0x04.m_id == g_idGCHR.m_id) {
        if (p_file.NextChunk()) {
            do {
                CGameInfoFile chunk(p_params);
                if (chunk.m_unk0x04.m_id == g_idNAME.m_id) {
                    ReadParamToken(p_params, p_record->m_unk0x38);
                }
                else if (chunk.m_unk0x04.m_id == g_idDESC.m_id) {
                    ReadParamToken(p_params, p_record->m_unk0x3c);
                    ReadParamToken(p_params, p_record->m_unk0x40);
                    ReadParamToken(p_params, p_record->m_unk0x44);
                }
                else if (chunk.m_unk0x04.m_id == g_idPROP.m_id) {
                    long value; // name guessed
                    ReadParamLong(p_params, &value);
                    p_record->m_unk0x80 = value;
                    ReadParamLong(p_params, &value);
                    p_record->m_unk0x84 = value;
                    ReadParamLong(p_params, &value);
                    p_record->m_unk0x88 = value;
                }
                else if (chunk.m_unk0x04.m_id == g_idGMOB.m_id) {
                    ReadParamToken(p_params, p_record->m_unk0x48);
                }
                else if (chunk.m_unk0x04.m_id == g_idMNOB.m_id) {
                    MEVector3 rotation(0.0f, 0.0f, 0.0f); // name guessed
                    MEVector3 position(0.0f, 0.0f, 0.0f); // name guessed
                    ReadParamValue(p_params, &rotation.m_x);
                    ReadParamValue(p_params, &rotation.m_y);
                    ReadParamValue(p_params, &rotation.m_z);
                    ReadParamValue(p_params, &position.m_x);
                    ReadParamValue(p_params, &position.m_y);
                    ReadParamValue(p_params, &position.m_z);
                    p_record->m_unk0x04 = METransform(rotation, position);
                    ReadParamToken(p_params, p_record->m_unk0x00);
                }
                else if (chunk.m_unk0x04.m_id == g_idCHOB.m_id) {
                    MEVector3 rotation(0.0f, 0.0f, 0.0f); // name guessed
                    MEVector3 position(0.0f, 0.0f, 0.0f); // name guessed
                    ReadParamValue(p_params, &rotation.m_x);
                    ReadParamValue(p_params, &rotation.m_y);
                    ReadParamValue(p_params, &rotation.m_z);
                    ReadParamValue(p_params, &position.m_x);
                    ReadParamValue(p_params, &position.m_y);
                    ReadParamValue(p_params, &position.m_z);
                    p_record->m_unk0x50 = METransform(rotation, position);
                    ReadParamToken(p_params, p_record->m_unk0x4c);
                }
                else {
                    p_record->m_unk0x34 = 0;
                }
                chunk.Close();
            } while (p_file.NextChunk());
        }
    }
    p_file.Close();
}

// Deletes the records behind the first key slot (the first key slot holds the
// four dwords of a std::vector of CGameInfoPair pointers), then lets the
// compiler free the three key slot buffers and destruct the strings of the
// record. The original expands one less level of inline here than this build
// does by default: its ~CGameInfoPair leaves the record's own destructor as a
// call. names guessed
// The original calls ~CGameInfoBlock from ~CGameInfo; /Ob2 would inline it.
#pragma auto_inline(off)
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
#pragma auto_inline(on)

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

// The chunk list behind a GTRK chunk, read into p_record: the NAME, SCFN and
// STFN strings, the transform behind MNOB (six numbers: three for the rotation
// and three for the position) and the record's own string. The byte at 0x34
// stays 1 only when every chunk in the list was one of those four. The file has
// to be open (the byte at 0x10) and its first chunk has to be GTRK; every way
// out closes the file again. names guessed
// FUNCTION: GRACHTEN 0x00402e70
void ReadGameInfoTrack(CGameInfoParams& p_params, CGameInfoFile& p_file,
                       CGameInfoPair* p_record)
{
    if (p_file.m_unk0x10 != 0 && p_file.m_unk0x04.m_id == g_idGTRK.m_id) {
        p_record->m_unk0x34 = 1;
        if (p_file.NextChunk()) {
            do {
                CGameInfoFile chunk(p_params);
                if (chunk.m_unk0x04.m_id == g_idNAME.m_id) {
                    ReadParamToken(p_params, p_record->m_unk0x38);
                }
                else if (chunk.m_unk0x04.m_id == g_idMNOB.m_id) {
                    float rgValues[6] = {0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f};
                    ReadParamValue(p_params, &rgValues[0]);
                    ReadParamValue(p_params, &rgValues[1]);
                    ReadParamValue(p_params, &rgValues[2]);
                    ReadParamValue(p_params, &rgValues[3]);
                    ReadParamValue(p_params, &rgValues[4]);
                    ReadParamValue(p_params, &rgValues[5]);
                    p_record->m_unk0x04.FUN_0046a4d0(*(MEVector3*) &rgValues[0]);
                    p_record->m_unk0x04.SetPosition(*(MEVector3*) &rgValues[3]);
                    ReadParamToken(p_params, p_record->m_unk0x00);
                }
                else if (chunk.m_unk0x04.m_id == g_idSCFN.m_id) {
                    ReadParamToken(p_params, p_record->m_unk0x3c);
                }
                else if (chunk.m_unk0x04.m_id == g_idSTFN.m_id) {
                    ReadParamToken(p_params, p_record->m_unk0x40);
                }
                else {
                    p_record->m_unk0x34 = 0;
                }
                chunk.Close();
            } while (p_file.NextChunk());
        }
    }
    p_file.Close();
}

// The four characters of the chunk ID, the lowest byte first. Every `+=` is
// the inline CString::operator+=(char) from AFX.INL (0x004d7425), which calls
// ConcatInPlace with the character's stack address. names guessed
// FUNCTION: GRACHTEN 0x00403040
CString MEIffID::GetIdString()
{
    CString strId;
    strId += (char) m_id;
    strId += (char) (m_id >> 8);
    strId += (char) (m_id >> 16);
    strId += (char) (m_id >> 24);
    return strId;
}
