#include "gameinfo.h"

#include "../engine/memath.h"
#include "../engine/meutil.h"

#include <mmsystem.h>
#include <ostream>
#include <streambuf> // std::basic_streambuf, for CSbInitHolder below
#include <fstream>   // std::basic_filebuf, for CSbCloseHolder below
#include <tchar.h>

// A chunk ID of the GINF chunk in Media\GameInfo.iff. name guessed
extern MEIffID g_idGINF;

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

// Defined below, behind ~CGameInfo. name guessed
void ReadGameInfo(CGameInfoParams& p_params, CGameInfoFile& p_file, CGameInfo* p_info);

// Keep the full path alive until the parameter file closes. Names guessed.
static inline bool LoadGameInfo(const char* p_path, CGameInfo* p_info)
{
    CGameInfoParams params(p_path);
    if (!params.m_unk0x00) {
        return false;
    }
    params.SetRange(NULL, 0.1f);
    CGameInfoFile file(params);
    if (file.m_unk0x04.m_id != g_idGINF.m_id) {
        MEDebugPrint("ERROR: %s, unexpected chunk %s, expected %s.\n", p_path,
                     file.m_unk0x04.GetIdString(), g_idGINF.GetIdString());
        return false;
    }
    ReadGameInfo(params, file, p_info);
    file.Close();
    return true;
}

// One more level of inline expansion than /O2 gives by default: the original
// inlines the block constructors, and through them the key slot that is built
// in the class body, but still calls CKeyDef's out-of-line one.
#pragma inline_depth(2)
// FUNCTION: GRACHTEN 0x00401870
CGameInfo::CGameInfo() :
    m_unk0x00(),
    m_unk0x10(),
    m_unk0x20(),
    m_unk0x8c(CKeyAllocator()),
    m_unk0xfc()
{
    m_unk0xf8 = LoadGameInfo(GetModulePath() + "\\Media\\GameInfo.iff", this);
}
#pragma inline_depth()

namespace std {
// The first pop_back in ~CGameInfo keeps the copy and destruction calls.
// The block list below inlines both. Names guessed.
template<>
inline vector<CGameInfoStrings*>::iterator vector<CGameInfoStrings*>::erase(iterator p_it)
{
    iterator last = end();
#pragma inline_depth(0)
    copy(p_it + 1, last, p_it);
    _Destroy(_Last - 1, _Last);
#pragma inline_depth()
    --_Last;
    return p_it;
}
}

// The two back() calls use the slot in CGameInfo directly. Name guessed.
static inline CGameInfoStrings*& LastString(CKeyDef& p_list)
{
    return ((std::vector<CGameInfoStrings*>&) p_list).back();
}

// Deletes the two lists the loader filled, last entry first, and lets the
// compiler destruct the members. The entries in the lists were allocated by
// the loader, so ~CGameInfo really does delete them. name guessed
// FUNCTION: GRACHTEN 0x00401b00
CGameInfo::~CGameInfo()
{
    std::vector<CGameInfoStrings*>& strings =
        *(std::vector<CGameInfoStrings*>*) &m_unk0x10; // name guessed
    while (strings.size() != 0) {
        delete LastString(m_unk0x10);
        LastString(m_unk0x10) = NULL;
        strings.pop_back();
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
    unsigned long* p_a = m_unk0x00.m_first; // name guessed
    unsigned long* p_b = (unsigned long*) *p_a; // name guessed
    return *(unsigned long*) p_b[0x40 / 4];
}

// The first CGameInfoBlock of the list at 0x04, taken through the vector
// header of m_unk0x00. name guessed
// FUNCTION: GRACHTEN 0x00401e00
CGameInfoBlock* CGameInfo::GetFirstBlock()
{
    return (CGameInfoBlock*) *m_unk0x00.m_first;
}

// The first CGameInfoString of the list at 0x14, same trick through the
// vector header of m_unk0x10. name guessed
// FUNCTION: GRACHTEN 0x00401e10
CGameInfoStrings* CGameInfo::GetFirstString()
{
    return (CGameInfoStrings*) *m_unk0x10.m_first;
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
        if (m_unk0xfc.m_first[i] == p_value) { // name guessed
            return true;
        }
        i++;
    }
    return false;
}

