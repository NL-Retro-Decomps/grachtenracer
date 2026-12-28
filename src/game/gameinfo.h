/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
// The classes in this file have no virtual functions and so no RTTI. Their
// names are ours; the chunk IDs and the text of GameInfo.iff show what the
// fields hold.

#ifndef GAMEINFO_H
#define GAMEINFO_H

#include <afx.h>
#include <iosfwd>
#include <map>
#include <vector>

#include "decomp.h"
#include "engine/metransform.h"

// Same class as the one in engine/assets/meiffid.cpp; that one has no header yet.
// name guessed
class MEIffID {
public:
    MEIffID() {}
    MEIffID(unsigned long p_id) : m_id(p_id) {}

    CString GetText(); // 0x00403040, name guessed

    unsigned long m_id; // 0x00
};

// The temporary used in CObjectList's initializer. name guessed
class KeyDefaults {
public:
    unsigned char rgch[4];
};

// The layout of a VC6 vector of dwords. The first byte comes from the
// empty allocator. The lists store different pointer types in those dwords.
typedef std::allocator<unsigned long> CKeyAllocator; // name guessed

class CKeyDef { // SIZE 0x10, name guessed
public:
    explicit CKeyDef(const CKeyAllocator& p_allocator); // 0x0048d010, name guessed
    __forceinline CKeyDef() : m_allocator(CKeyAllocator()), m_first(NULL), m_last(NULL), m_end(NULL) {}

    ~CKeyDef(); // 0x00402fe0

    CKeyAllocator m_allocator; // 0x00, name guessed
    unsigned long* m_first;    // 0x04, name guessed
    unsigned long* m_last;     // 0x08, name guessed
    unsigned long* m_end;      // 0x0c, name guessed
};

// What the championships, the tracks and the characters share: what the menus
// show of them. GameInfo.iff holds it as NAME and MNOB.
class CGameInfoRecord { // SIZE 0x3c
public:
    // FUNCTION: GRACHTEN 0x00402e10
    CGameInfoRecord() : m_ok(0) {}

    // FUNCTION: GRACHTEN 0x00401d00
    ~CGameInfoRecord() {} // compiler generated

    CString m_model;         // 0x00, the file of the model in the menu
    METransform m_transform; // 0x04, where it stands
    unsigned char m_ok;      // 0x34, set for a track that held only known chunks
    CString m_name;          // 0x38
};

// One track (GTRK).
class CTrackInfo : public CGameInfoRecord { // SIZE 0x44
public:
    CString m_sceneryFile; // 0x3c, SCFN: the city, media\locations\...\scenery.iff
    CString m_stageFile;   // 0x40, STFN: the course through it, stage.iff
};

// One character and the boat that goes with it (GCHR). m_model is the boat.
class CCharacterInfo : public CGameInfoRecord { // SIZE 0x8c
public:
    ~CCharacterInfo(); // 0x00401c70
    CCharacterInfo();  // 0x00402460

    CString m_description1; // 0x3c, DESC: three lines of text
    CString m_description2; // 0x40
    CString m_description3; // 0x44
    CString m_boatFile;     // 0x48, GMOB: the boat's settings.bct
    CString m_characterModel;         // 0x4c, CHOB
    METransform m_characterTransform; // 0x50
    // PROP: what the character menu says of the boat, 0 bad, 1 average, 2 good.
    unsigned long m_speed;        // 0x80
    unsigned long m_acceleration; // 0x84
    unsigned long m_steering;     // 0x88
};

// One championship (GCHM): its tracks and who races in it.
// The two constructors keep the first list inline in one CGameInfo member and
// a call in the other, as the exe has it.
class CChampionshipInfo { // SIZE 0x6c
public:
    __forceinline CChampionshipInfo() :
        m_tracks(), m_characters(CKeyAllocator()), m_unlockedCharacters(CKeyAllocator()) {}
    __forceinline explicit CChampionshipInfo(const CKeyAllocator& p_allocator) :
        m_tracks(p_allocator), m_characters(CKeyAllocator()), m_unlockedCharacters(CKeyAllocator()) {}

