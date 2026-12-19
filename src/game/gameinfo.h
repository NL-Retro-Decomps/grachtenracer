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

// Same class as the one in engine/meiffid.cpp; that one has no header yet.
// name guessed
class MEIffID {
public:
    MEIffID() {}
    MEIffID(unsigned long p_id) : m_id(p_id) {}

    CString GetIdString(); // 0x00403040, name guessed

    unsigned long m_id; // 0x00
};

// A chunk ID of the GINF chunk in Media\GameInfo.iff. name guessed
extern MEIffID g_idGINF;

// The default key bytes the key slots are filled from. The game code never
// writes the array, it only ever reads uninitialized temporaries of this
// class. name guessed
class KeyDefaults {
public:
    unsigned char rgch[4];
};

// A key slot: one character plus three dwords. The game code has the
// constructor inline here (address 0x0048d010 is the out-of-line copy) and
// the destructor frees the array behind m_unk0x04. name guessed
class CKeyDef { // SIZE 0x10
public:
    CKeyDef(const unsigned char* p_key); // 0x0048d010, name guessed
    ~CKeyDef() {
        delete (unsigned char*) m_unk0x04;
        m_unk0x04 = 0;
        m_unk0x08 = 0;
        m_unk0x0c = 0;
    } // name guessed

    unsigned char m_unk0x00; // 0x00
    unsigned long m_unk0x04; // 0x04
    unsigned long m_unk0x08; // 0x08
    unsigned long m_unk0x0c; // 0x0c
};

// A key slot written the way the engine's file readers use them: the 0x10
// bytes of a std::vector of dwords (the byte at 0x00 is the vector's empty
// allocator, 0x04/0x08/0x0c are _First/_Last/_End). The exe keeps one copy of
// this vector destructor at 0x00402fe0; letting ~vector free the buffer is
// what gives the extra `mov [esp + N], eax` in front of operator delete, which
// a hand-written `delete` never produces.
//
// Nothing in the decompiled code has one of these as a member yet: ~CGameInfoBlock
// (0x004027b0) frees its three slots one inline level deep, and this build only
// expands ~vector that far for a plain std::vector member, not for a class of
// its own. So the copy here is kept alive by an explicit destructor call (see
// the ReadGameInfo stub) until the loader is decompiled. names guessed
class CKeySlot { // SIZE 0x10
public:
    // FUNCTION: GRACHTEN 0x00402fe0
    ~CKeySlot() { ((std::vector<unsigned long>*) this)->~vector(); } // name guessed

    unsigned char m_unk0x00; // 0x00, the vector's empty allocator
    unsigned long m_unk0x04; // 0x04, _First
    unsigned long m_unk0x08; // 0x08, _Last
    unsigned long m_unk0x0c; // 0x0c, _End
};

// The same shape, but the game code has the constructor inline here. The
// destructor is the same code as CKeyDef's. name guessed
class CKeyRaw { // SIZE 0x10
public:
    CKeyRaw(const unsigned char* p_key) :
        m_unk0x00(*p_key), m_unk0x04(0), m_unk0x08(0), m_unk0x0c(0) {}
    ~CKeyRaw() {
        delete (unsigned char*) m_unk0x04;
        m_unk0x04 = 0;
        m_unk0x08 = 0;
        m_unk0x0c = 0;
    }

    unsigned char m_unk0x00; // 0x00
    unsigned long m_unk0x04; // 0x04
    unsigned long m_unk0x08; // 0x08
    unsigned long m_unk0x0c; // 0x0c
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
// operator new (0x0040224d) and keeps the pointers in CGameInfo's list at 0x00;
// CGameInfo also holds two of them itself, at 0x20 and 0x8c. The two classes
// here are the same shape: they differ only in whether the first key slot is
// built by an inlined or by an out-of-line constructor, which is how the
// original writes it. Their destructors are the same code, so the linker kept
// one copy at 0x004027b0. All names guessed.
class CGameInfoBlock { // SIZE 0x6c
public:
    __forceinline CGameInfoBlock(const unsigned char* p_a, const unsigned char* p_b,
                   const unsigned char* p_c) :
        m_unk0x3c(p_a), m_unk0x4c(p_b), m_unk0x5c(p_c) {}

