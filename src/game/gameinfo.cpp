#include "gameinfo.h"

#include "../engine/memath.h"
#include "../engine/meutil.h"

#include <mmsystem.h>
#include <ostream>
#include <streambuf> // std::basic_streambuf, for CSbInitHolder below
#include <fstream>   // std::basic_filebuf, for CSbCloseHolder below
#include <tchar.h>

// The writers' stream is a std::ostream underneath: their text goes through the
// iostream inserter std::operator<<(ostream&, const char*), 0x00467fd0.
// Until CGameInfoParams models the writing side, the writers cast to it.
// name guessed
typedef std::basic_ostream<char, std::char_traits<char> > CGameInfoStream;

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
                    p_record->m_unk0x04 = METransform(&rotation, position);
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
                    p_record->m_unk0x50 = METransform(&rotation, position);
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
                    p_record->m_unk0x04.FUN_0046a4d0(rgValues);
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
void CGameInfoParams::SetRange(CGameInfoProgressFunc p_callback, float p_step)
{
    m_progressFunc = p_callback;
    m_progressStep = p_step;
}

// FUNCTION: GRACHTEN 0x00465250
char CGameInfoParams::GetChar()
{
    char c = fgetc((FILE*) m_unk0x04); // name guessed
    if (m_unk0x14 != 0) {
        if (c == '"') {
            m_unk0x14 = 0;
        }
    }
    else if (c == '{') {
        m_unk0x10++;
    }
    else if (c == '}') {
        m_unk0x10--;
    }
    else if (c == '"') {
        m_unk0x14 = 1;
    }
    return c;
}

// FUNCTION: GRACHTEN 0x004652a0
void CGameInfoParams::UngetChar(char p_c)
{
    ungetc(p_c, (FILE*) m_unk0x04);
    if (m_unk0x14 != 0) {
        if (p_c == '"') {
            m_unk0x14 = 0;
        }
    }
    else if (p_c == '{') {
        m_unk0x10--;
    }
    else if (p_c == '}') {
        m_unk0x10++;
    }
    else if (p_c == '"') {
        m_unk0x14 = 1;
    }
}

// STUB: GRACHTEN 0x00465300
void CGameInfoParams::AddLink(unsigned long p_id, void* p_object)
{
    // TODO
}

// STUB: GRACHTEN 0x004653d0
void* CGameInfoParams::FindLink(unsigned long p_id)
{
    // TODO
    return NULL;
}

// STUB: GRACHTEN 0x00465700
bool CGameInfoParams::IsLinked(void* p_object)
{
    // TODO
    return false;
}

// STUB: GRACHTEN 0x00465760
unsigned long CGameInfoParams::GetLinkId(void* p_object)
{
    // TODO
    return 0;
}

// STUB: GRACHTEN 0x004658a0
CGameInfoFile::CGameInfoFile(CGameInfoParams& p_params)
{
    // TODO
}

// STUB: GRACHTEN 0x00465a50
bool CGameInfoFile::NextChunk()
{
    // TODO
    return false;
}

// The end of a chunk: while the file has more to read and is not at its end,
// it reads characters until the braces are back to the depth in m_unk0x14,
// skipping text between quotes. For a binary file it only seeks past the
// chunk. names guessed
// FUNCTION: GRACHTEN 0x00465b90
void CGameInfoFile::Close()
{
    if (GetParams()->m_unk0x0c == 0) {
        for (;;) {
            CGameInfoParams* params = GetParams(); // name guessed
            if (params->m_unk0x00 == 0) {
                break;
            }
            if (((FILE*) params->m_unk0x04)->_flag & _IOEOF) {
                break;
            }
            if (params->m_unk0x10 <= m_unk0x14) {
                break;
            }
            char c = fgetc((FILE*) params->m_unk0x04);
            if (params->m_unk0x14 != 0) {
                if (c == '"') {
                    params->m_unk0x14 = 0;
                }
            }
            else {
                if (c == '{') {
                    params->m_unk0x10++;
                }
                else if (c == '}') {
                    params->m_unk0x10--;
                }
                else if (c == '"') {
                    params->m_unk0x14 = 1;
                }
            }
        }
    }
    else {
        fseek((FILE*) GetParams()->m_unk0x04, m_unk0x0c + m_unk0x08 + 4, SEEK_SET);
    }
}