    ~CChampionshipInfo(); // 0x004027b0, deletes the tracks

    // Whether a player who won this championship may choose the character.
    bool IsCharacterUnlocked(CCharacterInfo* p_character); // 0x004028e0
    CTrackInfo* GetRandomTrack(); // 0x00402920

    // The lists as what they hold.
    std::vector<CTrackInfo*>& GetTracks() { return (std::vector<CTrackInfo*>&) m_tracks; }
    std::vector<CCharacterInfo*>& GetCharacters() { return (std::vector<CCharacterInfo*>&) m_characters; }

    CGameInfoRecord m_info;       // 0x00
    CKeyDef m_tracks;             // 0x3c, GTLI
    CKeyDef m_characters;         // 0x4c, GCLI: the racers
    CKeyDef m_unlockedCharacters; // 0x5c, GCUL
};

// One chunk of an IFF file being read. The constructor reads its header, Close()
// moves past its end. A group (FORM) holds more chunks: NextChunk().
class MEIFFReader;
class MEIFFOStream;
class MEIFFReadChunk { // SIZE 0x18
public:
    MEIFFReadChunk(MEIFFReader& p_reader); // 0x004658a0

    void Close(); // 0x00465b90

    // Moves to the next chunk of the file; false when the file has no more
    // chunks.
    bool NextChunk(); // 0x00465a50

    MEIFFReader* m_reader;   // 0x00
    MEIffID m_id;            // 0x04, the chunk ID or the ID following FORM
    long m_size;             // 0x08, binary chunk size
    long m_sizePosition;     // 0x0c, file position of the size field
    unsigned char m_isGroup; // 0x10, set for a FORM group
    int m_outerDepth;        // 0x14, brace depth before opening the chunk

    MEIFFReader* GetReader() { return m_reader; }
    unsigned char IsGroup() { return m_isGroup; }
};

// Read one value from a chunk: as text, or as raw bytes from a binary file.
// ReadIffString takes a quoted string, or one with its length in front.
void ReadIffBool(MEIFFReader& p_reader, bool* p_out); // 0x00465f70
void ReadIffByte(MEIFFReader& p_reader, unsigned char* p_out); // 0x00465fc0
void ReadIffShort(MEIFFReader& p_reader, unsigned short* p_out); // 0x00466010
void ReadIffInt(MEIFFReader& p_reader, long* p_out); // 0x00466060
void ReadIffLong(MEIFFReader& p_reader, long* p_out); // 0x004660a0
void ReadIffULong(MEIFFReader& p_reader, unsigned long* p_out); // 0x004660e0
// p_size raw bytes; only from a binary file.
void ReadIffBytes(MEIFFReader& p_reader, void* p_out, int p_size); // 0x004666a0
void ReadIffFloat(MEIFFReader& p_reader, float* p_out); // 0x00466120
void ReadIffString(MEIFFReader& p_reader, CString& p_out); // 0x00466160
void ReadIffGuid(MEIFFReader& p_reader, GUID* p_out); // 0x00466540

// Write one value, the counterparts of the readers: as text, or as raw bytes
// to a binary file.
void WriteIffFloat(MEIFFOStream& p_writer, float p_value); // 0x004667d0

void WriteIffBool(MEIFFOStream& p_writer, bool p_value); // 0x004666d0
void WriteIffByte(MEIFFOStream& p_writer, unsigned char p_value); // 0x00466710
void WriteIffInt(MEIFFOStream& p_writer, long p_value); // 0x00466750
void WriteIffULong(MEIFFOStream& p_writer, unsigned long p_value); // 0x00466790

void WriteIffString(MEIFFOStream& p_writer, const CString& p_value); // 0x00466810
void WriteIffGuid(MEIFFOStream& p_writer, const GUID& p_value); // 0x00466990, as text or 16 bytes
void WriteIffBytes(MEIFFOStream& p_writer, const void* p_data, int p_size); // 0x00466af0, only to a binary file