    ~CGameInfoBlock(); // the body is still a placeholder, name guessed

    // The key slots at 0x3c and 0x5c have the layout of std::vectors of
    // dwords here (data pointers at +0x04 and +0x08). names guessed
    bool HasValue(unsigned long p_value); // 0x004028e0, name guessed
    unsigned long GetRandomValue(); // 0x00402920, name guessed

    CGameInfoRecord m_unk0x00; // 0x00
    CKeyRaw m_unk0x3c;         // 0x3c
    CKeyDef m_unk0x4c;         // 0x4c
    CKeyDef m_unk0x5c;         // 0x5c
};

// The same block with its first key slot built out of line. name guessed
class CGameInfoBlockKeys { // SIZE 0x6c
public:
    __forceinline CGameInfoBlockKeys(const unsigned char* p_a, const unsigned char* p_b,
                       const unsigned char* p_c) :
        m_unk0x3c(p_a), m_unk0x4c(p_b), m_unk0x5c(p_c) {}

    ~CGameInfoBlockKeys(); // the same code as ~CGameInfoBlock, name guessed

    CGameInfoRecord m_unk0x00; // 0x00
    CKeyDef m_unk0x3c;         // 0x3c
    CKeyDef m_unk0x4c;         // 0x4c
    CKeyDef m_unk0x5c;         // 0x5c
};

// The object that walks the file (a stack object in the loader).
// name guessed
class CGameInfoParams;
class CGameInfoFile { // SIZE 0x18
public:
    CGameInfoFile(CGameInfoParams& p_params); // 0x004658a0, name guessed

    void Close(); // 0x00465b90, name guessed

    // Moves to the next chunk of the file; false when the file has no more
    // chunks. name guessed
    bool NextChunk(); // 0x00465a50, name guessed

    // Member names guessed.
    CGameInfoParams* m_unk0x00; // 0x00, the parser
    MEIffID m_unk0x04;          // 0x04, the chunk ID or the ID following FORM
    long m_unk0x08;             // 0x08, binary chunk size
    long m_unk0x0c;             // 0x0c, file position of the size field
    unsigned char m_unk0x10;    // 0x10, set for a FORM group
    int m_unk0x14;              // 0x14, brace depth before opening the chunk

