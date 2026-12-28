/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
#include "gameinfo.h"

#include "../engine/memath.h"
#include "../engine/meutil.h"

#include <mmsystem.h>
#include <tchar.h>

// A chunk ID of the GINF chunk in Media\GameInfo.iff.
extern MEIffID g_idGINF;

// The classes here have no RTTI and are not named in the exe. The strings "\Media\GameInfo.iff" and
// "ERROR: %s, unexpected chunk %s, expected %s." show what it does: it reads
// the GINF chunk of Media\GameInfo.iff once, through the instance at
// 0x0051fc70.

DECOMP_SIZE_ASSERT(CGameInfoRecord, 0x3c)
DECOMP_SIZE_ASSERT(CTrackInfo, 0x44)
DECOMP_SIZE_ASSERT(CCharacterInfo, 0x8c)
DECOMP_SIZE_ASSERT(CChampionshipInfo, 0x6c)
DECOMP_SIZE_ASSERT(MEIFFReadChunk, 0x18)
DECOMP_SIZE_ASSERT(MEIFFReader, 0x38)
DECOMP_SIZE_ASSERT(CGameInfo, 0x10c)

// The one instance, made by GetGameInfo.
// GLOBAL: GRACHTEN 0x0051fc70
CGameInfo* g_gameInfo;

// Defined below, behind ~CGameInfo.
void ReadGameInfo(MEIFFReader& p_reader, MEIFFReadChunk& p_chunk, CGameInfo* p_info);

// Keep the full path alive until the parameter file closes.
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
// inlines the championship constructors, and through them the list that is built
// in the class body, but still calls CKeyDef's out-of-line one.
#pragma inline_depth(2)
// FUNCTION: GRACHTEN 0x00401870
CGameInfo::CGameInfo() :
    m_championships(),
    m_characters(),
    m_sightseeing(),
    m_easterEggs(CKeyAllocator()),
    m_unlockedCharacters()
{
    m_ok = LoadGameInfo(GetModulePath() + "\\Media\\GameInfo.iff", this);
}
#pragma inline_depth()