// One chunk of a file being written, the counterpart of MEIFFReadChunk: the
// constructor opens the chunk and writes its ID. End() closes the text
// block or fills in the reserved binary length. The save functions build one as a
// local per chunk and call End() themselves; no destructor runs.
class MEIFFWriteChunk { // SIZE 0x28
public:
    MEIFFWriteChunk(MEIFFOStream& p_writer, const MEIffID& p_id, bool p_group); // 0x00465c10
    void End();                                                                // 0x00465d80

    MEIFFOStream* m_writer;         // 0x00
    MEIffID m_id;                  // 0x04, the chunk ID
    std::streampos m_sizePosition; // 0x08, reserved binary length
    bool m_isGroup;                // 0x20
    undefined m_unk0x21[0x07];     // 0x21
};

// The chunk IDs the game info file holds; they live with the other IDs in
// engine/assets/meiffid.cpp. names guessed
extern MEIffID g_gameInfoIdGTRK; // "GTRK"
extern MEIffID g_gameInfoIdMNOB; // "MNOB"
extern MEIffID g_gameInfoIdSCFN; // "SCFN"
extern MEIffID g_gameInfoIdSTFN; // "STFN"
extern MEIffID g_gameInfoIdGCHR; // "GCHR"
extern MEIffID g_gameInfoIdDESC; // "DESC"
extern MEIffID g_gameInfoIdGMOB; // "GMOB"
extern MEIffID g_gameInfoIdCHOB; // "CHOB"

// Reads the track chunk (GTRK) of the game info file into p_record: the NAME,
// SCFN and STFN strings and the transform behind MNOB. p_record's byte at 0x34
// stays 1 only when every chunk in the list was one of those four. name guessed
void ReadGameInfoTrack(MEIFFReader& p_reader, MEIFFReadChunk& p_chunk,
                       CTrackInfo* p_record); // name guessed

// Gets the share of the file read so far, 0 to 1. name guessed
typedef void (*MEIFFProgressFunc)(float p_progress);

// An IFF file being read, as text or binary. MEIFFOStream (appfile.h) writes one.
class MEIFFReader { // SIZE 0x38
public:
    MEIFFReader(const char* p_name); // 0x00464f20
    ~MEIFFReader();                  // 0x00465160

    void SetProgress(MEIFFProgressFunc p_callback, float p_step); // 0x00465230

    // One character of a text file, and putting one back; both keep the brace
    // depth and the quote flag up to date.
    char GetChar();           // 0x00465250
    void UngetChar(char p_c); // 0x004652a0

    // For reading: remembers which object a link ID stands for, and finds it
    // again (NULL for 0).
    void AddLink(long p_id, void* p_object); // 0x00465300
    void* FindLink(long p_id);               // 0x004653d0

    unsigned char m_ok;               // 0x00, false when the file could not be opened or is too small
    FILE* m_file;                     // 0x04
    unsigned long m_size;             // 0x08, of the file in bytes
    unsigned char m_binary;           // 0x0c
    int m_depth;                      // 0x10, brace depth; Close() counts { and } in it
    unsigned char m_inQuotes;         // 0x14, set inside a quoted string
    std::map<long, void*> m_links;    // 0x18, the objects read so far by link ID
    MEIFFProgressFunc m_progressFunc; // 0x2c, set by SetProgress
    float m_progressStep;             // 0x30, set by SetProgress: the least change reported
    float m_progress;                 // 0x34, the share last reported
};

// The insert AddLink's std::map calls out of line. name guessed
// TEMPLATE: GRACHTEN 0x00467b00
// ?_Insert@?$_Tree@JU?$pair@$$CBJPAX@std@@U_Kfn@?$map@JPAXU?$less@J@std@@V?$allocator@PAX@2@@2@U?$less@J@2@V?$allocator@PAX@2@@std@@IAE?AViterator@12@PAU_Node@12@0ABU?$pair@$$CBJPAX@2@@Z

