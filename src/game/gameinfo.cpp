#include "gameinfo.h"

#include "../engine/memath.h"
#include "../engine/meutil.h"

#include <mmsystem.h>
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
DECOMP_SIZE_ASSERT(MEIFFReadChunk, 0x18)
DECOMP_SIZE_ASSERT(MEIFFReader, 0x38)
DECOMP_SIZE_ASSERT(CGameInfo, 0x10c)

// The one instance, made by GetGameInfo. name guessed
// GLOBAL: GRACHTEN 0x0051fc70
CGameInfo* g_gameInfo;

// Defined below, behind ~CGameInfo. name guessed
void ReadGameInfo(MEIFFReader& p_reader, MEIFFReadChunk& p_chunk, CGameInfo* p_info);

// Keep the full path alive until the parameter file closes. Names guessed.
static inline bool LoadGameInfo(const char* p_path, CGameInfo* p_info)
{
    MEIFFReader reader(p_path);
    if (!reader.m_ok) {
        return false;
    }
    reader.SetProgress(NULL, 0.1f);
    MEIFFReadChunk root(reader);
    if (root.m_id.m_id != g_idGINF.m_id) {
        MEDebugPrint("ERROR: %s, unexpected chunk %s, expected %s.\n", p_path,
                     root.m_id.GetText(), g_idGINF.GetText());
        return false;
    }
    ReadGameInfo(reader, root, p_info);
    root.Close();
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
inline const MEIffID& GetChunkId(MEIFFReadChunk& p_chunk)
{
    return p_chunk.m_id;
}

// name guessed
inline bool IsChunk(MEIFFReadChunk& p_chunk, const MEIffID& p_id)
{
    return IsSameId(GetChunkId(p_chunk), p_id);
}

// Declared here because the loader below calls them first. names guessed
void ReadGameInfoCharacter(MEIFFReader& p_reader, MEIFFReadChunk& p_chunk,
                           CGameInfoWide* p_record);
void ReadGameInfoChampionship(MEIFFReader& p_reader, MEIFFReadChunk& p_chunk,
                              CGameInfoBlock* p_block);

// The chunks behind GINF, in a fixed order: the characters (GCHR), the second
// character list (GCUL), the championships (GCHL) and the two blocks CGameInfo
// holds itself (SSEE and EEGG). Characters are stored behind a link number: the
// first time with the record itself, after that with the number alone.
// names guessed
// FUNCTION: GRACHTEN 0x00401f20
void ReadGameInfo(MEIFFReader& p_reader, MEIFFReadChunk& p_chunk, CGameInfo* p_info)
{
    if (p_chunk.m_isGroup && IsChunk(p_chunk, g_idGINF)) {
        MEIFFReadChunk characters(p_reader);
        if (IsChunk(characters, g_idGCLI)) {
            if (characters.NextChunk()) {
                do {
                    MEIFFReadChunk link(p_reader);
                    if (IsChunk(link, g_idLINK)) {
                        CGameInfoWide* character;
                        MEIFFReadChunk number(p_reader);
                        long id;
                        ReadIffInt(p_reader, &id);
                        number.Close();
                        if (link.NextChunk()) {
                            character = new CGameInfoWide;
                            p_reader.AddLink(id, character);
                            MEIFFReadChunk body(p_reader);
                            ReadGameInfoCharacter(p_reader, body, character);
                            body.Close();
                        }
                        else {
                            character = (CGameInfoWide*) p_reader.FindLink(id);
                        }
                        link.Close();
                        ((std::vector<CGameInfoWide*>&) p_info->m_unk0x10).push_back(character);
                    }
                    link.Close();
                } while (characters.NextChunk());
            }
            characters.Close();
        }

        MEIFFReadChunk others(p_reader);
        if (IsChunk(others, g_idGCUL)) {
            if (others.NextChunk()) {
                do {
                    MEIFFReadChunk link(p_reader);
                    if (IsChunk(link, g_idLINK)) {
                        CGameInfoWide* character = NULL;
                        MEIFFReadChunk number(p_reader);
                        long id;
                        ReadIffInt(p_reader, &id);
                        number.Close();
                        if (link.NextChunk()) {
                            character = new CGameInfoWide;
                            p_reader.AddLink(id, character);
                            MEIFFReadChunk body(p_reader);
                            ReadGameInfoCharacter(p_reader, body, character);
                            body.Close();
                        }
                        else {
                            character = (CGameInfoWide*) p_reader.FindLink(id);
                        }
                        link.Close();
                        ((std::vector<CGameInfoWide*>&) p_info->m_unk0xfc).push_back(character);
                    }
                    link.Close();
                } while (others.NextChunk());
            }
            others.Close();
        }

        MEIFFReadChunk championships(p_reader);
        if (IsChunk(championships, g_idGCHL)) {
            if (championships.NextChunk()) {
                do {
                    MEIFFReadChunk chunk(p_reader);
                    if (IsChunk(chunk, g_idGCHM)) {
                        CGameInfoBlock* block = new CGameInfoBlock(CKeyAllocator());
                        if (block) {
                            ReadGameInfoChampionship(p_reader, chunk, block);
                            ((std::vector<CGameInfoBlock*>&) p_info->m_unk0x00).push_back(block);
                        }
                    }
                    chunk.Close();
                } while (championships.NextChunk());
            }
            championships.Close();
        }

        MEIFFReadChunk first(p_reader);
        if (IsChunk(first, g_idSSEE)) {
            if (first.NextChunk()) {
                do {
                    MEIFFReadChunk chunk(p_reader);
                    if (IsChunk(chunk, g_idGCHM)) {
                        ReadGameInfoChampionship(p_reader, chunk, &p_info->m_unk0x20);
                    }
                    chunk.Close();
                } while (first.NextChunk());
            }
            first.Close();
        }

        MEIFFReadChunk second(p_reader);
        if (IsChunk(second, g_idEEGG)) {
            if (second.NextChunk()) {
                do {
                    MEIFFReadChunk chunk(p_reader);
                    if (IsChunk(chunk, g_idGCHM)) {
                        ReadGameInfoChampionship(p_reader, chunk, &p_info->m_unk0x8c);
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
    p_chunk.Close();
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
void ReadGameInfoCharacter(MEIFFReader& p_reader, MEIFFReadChunk& p_chunk,
                           CGameInfoWide* p_record) // name guessed
{
    if (p_chunk.m_isGroup != 0 && IsChunk(p_chunk, g_idGCHR)) {
        if (p_chunk.NextChunk()) {
            do {
                MEIFFReadChunk chunk(p_reader);
                if (IsChunk(chunk, g_idNAME)) {
                    ReadIffString(p_reader, p_record->m_unk0x38);
                }
                else if (IsChunk(chunk, g_idDESC)) {
                    ReadIffString(p_reader, p_record->m_unk0x3c);
                    ReadIffString(p_reader, p_record->m_unk0x40);
                    ReadIffString(p_reader, p_record->m_unk0x44);
                }
                else if (IsChunk(chunk, g_idPROP)) {
                    long value; // name guessed
                    ReadIffInt(p_reader, &value);
                    p_record->m_unk0x80 = value;
                    ReadIffInt(p_reader, &value);
                    p_record->m_unk0x84 = value;
                    ReadIffInt(p_reader, &value);
                    p_record->m_unk0x88 = value;
                }
                else if (IsChunk(chunk, g_idGMOB)) {
                    ReadIffString(p_reader, p_record->m_unk0x48);
                }
                else if (IsChunk(chunk, g_idMNOB)) {
                    MEVector3 rotation(0.0f, 0.0f, 0.0f); // name guessed
                    MEVector3 position(0.0f, 0.0f, 0.0f); // name guessed
                    ReadIffFloat(p_reader, &rotation.m_x);
                    ReadIffFloat(p_reader, &rotation.m_y);
                    ReadIffFloat(p_reader, &rotation.m_z);
                    ReadIffFloat(p_reader, &position.m_x);
                    ReadIffFloat(p_reader, &position.m_y);
                    ReadIffFloat(p_reader, &position.m_z);
                    p_record->m_unk0x04 = METransform(rotation, position);
                    ReadIffString(p_reader, p_record->m_unk0x00);
                }
                else if (IsChunk(chunk, g_idCHOB)) {
                    MEVector3 rotation(0.0f, 0.0f, 0.0f); // name guessed
                    MEVector3 position(0.0f, 0.0f, 0.0f); // name guessed
                    ReadIffFloat(p_reader, &rotation.m_x);
                    ReadIffFloat(p_reader, &rotation.m_y);
                    ReadIffFloat(p_reader, &rotation.m_z);
                    ReadIffFloat(p_reader, &position.m_x);
                    ReadIffFloat(p_reader, &position.m_y);
                    ReadIffFloat(p_reader, &position.m_z);
                    p_record->m_unk0x50 = METransform(rotation, position);
                    ReadIffString(p_reader, p_record->m_unk0x4c);
                }
                else {
                    p_record->m_unk0x34 = 0;
                }
                chunk.Close();
            } while (p_chunk.NextChunk());
        }
    }
    p_chunk.Close();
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
inline void ReadIffVector(MEIFFReader& p_reader, MEVector3& p_vector)
{
    ReadIffFloat(p_reader, &p_vector.m_x);
    ReadIffFloat(p_reader, &p_vector.m_y);
    ReadIffFloat(p_reader, &p_vector.m_z);
}

// Reads the number chunk a LINK group starts with. name guessed
inline void ReadLinkId(MEIFFReader& p_reader, long* p_id)
{
    MEIFFReadChunk number(p_reader);
    ReadIffInt(p_reader, p_id);
    number.Close();
}

// Reads one LINK group: the link number, then the character behind it, or
// nothing when an earlier group already had that number. names guessed
inline void ReadLinkedCharacter(MEIFFReader& p_reader, MEIFFReadChunk& p_link,
                                CGameInfoWide*& p_character)
{
    long id;
    ReadLinkId(p_reader, &id);
    if (p_link.NextChunk()) {
        p_character = new CGameInfoWide;
        p_reader.AddLink(id, p_character);
        MEIFFReadChunk body(p_reader);
        ReadGameInfoCharacter(p_reader, body, p_character);
        body.Close();
    }
    else {
        p_character = (CGameInfoWide*) p_reader.FindLink(id);
    }
    p_link.Close();
}

// One championship (GCHM): its NAME, the tracks (GTLI), its transform and
// string (MNOB), and two lists of linked characters (GCLI and GCUL).
// names guessed
// FUNCTION: GRACHTEN 0x00402960
void ReadGameInfoChampionship(MEIFFReader& p_reader, MEIFFReadChunk& p_chunk,
                              CGameInfoBlock* p_block)
{
    if (p_chunk.IsGroup() && IsChunk(p_chunk, g_idGCHM)) {
        if (p_chunk.NextChunk()) {
            do {
                MEIFFReadChunk chunk(p_reader);
                if (IsChunk(chunk, g_idNAME)) {
                    ReadIffString(p_reader, p_block->m_unk0x00.m_unk0x38);
                }
                else if (IsChunk(chunk, g_idGTLI)) {
                    if (chunk.NextChunk()) {
                        do {
                            MEIFFReadChunk item(p_reader);
                            if (IsChunk(item, g_idGTRK)) {
                                CGameInfoPair* track = new CGameInfoPair;
                                if (track) {
                                    ReadGameInfoTrack(p_reader, item, track);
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
                    ReadIffVector(p_reader, rotation);
                    ReadIffVector(p_reader, position);
                    p_block->m_unk0x00.m_unk0x04.FUN_0046a4d0(rotation);
                    p_block->m_unk0x00.m_unk0x04.SetPosition(position);
                    ReadIffString(p_reader, p_block->m_unk0x00.m_unk0x00);
                }
                else if (IsChunk(chunk, g_idGCLI)) {
                    if (chunk.NextChunk()) {
                        do {
                            MEIFFReadChunk link(p_reader);
                            if (IsChunk(link, g_idLINK)) {
                                CGameInfoWide* character = NULL;
                                ReadLinkedCharacter(p_reader, link, character);
                                ((std::vector<CGameInfoWide*>&) p_block->m_unk0x4c).push_back(character);
                            }
                            link.Close();
                        } while (chunk.NextChunk());
                    }
                }
                else if (IsChunk(chunk, g_idGCUL)) {
                    if (chunk.NextChunk()) {
                        do {
                            MEIFFReadChunk link(p_reader);
                            if (IsChunk(link, g_idLINK)) {
                                CGameInfoWide* character = NULL;
                                ReadLinkedCharacter(p_reader, link, character);
                                ((std::vector<CGameInfoWide*>&) p_block->m_unk0x5c).push_back(character);
                            }
                            link.Close();
                        } while (chunk.NextChunk());
                    }
                }
                chunk.Close();
            } while (p_chunk.NextChunk());
        }
    }
    else {
        p_block->m_unk0x00.m_unk0x34 = 0;
    }
    p_chunk.Close();
}

// The chunk list behind a GTRK chunk, read into p_record: the NAME, SCFN and
// STFN strings, the transform behind MNOB (six numbers: three for the rotation
// and three for the position) and the record's own string. The byte at 0x34
// stays 1 only when every chunk in the list was one of those four. The file has
// to be open (the byte at 0x10) and its first chunk has to be GTRK; every way
// out closes the file again. names guessed
// FUNCTION: GRACHTEN 0x00402e70
void ReadGameInfoTrack(MEIFFReader& p_reader, MEIFFReadChunk& p_chunk,
                       CGameInfoPair* p_record)
{
    if (p_chunk.m_isGroup != 0 && IsChunk(p_chunk, g_idGTRK)) {
        p_record->m_unk0x34 = 1;
        if (p_chunk.NextChunk()) {
            do {
                MEIFFReadChunk chunk(p_reader);
                if (IsChunk(chunk, g_idNAME)) {
                    ReadIffString(p_reader, p_record->m_unk0x38);
                }
                else if (IsChunk(chunk, g_idMNOB)) {
                    float rgValues[6] = {0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f};
                    ReadIffFloat(p_reader, &rgValues[0]);
                    ReadIffFloat(p_reader, &rgValues[1]);
                    ReadIffFloat(p_reader, &rgValues[2]);
                    ReadIffFloat(p_reader, &rgValues[3]);
                    ReadIffFloat(p_reader, &rgValues[4]);
                    ReadIffFloat(p_reader, &rgValues[5]);
                    p_record->m_unk0x04.FUN_0046a4d0(*(MEVector3*) &rgValues[0]);
                    p_record->m_unk0x04.SetPosition(*(MEVector3*) &rgValues[3]);
                    ReadIffString(p_reader, p_record->m_unk0x00);
                }
                else if (IsChunk(chunk, g_idSCFN)) {
                    ReadIffString(p_reader, p_record->m_unk0x3c);
                }
                else if (IsChunk(chunk, g_idSTFN)) {
                    ReadIffString(p_reader, p_record->m_unk0x40);
                }
                else {
                    p_record->m_unk0x34 = 0;
                }
                chunk.Close();
            } while (p_chunk.NextChunk());
        }
    }
    p_chunk.Close();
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
CString MEIffID::GetText()
{
    CString strId;
    strId += (char) m_id;
    strId += (char) (m_id >> 8);
    strId += (char) (m_id >> 16);
    strId += (char) (m_id >> 24);
    return strId;
}