namespace std {
// The first pop_back in ~CGameInfo keeps the copy and destruction calls.
// The block list below inlines both.
template<>
inline vector<CCharacterInfo*>::iterator vector<CCharacterInfo*>::erase(iterator p_it)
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

// The two back() calls use the slot in CGameInfo directly.
static inline CCharacterInfo*& LastCharacter(CKeyDef& p_list)
{
    return ((std::vector<CCharacterInfo*>&) p_list).back();
}

// Deletes the two lists the loader filled, last entry first, and lets the
// compiler destruct the members. The entries in the lists were allocated by
// the loader, so ~CGameInfo really does delete them.
// FUNCTION: GRACHTEN 0x00401b00
CGameInfo::~CGameInfo()
{
    std::vector<CCharacterInfo*>& characters =
        *(std::vector<CCharacterInfo*>*) &m_characters;
    while (characters.size() != 0) {
        delete LastCharacter(m_characters);
        LastCharacter(m_characters) = NULL;
        characters.pop_back();
    }

    std::vector<CChampionshipInfo*>& championships =
        *(std::vector<CChampionshipInfo*>*) &m_championships;
    while (championships.size() != 0) {
        delete championships.back();
        championships.back() = NULL;
        championships.pop_back();
    }
}

// FUNCTION: GRACHTEN 0x00401c70
CCharacterInfo::~CCharacterInfo()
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
void DeleteGameInfo()
{
    delete g_gameInfo;
    g_gameInfo = NULL;
}

// FUNCTION: GRACHTEN 0x00401df0
CTrackInfo* CGameInfo::GetFirstTrack()
{
    return (CTrackInfo*) *GetFirstChampionship()->m_tracks.m_first;
}

// FUNCTION: GRACHTEN 0x00401e00
CChampionshipInfo* CGameInfo::GetFirstChampionship()
{
    return (CChampionshipInfo*) *m_championships.m_first;
}

// FUNCTION: GRACHTEN 0x00401e10
CCharacterInfo* CGameInfo::GetFirstCharacter()
{
    return (CCharacterInfo*) *m_characters.m_first;
}

// FUNCTION: GRACHTEN 0x00401e20
int CGameInfo::FindChampionship(CChampionshipInfo* p_championship)
{
    std::vector<CChampionshipInfo*>& rItems = GetChampionships();
    unsigned int i = 0;
    while (i < rItems.size()) {
        if (rItems[i] == p_championship) {
            return i;
        }
        i++;
    }
    return -1;
}

// FUNCTION: GRACHTEN 0x00401e60
int CGameInfo::FindChampionshipByName(const CString& p_name)
{
    std::vector<CChampionshipInfo*>& rItems = *(std::vector<CChampionshipInfo*>*) &m_championships;
    unsigned int i = 0;
    while (i < rItems.size()) {
        if (_tcscmp(rItems[i]->m_info.m_name, p_name) == 0) {
            return i;
        }
        i++;
    }
    return -1;
}

// FUNCTION: GRACHTEN 0x00401eb0
CChampionshipInfo* CGameInfo::GetRandomChampionship()
{
    std::vector<CChampionshipInfo*>& rItems = GetChampionships();
    return rItems[MERandom(rItems.size())];
}

// FUNCTION: GRACHTEN 0x00401ee0
bool CGameInfo::IsCharacterUnlocked(CCharacterInfo* p_character)
{
    std::vector<unsigned long>& rItems = *(std::vector<unsigned long>*) &m_unlockedCharacters;
    unsigned int i = 0;
    while (i < rItems.size()) {
        if (m_unlockedCharacters.m_first[i] == (unsigned long) p_character) {
            return true;
        }
        i++;
    }
    return false;
}

// More chunk IDs from engine/assets/meiffid.cpp. They are declared here and not in
// gameinfo.h because extra lines there move registers in CTrackMenu::Open
// (0x0041e3a0).
extern MEIffID g_idGTLI; // "GTLI"
extern MEIffID g_idGCLI; // "GCLI"
extern MEIffID g_idGCUL; // "GCUL"
extern MEIffID g_idGCHL; // "GCHL"
extern MEIffID g_idGCHM; // "GCHM"
extern MEIffID g_idSSEE; // "SSEE"
extern MEIffID g_idEEGG; // "EEGG"
extern MEIffID g_idLINK; // "LINK"
extern MEIffID g_idNAME; // "NAME"
extern MEIffID g_idPROP; // "PROP"

// Compare a chunk's ID. The loaders below need small inline helpers like these:
// they use up inline budget, which is what keeps vector::insert a call there.
inline bool IsSameId(const MEIffID& p_a, const MEIffID& p_b)
{
    return p_a.m_id == p_b.m_id;
}

inline const MEIffID& GetChunkId(MEIFFReadChunk& p_chunk)
{
    return p_chunk.m_id;
}

inline bool IsChunk(MEIFFReadChunk& p_chunk, const MEIffID& p_id)
{
    return IsSameId(GetChunkId(p_chunk), p_id);
}

// Declared here because the loader below calls them first.
void ReadGameInfoCharacter(MEIFFReader& p_reader, MEIFFReadChunk& p_chunk,
                           CCharacterInfo* p_record);
void ReadGameInfoChampionship(MEIFFReader& p_reader, MEIFFReadChunk& p_chunk,
                              CChampionshipInfo* p_championship);

// The chunks behind GINF, in a fixed order: the characters (GCHR), the second
// character list (GCUL), the championships (GCHL) and the two CGameInfo
// holds itself (SSEE and EEGG). Characters are stored behind a link number: the
// first time with the record itself, after that with the number alone.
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
                        CCharacterInfo* character;
                        MEIFFReadChunk number(p_reader);
                        long id;
                        ReadIffInt(p_reader, &id);
                        number.Close();
                        if (link.NextChunk()) {
                            character = new CCharacterInfo;
                            p_reader.AddLink(id, character);
                            MEIFFReadChunk body(p_reader);
                            ReadGameInfoCharacter(p_reader, body, character);
                            body.Close();
                        }
                        else {
                            character = (CCharacterInfo*) p_reader.FindLink(id);
                        }
                        link.Close();
                        ((std::vector<CCharacterInfo*>&) p_info->m_characters).push_back(character);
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
                        CCharacterInfo* character = NULL;
                        MEIFFReadChunk number(p_reader);
                        long id;
                        ReadIffInt(p_reader, &id);
                        number.Close();
                        if (link.NextChunk()) {
                            character = new CCharacterInfo;
                            p_reader.AddLink(id, character);
                            MEIFFReadChunk body(p_reader);
                            ReadGameInfoCharacter(p_reader, body, character);
                            body.Close();
                        }
                        else {
                            character = (CCharacterInfo*) p_reader.FindLink(id);
                        }
                        link.Close();
                        ((std::vector<CCharacterInfo*>&) p_info->m_unlockedCharacters).push_back(character);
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
                        CChampionshipInfo* championship = new CChampionshipInfo(CKeyAllocator());
                        if (championship) {
                            ReadGameInfoChampionship(p_reader, chunk, championship);
                            ((std::vector<CChampionshipInfo*>&) p_info->m_championships).push_back(championship);
                        }
                    }
                    chunk.Close();
                } while (championships.NextChunk());
            }
            championships.Close();
        }

        MEIFFReadChunk sightseeing(p_reader);
        if (IsChunk(sightseeing, g_idSSEE)) {
            if (sightseeing.NextChunk()) {
                do {
                    MEIFFReadChunk chunk(p_reader);
                    if (IsChunk(chunk, g_idGCHM)) {
                        ReadGameInfoChampionship(p_reader, chunk, &p_info->m_sightseeing);
                    }
                    chunk.Close();
                } while (sightseeing.NextChunk());
            }
            sightseeing.Close();
        }

        MEIFFReadChunk easterEggs(p_reader);
        if (IsChunk(easterEggs, g_idEEGG)) {
            if (easterEggs.NextChunk()) {
                do {
                    MEIFFReadChunk chunk(p_reader);
                    if (IsChunk(chunk, g_idGCHM)) {
                        ReadGameInfoChampionship(p_reader, chunk, &p_info->m_easterEggs);
                    }
                    chunk.Close();
                } while (easterEggs.NextChunk());
            }
            easterEggs.Close();
        }
    }
    else {
        p_info->m_ok = 0;
    }
    p_chunk.Close();
}