// The erase the map's destructor and clear call out of line.
// TEMPLATE: GRACHTEN 0x00467ac0
// ?_Erase@?$_Tree@JU?$pair@$$CBJPAX@std@@U_Kfn@?$map@JPAXU?$less@J@std@@V?$allocator@PAX@2@@2@U?$less@J@2@V?$allocator@PAX@2@@std@@IAEXPAU_Node@12@@Z

// The map's destructor, out of line: MEIFFReader's constructor unwinds
// m_links through it. name guessed
// TEMPLATE: GRACHTEN 0x004650a0
// ??1?$map@JPAXU?$less@J@std@@V?$allocator@PAX@2@@std@@QAE@XZ

// What Media\GameInfo.iff holds: the characters, the championships and the two
// special ones.
class CGameInfo { // SIZE 0x10c
public:
    CGameInfo();  // 0x00401870, reads the file
    ~CGameInfo(); // 0x00401b00

    // The first of each, which is what the game starts with. Nothing checks
    // that there is one.
    CTrackInfo* GetFirstTrack();               // 0x00401df0
    CChampionshipInfo* GetFirstChampionship(); // 0x00401e00
    CCharacterInfo* GetFirstCharacter();       // 0x00401e10

    // The place of a championship, or -1.
    int FindChampionship(CChampionshipInfo* p_championship); // 0x00401e20
    int FindChampionshipByName(const CString& p_name);       // 0x00401e60
    CChampionshipInfo* GetRandomChampionship();              // 0x00401eb0

    // Whether a player who has not won anything yet may choose the character.
    bool IsCharacterUnlocked(CCharacterInfo* p_character); // 0x00401ee0

    // The lists as what they hold.
    std::vector<CChampionshipInfo*>& GetChampionships() { return (std::vector<CChampionshipInfo*>&) m_championships; }
    std::vector<CCharacterInfo*>& GetCharacters() { return (std::vector<CCharacterInfo*>&) m_characters; }

    CKeyDef m_championships;         // 0x00, GCHL
    CKeyDef m_characters;            // 0x10, GCLI: all of them
    CChampionshipInfo m_sightseeing; // 0x20, SSEE
    CChampionshipInfo m_easterEggs;  // 0x8c, EEGG: the hidden tracks
    unsigned char m_ok;              // 0xf8, the file was read
    CKeyDef m_unlockedCharacters;    // 0xfc, GCUL
};

// Makes the one CGameInfo the first time and returns it.
CGameInfo* GetGameInfo(); // 0x00401d50

// Deletes it again and clears the pointer. Called from two places in the
// game code (0x00405764 and 0x00407b1d).
void DeleteGameInfo(); // 0x00401dc0

// The path of the .exe. name guessed
CString GetModulePath(); // 0x00469ae0

// Makes p_path relative to the folder p_base. name guessed
void MakeRelativePath(CString& p_path, const CString& p_base); // 0x00469940, name guessed

// The iostream inserter for text and the check it starts with, instantiated
// from VC6's <ostream> by the writers in gameinfoparams.cpp.
// TEMPLATE: GRACHTEN 0x00467fd0
// ??6std@@YAAAV?$basic_ostream@DU?$char_traits@D@std@@@0@AAV10@PBD@Z

// TEMPLATE: GRACHTEN 0x00467a40
// ?opfx@?$basic_ostream@DU?$char_traits@D@std@@@std@@QAE_NXZ

// The number inserters and write() of the same ostream, instantiated from
// VC6's <ostream> by the parameter writers. int and long, and unsigned int and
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

// The same ostream's put, called by the original chunk constructor
// (0x00465c10).
// TEMPLATE: GRACHTEN 0x00467650
// ?put@?$basic_ostream@DU?$char_traits@D@std@@@std@@QAEAAV12@D@Z

// TEMPLATE: GRACHTEN 0x004677c0
// ?write@?$basic_ostream@DU?$char_traits@D@std@@@std@@QAEAAV12@PBDH@Z

#endif // GAMEINFO_H