// More chunk IDs from engine/assets/meiffid.cpp. They are declared here and not in
// gameinfo.h because extra lines there move registers in CTrackMenu::VTable0x0c
// (0x0041e3a0). names guessed
extern MEIffID g_idGTLI; // "GTLI"
extern MEIffID g_idGCLI; // "GCLI"
extern MEIffID g_idGCUL; // "GCUL"
extern MEIffID g_idGCHL; // "GCHL"
extern MEIffID g_idGCHM; // "GCHM"
extern MEIffID g_idSSEE; // "SSEE"
extern MEIffID g_idEEGG; // "EEGG"
extern MEIffID g_idLINK; // "LINK"

// Compare a chunk's ID. The loaders below need small inline helpers like these:
// they use up inline budget, which is what keeps vector::insert a call there.
// name guessed
inline bool IsSameId(const MEIffID& p_a, const MEIffID& p_b)
{
    return p_a.m_id == p_b.m_id;
}

// name guessed
inline const MEIffID& GetChunkId(CGameInfoFile& p_file)
{
    return p_file.m_unk0x04;
}

// name guessed
inline bool IsChunk(CGameInfoFile& p_file, const MEIffID& p_id)
{
    return IsSameId(GetChunkId(p_file), p_id);
}

// Declared here because the loader below calls them first. names guessed
void ReadGameInfoCharacter(CGameInfoParams& p_params, CGameInfoFile& p_file,
                           CGameInfoWide* p_record);
void ReadGameInfoChampionship(CGameInfoParams& p_params, CGameInfoFile& p_file,
                              CGameInfoBlock* p_block);