    CGameInfoParams* GetParams() { return m_unk0x00; } // name guessed
    unsigned char IsGroup() { return m_unk0x10; } // name guessed
};

// The parameter readers. ReadParamToken replaces p_out with the next
// quoted string or length-prefixed binary string. Names guessed.
void ReadParamBool(CGameInfoParams& p_params, bool* p_out); // 0x00465f70, name guessed
void ReadParamByte(CGameInfoParams& p_params, unsigned char* p_out); // 0x00465fc0, name guessed
void ReadParamShort(CGameInfoParams& p_params, unsigned short* p_out); // 0x00466010, name guessed
void ReadParamLong(CGameInfoParams& p_params, long* p_out); // 0x00466060, name guessed
void ReadParamSignedLong(CGameInfoParams& p_params, long* p_out); // 0x004660a0, name guessed
void ReadParamULong(CGameInfoParams& p_params, unsigned long* p_out); // 0x004660e0, name guessed
// p_size raw bytes; only from a binary file. name guessed
void ReadParamBytes(CGameInfoParams& p_params, void* p_out, int p_size); // 0x004666a0
void ReadParamValue(CGameInfoParams& p_params, float* p_out); // 0x00466120, name guessed
void ReadParamToken(CGameInfoParams& p_params, CString& p_out); // 0x00466160, name guessed
void ReadParamId(CGameInfoParams& p_params, unsigned long* p_out); // 0x00466360, name guessed: a chunk ID of four characters
void ReadParamGuid(CGameInfoParams& p_params, GUID* p_out); // 0x00466540, name guessed

// The writer that goes with ReadParamValue: the value as text, or its four
// bytes when the flag at 0x58 is set. name guessed
void WriteParamValue(CGameInfoParams& p_params, float p_value); // 0x004667d0, name guessed

// The other writers of the same kind, as text or raw when the flag at 0x58 is
// set. names guessed
void WriteParamByte(CGameInfoParams& p_params, bool p_value); // 0x004666d0, name guessed: writes a bool
void WriteParamUByte(CGameInfoParams& p_params, unsigned char p_value); // 0x00466710, name guessed: as a number
void WriteParamLong(CGameInfoParams& p_params, long p_value); // 0x00466750, name guessed
void WriteParamInt(CGameInfoParams& p_params, unsigned long p_value); // 0x00466790, name guessed: unsigned

void WriteParamString(CGameInfoParams& p_params, const CString& p_value); // 0x00466810, name guessed
void WriteParamId(CGameInfoParams& p_params, MEIffID& p_id); // 0x004668f0, name guessed: as text and a space, or 4 bytes
void WriteParamGuid(CGameInfoParams& p_params, const GUID& p_value); // 0x00466990, name guessed: as text or 16 bytes
void WriteParamBytes(CGameInfoParams& p_params, const void* p_data, int p_size); // 0x00466af0, name guessed: only to a binary file

// One chunk of a file being written, the counterpart of CGameInfoFile: the
// constructor opens the chunk and writes its ID. End() closes the text
// block or fills in the reserved binary length. The save functions build one as a local per chunk and
// call End() themselves; no destructor runs. names guessed
class CGameInfoChunk { // SIZE 0x28, name guessed
public:
    CGameInfoChunk(CGameInfoParams& p_params, const MEIffID& p_id, bool p_group); // 0x00465c10, name guessed
    void End(); // 0x00465d80, name guessed

    CGameInfoParams* m_unk0x00; // 0x00
    MEIffID m_unk0x04;          // 0x04, the chunk ID
    std::streampos m_sizePosition; // 0x08, name guessed: reserved binary length
    bool m_unk0x20;             // 0x20, p_group
    undefined m_unk0x21[0x07];  // 0x21
};

// The chunk IDs the game info file holds; they live with the other IDs in
// engine/meiffid.cpp. names guessed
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
void ReadGameInfoTrack(CGameInfoParams& p_params, CGameInfoFile& p_file,
                       CGameInfoPair* p_record); // name guessed

// Gets the share of the file read so far, 0 to 1. name guessed
typedef void (*CGameInfoProgressFunc)(float p_progress);

// The parse helper built from the file name (a stack object). name guessed
class CGameInfoParams { // SIZE 0x38
public:
    CGameInfoParams(const char* p_name); // 0x00464f20, name guessed
    ~CGameInfoParams(); // 0x00465160

    void SetRange(CGameInfoProgressFunc p_callback, float p_step); // 0x00465230, name guessed

    // One character of a text file, and putting one back; both keep the brace
    // depth and the quote flag up to date. names guessed
    char GetChar();            // 0x00465250, name guessed
    void UngetChar(char p_c);  // 0x004652a0, name guessed

    // For reading: remembers which object a link ID stands for, and finds it
    // again (NULL for 0). names guessed
    void AddLink(long p_id, void* p_object); // 0x00465300, name guessed
    void* FindLink(long p_id);               // 0x004653d0, name guessed