// The loader builds these with operator new (0x00401fef); the base class's
// constructor is inlined here, the five own strings and the second transform
// are not.
// FUNCTION: GRACHTEN 0x00402460
CCharacterInfo::CCharacterInfo()
{
}

// The chunk list behind a GCHR chunk, read into p_record: the NAME string,
// three DESC strings, three PROP numbers, the GMOB string, and twice six
// numbers (rotation, then position) with a string: MNOB for the record's own
// transform, CHOB for the second one. Like ReadGameInfoTrack, any other chunk
// clears the byte at 0x34, but nothing sets it first.
// FUNCTION: GRACHTEN 0x00402500
void ReadGameInfoCharacter(MEIFFReader& p_reader, MEIFFReadChunk& p_chunk,
                           CCharacterInfo* p_record)
{
    if (p_chunk.m_isGroup != 0 && IsChunk(p_chunk, g_gameInfoIdGCHR)) {
        if (p_chunk.NextChunk()) {
            do {
                MEIFFReadChunk chunk(p_reader);
                if (IsChunk(chunk, g_idNAME)) {
                    ReadIffString(p_reader, p_record->m_name);
                }
                else if (IsChunk(chunk, g_gameInfoIdDESC)) {
                    ReadIffString(p_reader, p_record->m_description1);
                    ReadIffString(p_reader, p_record->m_description2);
                    ReadIffString(p_reader, p_record->m_description3);
                }
                else if (IsChunk(chunk, g_idPROP)) {
                    long value;
                    ReadIffInt(p_reader, &value);
                    p_record->m_speed = value;
                    ReadIffInt(p_reader, &value);
                    p_record->m_acceleration = value;
                    ReadIffInt(p_reader, &value);
                    p_record->m_steering = value;
                }
                else if (IsChunk(chunk, g_gameInfoIdGMOB)) {
                    ReadIffString(p_reader, p_record->m_boatFile);
                }
                else if (IsChunk(chunk, g_gameInfoIdMNOB)) {
                    MEVector3 rotation(0.0f, 0.0f, 0.0f);
                    MEVector3 position(0.0f, 0.0f, 0.0f);
                    ReadIffFloat(p_reader, &rotation.m_x);
                    ReadIffFloat(p_reader, &rotation.m_y);
                    ReadIffFloat(p_reader, &rotation.m_z);
                    ReadIffFloat(p_reader, &position.m_x);
                    ReadIffFloat(p_reader, &position.m_y);
                    ReadIffFloat(p_reader, &position.m_z);
                    p_record->m_transform = METransform(rotation, position);
                    ReadIffString(p_reader, p_record->m_model);
                }
                else if (IsChunk(chunk, g_gameInfoIdCHOB)) {
                    MEVector3 rotation(0.0f, 0.0f, 0.0f);
                    MEVector3 position(0.0f, 0.0f, 0.0f);
                    ReadIffFloat(p_reader, &rotation.m_x);
                    ReadIffFloat(p_reader, &rotation.m_y);
                    ReadIffFloat(p_reader, &rotation.m_z);
                    ReadIffFloat(p_reader, &position.m_x);
                    ReadIffFloat(p_reader, &position.m_y);
                    ReadIffFloat(p_reader, &position.m_z);
                    p_record->m_characterTransform = METransform(rotation, position);
                    ReadIffString(p_reader, p_record->m_characterModel);
                }
                else {
                    p_record->m_ok = 0;
                }
                chunk.Close();
            } while (p_chunk.NextChunk());
        }
    }
    p_chunk.Close();
}

