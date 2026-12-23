// None of the classes in this file have RTTI (they have no virtual
// functions), so every name here is a guess.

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

// One record of the game info: two strings and a transform. name guessed
class CGameInfoRecord { // SIZE 0x3c
public:
    // FUNCTION: GRACHTEN 0x00402e10
    CGameInfoRecord() : m_unk0x34(0) {} // name guessed

    // FUNCTION: GRACHTEN 0x00401d00
    ~CGameInfoRecord() {} // compiler generated, name guessed

    CString m_unk0x00; // 0x00
    METransform m_unk0x04; // 0x04
    unsigned char m_unk0x34; // 0x34
    CString m_unk0x38; // 0x38
};

// A CGameInfoRecord with five more strings behind it. CGameInfo keeps the
// pointers to these in the vector at 0x10, and ~CGameInfo (0x00401b00)
// destructs them before operator delete.
// name guessed
class CGameInfoStrings : public CGameInfoRecord { // SIZE 0x50
public:
    ~CGameInfoStrings(); // 0x00401c70, name guessed

    CString m_unk0x3c; // 0x3c, name guessed
    CString m_unk0x40; // 0x40, name guessed
    CString m_unk0x44; // 0x44, name guessed
    CString m_unk0x48; // 0x48, name guessed
    CString m_unk0x4c; // 0x4c, name guessed
};

// A CGameInfoRecord with two more strings: 0x44 bytes. The loader allocates
// these with operator new (0x00402a25) and puts them in the list behind the
// first key slot of a CGameInfoBlock; ~CGameInfoBlock deletes them again.
// name guessed
class CGameInfoPair : public CGameInfoRecord { // SIZE 0x44
public: // members name guessed
    CString m_unk0x3c; // 0x3c
    CString m_unk0x40; // 0x40
};

// A CGameInfoRecord with five more strings, a second transform and three
// dwords at the end that no constructor touches. The loader allocates 0x8c
// bytes for one (0x00401fef) and pushes the result onto the same list as the
// CGameInfoStrings objects, so ~CGameInfo destructs them with ~CGameInfoStrings.
// name guessed
class CGameInfoWide : public CGameInfoRecord { // SIZE 0x8c
public: // members name guessed
    CGameInfoWide(); // 0x00402460, name guessed

    CString m_unk0x3c; // 0x3c
    CString m_unk0x40; // 0x40
    CString m_unk0x44; // 0x44
    CString m_unk0x48; // 0x48
    CString m_unk0x4c; // 0x4c
    METransform m_unk0x50; // 0x50
    unsigned long m_unk0x80; // 0x80
    unsigned long m_unk0x84; // 0x84
    unsigned long m_unk0x88; // 0x88
};

// A record plus three key slots, 0x6c bytes. The loader builds these with
// operator new (0x0040224d) and keeps the pointers in CGameInfo's list at 0x00.
// CGameInfo also holds two blocks at 0x20 and 0x8c. Only the block at 0x20
// builds the first key slot inline. All names guessed.
class CGameInfoBlock { // SIZE 0x6c
public:
    __forceinline CGameInfoBlock() :
        m_unk0x3c(), m_unk0x4c(CKeyAllocator()), m_unk0x5c(CKeyAllocator()) {}
    __forceinline explicit CGameInfoBlock(const CKeyAllocator& p_allocator) :
        m_unk0x3c(p_allocator), m_unk0x4c(CKeyAllocator()), m_unk0x5c(CKeyAllocator()) {}

    ~CGameInfoBlock(); // 0x004027b0, name guessed

    // The key slots at 0x3c and 0x5c have the layout of std::vectors of
    // dwords here (data pointers at +0x04 and +0x08). names guessed
    bool HasValue(unsigned long p_value); // 0x004028e0, name guessed
    unsigned long GetRandomValue(); // 0x00402920, name guessed

    CGameInfoRecord m_unk0x00; // 0x00
    CKeyDef m_unk0x3c;         // 0x3c
    CKeyDef m_unk0x4c;         // 0x4c
    CKeyDef m_unk0x5c;         // 0x5c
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
extern MEIffID g_idGTRK; // "GTRK"
extern MEIffID g_idNAME; // "NAME"
extern MEIffID g_idMNOB; // "MNOB"
extern MEIffID g_idSCFN; // "SCFN"
extern MEIffID g_idSTFN; // "STFN"
extern MEIffID g_idGCHR; // "GCHR"
extern MEIffID g_idDESC; // "DESC"
extern MEIffID g_idPROP; // "PROP"
extern MEIffID g_idGMOB; // "GMOB"
extern MEIffID g_idCHOB; // "CHOB"

// Reads the track chunk (GTRK) of the game info file into p_record: the NAME,
// SCFN and STFN strings and the transform behind MNOB. p_record's byte at 0x34
// stays 1 only when every chunk in the list was one of those four. name guessed
void ReadGameInfoTrack(MEIFFReader& p_reader, MEIFFReadChunk& p_chunk,
                       CGameInfoPair* p_record); // name guessed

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

// Reads Media\GameInfo.iff. name guessed
class CGameInfo { // SIZE 0x10c
public:
    CGameInfo(); // 0x00401870
    ~CGameInfo(); // 0x00401b00, name guessed

    // Walks three pointers: the value at m_unk0x00.m_first points to a
    // pointer, that object's field at 0x40 is a pointer again, and the
    // dword behind that is returned. What it reads is unknown.
    unsigned long GetUnk(); // 0x00401df0, name guessed

    // The first entry of the list of CGameInfoBlocks at 0x04 and of the list
    // of CGameInfoStrings at 0x14. Neither load is checked: the list has to
    // hold something. names guessed
    CGameInfoBlock* GetFirstBlock(); // 0x00401e00, name guessed
    CGameInfoStrings* GetFirstString(); // 0x00401e10, name guessed

    // These read the lists at 0x00 and 0xfc through the same cast. The
    // entries of the list at 0x00 are CGameInfoBlock pointers in
    // FindIndexByName; FindValue and GetRandomValue read them as dwords.
    // All names guessed.
    int FindValue(unsigned long p_value); // 0x00401e20, name guessed
    int FindIndexByName(const CString& p_name); // 0x00401e60, name guessed
    unsigned long GetRandomValue(); // 0x00401eb0, name guessed
    bool HasValue(unsigned long p_value); // 0x00401ee0, name guessed

    // The menus read the slots as vectors of pointers. Names guessed.
    CKeyDef m_unk0x00;        // 0x00, the list of CGameInfoBlocks at 0x04
    CKeyDef m_unk0x10;        // 0x10, the list of CGameInfoStrings at 0x14
    CGameInfoBlock m_unk0x20; // 0x20
    CGameInfoBlock m_unk0x8c; // 0x8c
    unsigned char m_unk0xf8;  // 0xf8
    CKeyDef m_unk0xfc;        // 0xfc, the other characters read by ReadGameInfo
};

// One entry of the list CGameInfo keeps at 0x00. Only its list of dwords at
// 0x3c is known; CHighScoreModule walks both lists. name guessed
struct CGameInfoEntry {
    undefined m_unk0x00[0x3c];          // 0x00
    std::vector<undefined4> m_unk0x3c;  // 0x3c
};

// Makes the one CGameInfo the first time and returns it. name guessed
CGameInfo* GetGameInfo(); // 0x00401d50

// Deletes it again and clears the pointer. Called from two places in the
// game code (0x00405764 and 0x00407b1d). name guessed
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