    unsigned char m_unk0x00; // 0x00
    unsigned long m_unk0x04; // 0x04
    unsigned long m_unk0x08; // 0x08
    unsigned char m_unk0x0c; // 0x0c, set for a binary file: ReadParamValue
                             // then reads raw bytes instead of "%g"
    int m_unk0x10;           // 0x10, brace depth; Close() counts { and } in it
    unsigned char m_unk0x14; // 0x14, set inside a quoted string, name guessed
    std::map<long, void*> m_links; // 0x18, name guessed: the objects read so far by link ID
    CGameInfoProgressFunc m_progressFunc; // 0x2c, set by SetRange, name guessed
    float m_progressStep;    // 0x30, set by SetRange: the least change reported, name guessed
    float m_progress;        // 0x34, the share last reported, name guessed
};

// The insert AddLink's std::map calls out of line. name guessed
// TEMPLATE: GRACHTEN 0x00467b00
// ?_Insert@?$_Tree@JU?$pair@$$CBJPAX@std@@U_Kfn@?$map@JPAXU?$less@J@std@@V?$allocator@PAX@2@@2@U?$less@J@2@V?$allocator@PAX@2@@std@@IAE?AViterator@12@PAU_Node@12@0ABU?$pair@$$CBJPAX@2@@Z

// The erase the map's destructor and clear call out of line.
// TEMPLATE: GRACHTEN 0x00467ac0
// ?_Erase@?$_Tree@JU?$pair@$$CBJPAX@std@@U_Kfn@?$map@JPAXU?$less@J@std@@V?$allocator@PAX@2@@2@U?$less@J@2@V?$allocator@PAX@2@@std@@IAEXPAU_Node@12@@Z

// The map's destructor, out of line: CGameInfoParams' constructor unwinds
// m_links through it. name guessed
// TEMPLATE: GRACHTEN 0x004650a0
// ??1?$map@JPAXU?$less@J@std@@V?$allocator@PAX@2@@std@@QAE@XZ

// Reads Media\GameInfo.iff. name guessed
class CGameInfo { // SIZE 0x10c
public:
    CGameInfo(); // 0x00401870
    ~CGameInfo(); // 0x00401b00, name guessed

    // Walks three pointers: the value at m_unk0x00.m_unk0x04 points to a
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

    // The three CKeyRaw members each take the 0x10 bytes of a std::vector: the
    // vectors' own first field lands at +0x00 and their three pointers at
    // +0x04, +0x08 and +0x0c, so the vectors are read through a cast (see
    // championshipmenu.cpp and demomodule.cpp). What the original stores in the
    // first field is not known; the value comes from an uninitialized
    // KeyDefaults. names guessed
    CKeyRaw m_unk0x00; // 0x00, the list of CGameInfoBlocks at 0x04
    CKeyRaw m_unk0x10; // 0x10, the list of CGameInfoStrings at 0x14
    CGameInfoBlock m_unk0x20; // 0x20
    CGameInfoBlockKeys m_unk0x8c; // 0x8c
    unsigned char m_unk0xf8; // 0xf8
    CKeyRaw m_unk0xfc; // 0xfc, a list with nothing in it yet at 0x100
};

// One entry of the list CGameInfo keeps at 0x00. Only its list of dwords at
// 0x3c is known; CHighScoreModule walks both lists. name guessed
struct CGameInfoEntry {
    undefined m_unk0x00[0x3c];          // 0x00
    std::vector<undefined4> m_unk0x3c;  // 0x3c
};

// The one CGameInfo, made by GetGameInfo. name guessed
extern CGameInfo* g_gameInfo;

// Makes the one CGameInfo the first time and returns it. name guessed
CGameInfo* GetGameInfo(); // 0x00401d50

// Deletes it again and clears the pointer. Called from two places in the
// game code (0x00405764 and 0x00407b1d). name guessed
void DeleteGameInfo(); // 0x00401dc0

// The path of the .exe. name guessed
CString GetModulePath(); // 0x00469ae0

// Makes p_path relative to the folder p_base. name guessed
void MakeRelativePath(CString& p_path, const CString& p_base); // 0x00469940, name guessed
// The path in one case with backslashes only. name guessed
CString NormalizePath(const CString& p_path); // 0x00469a50, name guessed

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
// (0x00465c10). The holder in gameinfoparams.cpp keeps it in the build.
// TEMPLATE: GRACHTEN 0x00467650
// ?put@?$basic_ostream@DU?$char_traits@D@std@@@std@@QAEAAV12@D@Z

// TEMPLATE: GRACHTEN 0x004677c0
// ?write@?$basic_ostream@DU?$char_traits@D@std@@@std@@QAEAAV12@PBDH@Z

#endif // GAMEINFO_H