// STUB: GRACHTEN 0x00465c10
CGameInfoChunk::CGameInfoChunk(CGameInfoParams& p_params, const MEIffID& p_id, bool p_group)
{
    // TODO
}

// STUB: GRACHTEN 0x00465d80
void CGameInfoChunk::End()
{
    // TODO
}

// A flag: one raw byte for a binary file, otherwise a number read with "%d"
// that is set when it is not 0. name guessed
// FUNCTION: GRACHTEN 0x00465f70
void ReadParamBool(CGameInfoParams& p_params, bool* p_out)
{
    if (p_params.m_unk0x0c == 0) {
        int value; // name guessed
        fscanf((FILE*) p_params.m_unk0x04, "%d", &value);
        *p_out = value != 0;
    }
    else {
        fread(p_out, 1, 1, (FILE*) p_params.m_unk0x04);
    }
}

// A byte: the raw byte for a binary file, "%u" otherwise. name guessed
// FUNCTION: GRACHTEN 0x00465fc0
void ReadParamByte(CGameInfoParams& p_params, unsigned char* p_out)
{
    if (p_params.m_unk0x0c == 0) {
        unsigned int value; // name guessed
        fscanf((FILE*) p_params.m_unk0x04, "%u", &value);
        *p_out = value;
    }
    else {
        fread(p_out, 1, 1, (FILE*) p_params.m_unk0x04);
    }
}

// A short: the two raw bytes for a binary file, "%u" otherwise. name guessed
// FUNCTION: GRACHTEN 0x00466010
void ReadParamShort(CGameInfoParams& p_params, unsigned short* p_out)
{
    if (p_params.m_unk0x0c == 0) {
        unsigned int value; // name guessed
        fscanf((FILE*) p_params.m_unk0x04, "%u", &value);
        *p_out = value;
    }
    else {
        fread(p_out, 2, 1, (FILE*) p_params.m_unk0x04);
    }
}

// A whole number, the same way: the raw four bytes for a binary file, "%d"
// otherwise. name guessed
// FUNCTION: GRACHTEN 0x00466060
void ReadParamLong(CGameInfoParams& p_params, long* p_out)
{
    if (p_params.m_unk0x0c == 0) {
        fscanf((FILE*) p_params.m_unk0x04, "%d", p_out);
    }
    else {
        fread(p_out, 4, 1, (FILE*) p_params.m_unk0x04);
    }
}

// A signed long, the same way: the raw four bytes for a binary file, "%ld"
// otherwise. name guessed
// FUNCTION: GRACHTEN 0x004660a0
void ReadParamSignedLong(CGameInfoParams& p_params, long* p_out) // name guessed
{
    if (p_params.m_unk0x0c == 0) {
        fscanf((FILE*) p_params.m_unk0x04, "%ld", p_out);
    }
    else {
        fread(p_out, 4, 1, (FILE*) p_params.m_unk0x04);
    }
}

// An unsigned long, the same way: the raw four bytes for a binary file, "%lu"
// otherwise. name guessed
// FUNCTION: GRACHTEN 0x004660e0
void ReadParamULong(CGameInfoParams& p_params, unsigned long* p_out) // name guessed
{
    if (p_params.m_unk0x0c == 0) {
        fscanf((FILE*) p_params.m_unk0x04, "%lu", p_out);
    }
    else {
        fread(p_out, 4, 1, (FILE*) p_params.m_unk0x04);
    }
}

// One value of a parameter: the four raw bytes when the byte at 0xc says the
// file is binary, and the text form read with "%g" otherwise. name guessed
// FUNCTION: GRACHTEN 0x00466120
void ReadParamValue(CGameInfoParams& p_params, float* p_out)
{
    if (p_params.m_unk0x0c == 0) {
        fscanf((FILE*) p_params.m_unk0x04, "%g", p_out);
    }
    else {
        fread(p_out, 4, 1, (FILE*) p_params.m_unk0x04);
    }
}