// Deletes the tracks; the compiler frees the lists and the characters. The
// original expands one less level of inline here than this build does by
// default: its ~CTrackInfo leaves the record's own destructor as a call.
// The original calls ~CChampionshipInfo from ~CGameInfo; /Ob2 would inline it.
#pragma auto_inline(off)
#pragma inline_depth(2)
// FUNCTION: GRACHTEN 0x004027b0
CChampionshipInfo::~CChampionshipInfo()
{
    while (((std::vector<CTrackInfo*>&) m_tracks).size() != 0) {
        delete ((std::vector<CTrackInfo*>&) m_tracks).back();
        ((std::vector<CTrackInfo*>&) m_tracks).back() = NULL;
        ((std::vector<CTrackInfo*>&) m_tracks).pop_back();
    }
}

#pragma inline_depth()
#pragma auto_inline(on)

// FUNCTION: GRACHTEN 0x004028e0
bool CChampionshipInfo::IsCharacterUnlocked(CCharacterInfo* p_character)
{
    std::vector<unsigned long>& rItems = *(std::vector<unsigned long>*) &m_unlockedCharacters;
    unsigned int i = 0;
    while (i < rItems.size()) {
        if (m_unlockedCharacters.m_first[i] == (unsigned long) p_character) {
            return true;
        }
        i++;
    }
    return false;
}

// FUNCTION: GRACHTEN 0x00402920
CTrackInfo* CChampionshipInfo::GetRandomTrack()
{
    return GetTracks()[MERandom(GetTracks().size())];
}

// Reads three numbers.
inline void ReadIffVector(MEIFFReader& p_reader, MEVector3& p_vector)
{
    ReadIffFloat(p_reader, &p_vector.m_x);
    ReadIffFloat(p_reader, &p_vector.m_y);
    ReadIffFloat(p_reader, &p_vector.m_z);
}

// Reads the number chunk a LINK group starts with.
inline void ReadLinkId(MEIFFReader& p_reader, long* p_id)
{
    MEIFFReadChunk number(p_reader);
    ReadIffInt(p_reader, p_id);
    number.Close();
}

// Reads one LINK group: the link number, then the character behind it, or
// nothing when an earlier group already had that number.
inline void ReadLinkedCharacter(MEIFFReader& p_reader, MEIFFReadChunk& p_link,
                                CCharacterInfo*& p_character)
{
    long id;
    ReadLinkId(p_reader, &id);
    if (p_link.NextChunk()) {
        p_character = new CCharacterInfo;
        p_reader.AddLink(id, p_character);
        MEIFFReadChunk body(p_reader);
        ReadGameInfoCharacter(p_reader, body, p_character);
        body.Close();
    }
    else {
        p_character = (CCharacterInfo*) p_reader.FindLink(id);
    }
    p_link.Close();
}