// The chunks behind GINF, in a fixed order: the characters (GCHR), the second
// character list (GCUL), the championships (GCHL) and the two blocks CGameInfo
// holds itself (SSEE and EEGG). Characters are stored behind a link number: the
// first time with the record itself, after that with the number alone.
// names guessed
// FUNCTION: GRACHTEN 0x00401f20
void ReadGameInfo(CGameInfoParams& p_params, CGameInfoFile& p_file, CGameInfo* p_info)
{
    if (p_file.m_unk0x10 && IsChunk(p_file, g_idGINF)) {
        CGameInfoFile characters(p_params);
        if (IsChunk(characters, g_idGCLI)) {
            if (characters.NextChunk()) {
                do {
                    CGameInfoFile link(p_params);
                    if (IsChunk(link, g_idLINK)) {
                        CGameInfoWide* character;
                        CGameInfoFile number(p_params);
                        long id;
                        ReadParamLong(p_params, &id);
                        number.Close();
                        if (link.NextChunk()) {
                            character = new CGameInfoWide;
                            p_params.AddLink(id, character);
                            CGameInfoFile body(p_params);
                            ReadGameInfoCharacter(p_params, body, character);
                            body.Close();
                        }
                        else {
                            character = (CGameInfoWide*) p_params.FindLink(id);
                        }
                        link.Close();
                        ((std::vector<CGameInfoWide*>&) p_info->m_unk0x10).push_back(character);
                    }
                    link.Close();
                } while (characters.NextChunk());
            }
            characters.Close();
        }

        CGameInfoFile others(p_params);
        if (IsChunk(others, g_idGCUL)) {
            if (others.NextChunk()) {
                do {
                    CGameInfoFile link(p_params);
                    if (IsChunk(link, g_idLINK)) {
                        CGameInfoWide* character = NULL;
                        CGameInfoFile number(p_params);
                        long id;
                        ReadParamLong(p_params, &id);
                        number.Close();
                        if (link.NextChunk()) {
                            character = new CGameInfoWide;
                            p_params.AddLink(id, character);
                            CGameInfoFile body(p_params);
                            ReadGameInfoCharacter(p_params, body, character);
                            body.Close();
                        }
                        else {
                            character = (CGameInfoWide*) p_params.FindLink(id);
                        }
                        link.Close();
                        ((std::vector<CGameInfoWide*>&) p_info->m_unk0xfc).push_back(character);
                    }
                    link.Close();
                } while (others.NextChunk());
            }
            others.Close();
        }

        CGameInfoFile championships(p_params);
        if (IsChunk(championships, g_idGCHL)) {
            if (championships.NextChunk()) {
                do {
                    CGameInfoFile chunk(p_params);
                    if (IsChunk(chunk, g_idGCHM)) {
                        CGameInfoBlock* block = new CGameInfoBlock(CKeyAllocator());
                        if (block) {
                            ReadGameInfoChampionship(p_params, chunk, block);
                            ((std::vector<CGameInfoBlock*>&) p_info->m_unk0x00).push_back(block);
                        }
                    }
                    chunk.Close();
                } while (championships.NextChunk());
            }
            championships.Close();
        }

        CGameInfoFile first(p_params);
        if (IsChunk(first, g_idSSEE)) {
            if (first.NextChunk()) {
                do {
                    CGameInfoFile chunk(p_params);
                    if (IsChunk(chunk, g_idGCHM)) {
                        ReadGameInfoChampionship(p_params, chunk, &p_info->m_unk0x20);
                    }
                    chunk.Close();
                } while (first.NextChunk());
            }
            first.Close();
        }

        CGameInfoFile second(p_params);
        if (IsChunk(second, g_idEEGG)) {
            if (second.NextChunk()) {
                do {
                    CGameInfoFile chunk(p_params);
                    if (IsChunk(chunk, g_idGCHM)) {
                        ReadGameInfoChampionship(p_params, chunk, &p_info->m_unk0x8c);
                    }
                    chunk.Close();
                } while (second.NextChunk());
            }
            second.Close();
        }
    }
    else {
        p_info->m_unk0xf8 = 0;
    }
    p_file.Close();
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
    if (p_file.m_unk0x10 != 0 && IsChunk(p_file, g_idGCHR)) {
        if (p_file.NextChunk()) {
            do {
                CGameInfoFile chunk(p_params);
                if (IsChunk(chunk, g_idNAME)) {
                    ReadParamToken(p_params, p_record->m_unk0x38);
                }
                else if (IsChunk(chunk, g_idDESC)) {
                    ReadParamToken(p_params, p_record->m_unk0x3c);
                    ReadParamToken(p_params, p_record->m_unk0x40);
                    ReadParamToken(p_params, p_record->m_unk0x44);
                }
                else if (IsChunk(chunk, g_idPROP)) {
                    long value; // name guessed
                    ReadParamLong(p_params, &value);
                    p_record->m_unk0x80 = value;
                    ReadParamLong(p_params, &value);
                    p_record->m_unk0x84 = value;
                    ReadParamLong(p_params, &value);
                    p_record->m_unk0x88 = value;
                }
                else if (IsChunk(chunk, g_idGMOB)) {
                    ReadParamToken(p_params, p_record->m_unk0x48);
                }
                else if (IsChunk(chunk, g_idMNOB)) {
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
                else if (IsChunk(chunk, g_idCHOB)) {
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
#pragma inline_depth(2)
// FUNCTION: GRACHTEN 0x004027b0
CGameInfoBlock::~CGameInfoBlock()
{
    while (((std::vector<CGameInfoPair*>&) m_unk0x3c).size() != 0) {
        delete ((std::vector<CGameInfoPair*>&) m_unk0x3c).back();
        ((std::vector<CGameInfoPair*>&) m_unk0x3c).back() = NULL;
        ((std::vector<CGameInfoPair*>&) m_unk0x3c).pop_back();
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
        if (m_unk0x5c.m_first[i] == p_value) { // name guessed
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

// Reads three numbers. name guessed
inline void ReadParamVector(CGameInfoParams& p_params, MEVector3& p_vector)
{
    ReadParamValue(p_params, &p_vector.m_x);
    ReadParamValue(p_params, &p_vector.m_y);
    ReadParamValue(p_params, &p_vector.m_z);
}

// Reads the number chunk a LINK group starts with. name guessed
inline void ReadLinkId(CGameInfoParams& p_params, long* p_id)
{
    CGameInfoFile number(p_params);
    ReadParamLong(p_params, p_id);
    number.Close();
}

// Reads one LINK group: the link number, then the character behind it, or
// nothing when an earlier group already had that number. names guessed
inline void ReadLinkedCharacter(CGameInfoParams& p_params, CGameInfoFile& p_link,
                                CGameInfoWide*& p_character)
{
    long id;
    ReadLinkId(p_params, &id);
    if (p_link.NextChunk()) {
        p_character = new CGameInfoWide;
        p_params.AddLink(id, p_character);
        CGameInfoFile body(p_params);
        ReadGameInfoCharacter(p_params, body, p_character);
        body.Close();
    }
    else {
        p_character = (CGameInfoWide*) p_params.FindLink(id);
    }
    p_link.Close();
}

// One championship (GCHM): its NAME, the tracks (GTLI), its transform and
// string (MNOB), and two lists of linked characters (GCLI and GCUL).
// names guessed
// FUNCTION: GRACHTEN 0x00402960
void ReadGameInfoChampionship(CGameInfoParams& p_params, CGameInfoFile& p_file,
                              CGameInfoBlock* p_block)
{
    if (p_file.IsGroup() && IsChunk(p_file, g_idGCHM)) {
        if (p_file.NextChunk()) {
            do {
                CGameInfoFile chunk(p_params);
                if (IsChunk(chunk, g_idNAME)) {
                    ReadParamToken(p_params, p_block->m_unk0x00.m_unk0x38);
                }
                else if (IsChunk(chunk, g_idGTLI)) {
                    if (chunk.NextChunk()) {
                        do {
                            CGameInfoFile item(p_params);
                            if (IsChunk(item, g_idGTRK)) {
                                CGameInfoPair* track = new CGameInfoPair;
                                if (track) {
                                    ReadGameInfoTrack(p_params, item, track);
                                    ((std::vector<CGameInfoPair*>&) p_block->m_unk0x3c).push_back(track);
                                }
                            }
                            item.Close();
                        } while (chunk.NextChunk());
                    }
                }
                else if (IsChunk(chunk, g_idMNOB)) {
                    MEVector3 rotation(0.0f, 0.0f, 0.0f); // name guessed
                    MEVector3 position(0.0f, 0.0f, 0.0f); // name guessed
                    ReadParamVector(p_params, rotation);
                    ReadParamVector(p_params, position);
                    p_block->m_unk0x00.m_unk0x04.FUN_0046a4d0(rotation);
                    p_block->m_unk0x00.m_unk0x04.SetPosition(position);
                    ReadParamToken(p_params, p_block->m_unk0x00.m_unk0x00);
                }
                else if (IsChunk(chunk, g_idGCLI)) {
                    if (chunk.NextChunk()) {
                        do {
                            CGameInfoFile link(p_params);
                            if (IsChunk(link, g_idLINK)) {
                                CGameInfoWide* character = NULL;
                                ReadLinkedCharacter(p_params, link, character);
                                ((std::vector<CGameInfoWide*>&) p_block->m_unk0x4c).push_back(character);
                            }
                            link.Close();
                        } while (chunk.NextChunk());
                    }
                }
                else if (IsChunk(chunk, g_idGCUL)) {
                    if (chunk.NextChunk()) {
                        do {
                            CGameInfoFile link(p_params);
                            if (IsChunk(link, g_idLINK)) {
                                CGameInfoWide* character = NULL;
                                ReadLinkedCharacter(p_params, link, character);
                                ((std::vector<CGameInfoWide*>&) p_block->m_unk0x5c).push_back(character);
                            }
                            link.Close();
                        } while (chunk.NextChunk());
                    }
                }
                chunk.Close();
            } while (p_file.NextChunk());
        }
    }
    else {
        p_block->m_unk0x00.m_unk0x34 = 0;
    }
    p_file.Close();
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
    if (p_file.m_unk0x10 != 0 && IsChunk(p_file, g_idGTRK)) {
        p_record->m_unk0x34 = 1;
        if (p_file.NextChunk()) {
            do {
                CGameInfoFile chunk(p_params);
                if (IsChunk(chunk, g_idNAME)) {
                    ReadParamToken(p_params, p_record->m_unk0x38);
                }
                else if (IsChunk(chunk, g_idMNOB)) {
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
                else if (IsChunk(chunk, g_idSCFN)) {
                    ReadParamToken(p_params, p_record->m_unk0x3c);
                }
                else if (IsChunk(chunk, g_idSTFN)) {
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

// VC6 drops the empty loop but keeps the iterator's initial value. Only
// the destructors in this file need the inline definition. Names guessed.
// FUNCTION: GRACHTEN 0x00402fe0
inline CKeyDef::~CKeyDef()
{
    for (unsigned long* it = m_first; it != m_last; ++it) {
        m_allocator.destroy(it);
    }
    m_allocator.deallocate(m_first, m_first ? m_end - m_first : 0);
    m_first = NULL;
    m_last = NULL;
    m_end = NULL;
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