// STUB: GRACHTEN 0x00466160
void ReadParamToken(CGameInfoParams& p_params, CString& p_out)
{
    // TODO
}

// Reports the progress first. In a text file the ID is up to four characters
// after any whitespace, padded with spaces; whitespace or '{' ends it early and
// is put back. names guessed
// 89.74%: the original stores the progress and loads it again before the
// clamp, and its whitespace loop is not rotated (no test at the bottom).
// FUNCTION: GRACHTEN 0x00466360
void ReadParamId(CGameInfoParams& p_params, unsigned long* p_out)
{
    int i = 0; // name guessed
    if (p_params.m_progressFunc != NULL) {
        float progress = (float) (int) ftell((FILE*) p_params.m_unk0x04) / (int) p_params.m_unk0x08; // name guessed
        if (progress > p_params.m_progressStep + p_params.m_progress) {
            p_params.m_progress = progress;
            if (p_params.m_progress < 0.0f) {
                p_params.m_progress = 0.0f;
            }
            else if (p_params.m_progress > 1.0f) {
                p_params.m_progress = 1.0f;
            }
            p_params.m_progressFunc(p_params.m_progress);
        }
    }

    if (p_params.m_unk0x0c == 0) {
        while (p_params.m_unk0x00 != 0 && !(((FILE*) p_params.m_unk0x04)->_flag & _IOEOF)) {
            char c = p_params.GetChar(); // name guessed
            if (c == ' ' || c == '\r' || c == '\n' || c == '\t') {
                continue;
            }
            p_params.UngetChar(c);
            break;
        }

        char id[4]; // name guessed
        id[0] = ' ';
        id[1] = ' ';
        id[2] = ' ';
        id[3] = ' ';
        for (; i < 4; i++) {
            char c = fgetc((FILE*) p_params.m_unk0x04); // name guessed
            if (p_params.m_unk0x14 != 0) {
                if (c == '"') {
                    p_params.m_unk0x14 = 0;
                }
            }
            else if (c == '{') {
                p_params.m_unk0x10++;
            }
            else if (c == '}') {
                p_params.m_unk0x10--;
            }
            else if (c == '"') {
                p_params.m_unk0x14 = 1;
            }
            if (c == ' ' || c == '\r' || c == '\n' || c == '\t' || c == '{') {
                ungetc(c, (FILE*) p_params.m_unk0x04);
                if (p_params.m_unk0x14 != 0) {
                    if (c == '"') {
                        p_params.m_unk0x14 = 0;
                    }
                }
                else if (c == '{') {
                    p_params.m_unk0x10--;
                }
                else if (c == '}') {
                    p_params.m_unk0x10++;
                }
                else if (c == '"') {
                    p_params.m_unk0x14 = 1;
                }
                break;
            }
            id[i] = c;
        }
        *p_out = (((unsigned char) id[3] * 256 + (unsigned char) id[2]) * 256 + (unsigned char) id[1]) * 256 +
                 (unsigned char) id[0];
    }
    else {
        fread(p_out, 4, 1, (FILE*) p_params.m_unk0x04);
    }
}

// GLOBAL: GRACHTEN 0x0050e978
static const char* g_guidFormat = "%08X-%04X-%04X-%02X%02X-%02X%02X%02X%02X%02X%02X"; // name guessed

// A GUID: its 16 raw bytes for a binary file, otherwise a token in the usual
// text form. name guessed
// 43.98%: the original has an exception frame for the CString; ours drops it,
// probably because VC6 sees that the ReadParamToken stub cannot throw.
// FUNCTION: GRACHTEN 0x00466540
void ReadParamGuid(CGameInfoParams& p_params, GUID* p_out)
{
    if (p_params.m_unk0x0c == 0) {
        CString text; // name guessed
        ReadParamToken(p_params, text);
        unsigned int data1 = -1; // name guessed
        unsigned int data2 = -1; // name guessed
        unsigned int data3 = -1; // name guessed
        unsigned int data4[8];   // name guessed
        data4[0] = -1;
        data4[1] = -1;
        data4[2] = -1;
        data4[3] = -1;
        data4[4] = -1;
        data4[5] = -1;
        data4[6] = -1;
        data4[7] = -1;
        sscanf(
            text,
            g_guidFormat,
            &data1,
            &data2,
            &data3,
            &data4[0],
            &data4[1],
            &data4[2],
            &data4[3],
            &data4[4],
            &data4[5],
            &data4[6],
            &data4[7]
        );
        p_out->Data1 = data1;
        p_out->Data2 = data2;
        p_out->Data3 = data3;
        p_out->Data4[0] = data4[0];
        p_out->Data4[1] = data4[1];
        p_out->Data4[2] = data4[2];
        p_out->Data4[3] = data4[3];
        p_out->Data4[4] = data4[4];
        p_out->Data4[5] = data4[5];
        p_out->Data4[6] = data4[6];
        p_out->Data4[7] = data4[7];
    }
    else {
        fread(p_out, 16, 1, (FILE*) p_params.m_unk0x04);
    }
}