// One championship (GCHM): its NAME, the tracks (GTLI), its transform and
// string (MNOB), and two lists of linked characters (GCLI and GCUL).
// FUNCTION: GRACHTEN 0x00402960
void ReadGameInfoChampionship(MEIFFReader& p_reader, MEIFFReadChunk& p_chunk,
                              CChampionshipInfo* p_championship)
{
    if (p_chunk.IsGroup() && IsChunk(p_chunk, g_idGCHM)) {
        if (p_chunk.NextChunk()) {
            do {
                MEIFFReadChunk chunk(p_reader);
                if (IsChunk(chunk, g_idNAME)) {
                    ReadIffString(p_reader, p_championship->m_info.m_name);
                }
                else if (IsChunk(chunk, g_idGTLI)) {
                    if (chunk.NextChunk()) {
                        do {
                            MEIFFReadChunk item(p_reader);
                            if (IsChunk(item, g_gameInfoIdGTRK)) {
                                CTrackInfo* track = new CTrackInfo;
                                if (track) {
                                    ReadGameInfoTrack(p_reader, item, track);
                                    ((std::vector<CTrackInfo*>&) p_championship->m_tracks).push_back(track);
                                }
                            }
                            item.Close();
                        } while (chunk.NextChunk());
                    }
                }
                else if (IsChunk(chunk, g_gameInfoIdMNOB)) {
                    MEVector3 rotation(0.0f, 0.0f, 0.0f);
                    MEVector3 position(0.0f, 0.0f, 0.0f);
                    ReadIffVector(p_reader, rotation);
                    ReadIffVector(p_reader, position);
                    p_championship->m_info.m_transform.SetAngles(rotation);
                    p_championship->m_info.m_transform.SetPosition(position);
                    ReadIffString(p_reader, p_championship->m_info.m_model);
                }
                else if (IsChunk(chunk, g_idGCLI)) {
                    if (chunk.NextChunk()) {
                        do {
                            MEIFFReadChunk link(p_reader);
                            if (IsChunk(link, g_idLINK)) {
                                CCharacterInfo* character = NULL;
                                ReadLinkedCharacter(p_reader, link, character);
                                ((std::vector<CCharacterInfo*>&) p_championship->m_characters).push_back(character);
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
                                CCharacterInfo* character = NULL;
                                ReadLinkedCharacter(p_reader, link, character);
                                ((std::vector<CCharacterInfo*>&) p_championship->m_unlockedCharacters).push_back(character);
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
        p_championship->m_info.m_ok = 0;
    }
    p_chunk.Close();
}

// The chunk list behind a GTRK chunk, read into p_record: the NAME, SCFN and
// STFN strings, the transform behind MNOB (six numbers: three for the rotation
// and three for the position) and the record's own string. The byte at 0x34
// stays 1 only when every chunk in the list was one of those four. The file has
// to be open (the byte at 0x10) and its first chunk has to be GTRK; every way
// out closes the file again.
// FUNCTION: GRACHTEN 0x00402e70
void ReadGameInfoTrack(MEIFFReader& p_reader, MEIFFReadChunk& p_chunk,
                       CTrackInfo* p_record)
{
    if (p_chunk.m_isGroup != 0 && IsChunk(p_chunk, g_gameInfoIdGTRK)) {
        p_record->m_ok = 1;
        if (p_chunk.NextChunk()) {
            do {
                MEIFFReadChunk chunk(p_reader);
                if (IsChunk(chunk, g_idNAME)) {
                    ReadIffString(p_reader, p_record->m_name);
                }
                else if (IsChunk(chunk, g_gameInfoIdMNOB)) {
                    float rgValues[6] = {0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f};
                    ReadIffFloat(p_reader, &rgValues[0]);
                    ReadIffFloat(p_reader, &rgValues[1]);
                    ReadIffFloat(p_reader, &rgValues[2]);
                    ReadIffFloat(p_reader, &rgValues[3]);
                    ReadIffFloat(p_reader, &rgValues[4]);
                    ReadIffFloat(p_reader, &rgValues[5]);
                    p_record->m_transform.SetAngles(*(MEVector3*) &rgValues[0]);
                    p_record->m_transform.SetPosition(*(MEVector3*) &rgValues[3]);
                    ReadIffString(p_reader, p_record->m_model);
                }
                else if (IsChunk(chunk, g_gameInfoIdSCFN)) {
                    ReadIffString(p_reader, p_record->m_sceneryFile);
                }
                else if (IsChunk(chunk, g_gameInfoIdSTFN)) {
                    ReadIffString(p_reader, p_record->m_stageFile);
                }
                else {
                    p_record->m_ok = 0;
                }
                chunk.Close();
            } while (p_chunk.NextChunk());
        }
    }
    p_chunk.Close();
}

// VC6 drops the empty loop but keeps the iterator's initial value. Only
// the destructors in this file need the inline definition.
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
// ConcatInPlace with the character's stack address.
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