// FUNCTION: GRACHTEN 0x004666a0
void ReadParamBytes(CGameInfoParams& p_params, void* p_out, int p_size)
{
    if (p_params.m_unk0x0c) {
        fread(p_out, p_size, 1, (FILE*) p_params.m_unk0x04);
    }
}

// The writers test a byte at 0x58 that the class does not declare yet: set
// for a binary file, as m_unk0x0c is on the reading side. name guessed
// FUNCTION: GRACHTEN 0x004666d0
void WriteParamByte(CGameInfoParams& p_params, bool p_value)
{
    if (*(unsigned char*) ((undefined*) &p_params + 0x58) == 0) {
        *(CGameInfoStream*) &p_params << p_value << " ";
    }
    else {
        ((CGameInfoStream*) &p_params)->write((const char*) &p_value, 1);
    }
}

// FUNCTION: GRACHTEN 0x00466710
void WriteParamUByte(CGameInfoParams& p_params, unsigned char p_value)
{
    if (*(unsigned char*) ((undefined*) &p_params + 0x58) == 0) {
        *(CGameInfoStream*) &p_params << (unsigned int) p_value << " ";
    }
    else {
        ((CGameInfoStream*) &p_params)->write((const char*) &p_value, 1);
    }
}

// FUNCTION: GRACHTEN 0x00466750
void WriteParamLong(CGameInfoParams& p_params, long p_value)
{
    if (*(unsigned char*) ((undefined*) &p_params + 0x58) == 0) {
        *(CGameInfoStream*) &p_params << (int) p_value << " "; // the int inserter
    }
    else {
        ((CGameInfoStream*) &p_params)->write((const char*) &p_value, 4);
    }
}

// FUNCTION: GRACHTEN 0x00466790
void WriteParamInt(CGameInfoParams& p_params, unsigned long p_value)
{
    if (*(unsigned char*) ((undefined*) &p_params + 0x58) == 0) {
        *(CGameInfoStream*) &p_params << p_value << " ";
    }
    else {
        ((CGameInfoStream*) &p_params)->write((const char*) &p_value, 4);
    }
}

// FUNCTION: GRACHTEN 0x004667d0
void WriteParamValue(CGameInfoParams& p_params, float p_value)
{
    if (*(unsigned char*) ((undefined*) &p_params + 0x58) == 0) {
        *(CGameInfoStream*) &p_params << p_value << " ";
    }
    else {
        ((CGameInfoStream*) &p_params)->write((const char*) &p_value, 4);
    }
}

// As text the string goes in quotes, with its own quotes escaped; as bytes a
// 2-byte length comes first.
// FUNCTION: GRACHTEN 0x00466810
void WriteParamString(CGameInfoParams& p_params, const CString& p_value)
{
    if (*(unsigned char*) ((undefined*) &p_params + 0x58) == 0) {
        CString text(p_value); // name guessed
        text.Replace("\"", "\\\"");
        *(CGameInfoStream*) &p_params << "\"" << (LPCTSTR) text << "\" ";
    }
    else {
        short length = p_value.GetLength(); // name guessed
        ((CGameInfoStream*) &p_params)->write((const char*) &length, 2);
        ((CGameInfoStream*) &p_params)->write(p_value, p_value.GetLength());
    }
}

// FUNCTION: GRACHTEN 0x004668f0
void WriteParamId(CGameInfoParams& p_params, MEIffID& p_id)
{
    if (*(unsigned char*) ((undefined*) &p_params + 0x58) == 0) {
        *(CGameInfoStream*) &p_params << (LPCTSTR) p_id.GetIdString() << " ";
    }
    else {
        unsigned long id = p_id.m_id; // name guessed
        ((CGameInfoStream*) &p_params)->write((const char*) &id, 4);
    }
}

// The GUID's text is written the way WriteParamString writes a string; the
// original has that code here too, not a call.
// FUNCTION: GRACHTEN 0x00466990
void WriteParamGuid(CGameInfoParams& p_params, const GUID& p_value)
{
    if (*(unsigned char*) ((undefined*) &p_params + 0x58) == 0) {
        CString text; // name guessed
        text.Format(
            g_guidFormat,
            p_value.Data1,
            p_value.Data2,
            p_value.Data3,
            p_value.Data4[0],
            p_value.Data4[1],
            p_value.Data4[2],
            p_value.Data4[3],
            p_value.Data4[4],
            p_value.Data4[5],
            p_value.Data4[6],
            p_value.Data4[7]
        );
        if (*(unsigned char*) ((undefined*) &p_params + 0x58) == 0) {
            CString quoted(text); // name guessed
            quoted.Replace("\"", "\\\"");
            *(CGameInfoStream*) &p_params << "\"" << (LPCTSTR) quoted << "\" ";
        }
        else {
            short length = text.GetLength(); // name guessed
            ((CGameInfoStream*) &p_params)->write((const char*) &length, 2);
            ((CGameInfoStream*) &p_params)->write(text, text.GetLength());
        }
    }
    else {
        ((CGameInfoStream*) &p_params)->write((const char*) &p_value, 16);
    }
}

// STUB: GRACHTEN 0x00469940
void MakeRelativePath(CString& p_path, const CString& p_base)
{
    // TODO
}

// The case call is 0x004d754b, which the project claims as CString::MakeLower
// (see metextcontrol.cpp: it may really upper-case). name guessed
// FUNCTION: GRACHTEN 0x00469a50
CString NormalizePath(const CString& p_path)
{
    CString path = p_path; // name guessed
    path.MakeLower();
    path.Replace('/', '\\');
    return path;
}

// STUB: GRACHTEN 0x00469ae0
CString GetModulePath()
{
    // TODO
    return CString();
}


// The iostream inserter for text and the check it starts with, instantiated
// from VC6's <ostream> by the writers above.
// TEMPLATE: GRACHTEN 0x00467fd0
// ??6std@@YAAAV?$basic_ostream@DU?$char_traits@D@std@@@0@AAV10@PBD@Z

// TEMPLATE: GRACHTEN 0x00467a40
// ?opfx@?$basic_ostream@DU?$char_traits@D@std@@@std@@QAE_NXZ

// The number inserters and write() of the same ostream, instantiated from
// VC6's <ostream> by the writers above. int and long, and unsigned int and
// unsigned long, give the same code; the writers' types pick these.
// TEMPLATE: GRACHTEN 0x00466b10
// ??6?$basic_ostream@DU?$char_traits@D@std@@@std@@QAEAAV01@_N@Z

// TEMPLATE: GRACHTEN 0x00466d50
// ??6?$basic_ostream@DU?$char_traits@D@std@@@std@@QAEAAV01@H@Z

// TEMPLATE: GRACHTEN 0x00466f90
// ??6?$basic_ostream@DU?$char_traits@D@std@@@std@@QAEAAV01@I@Z

// TEMPLATE: GRACHTEN 0x004671d0
// ??6?$basic_ostream@DU?$char_traits@D@std@@@std@@QAEAAV01@K@Z

// TEMPLATE: GRACHTEN 0x00467410
// ??6?$basic_ostream@DU?$char_traits@D@std@@@std@@QAEAAV01@M@Z

// TEMPLATE: GRACHTEN 0x004677c0
// ?write@?$basic_ostream@DU?$char_traits@D@std@@@std@@QAEAAV12@PBDH@Z
