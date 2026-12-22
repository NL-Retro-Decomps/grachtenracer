#ifndef APPFILE_H
#define APPFILE_H

#include <fstream>
#include <map>

#include "decomp.h"

// The file the game saves to: a std::ofstream with a map from the objects
// written so far to their link IDs. The writers take it as CGameInfoParams;
// m_unk0x58 stands where CGameInfoParams::m_unk0x0c says the file is binary.
// The class and member names are guesses.
// VTABLE: GRACHTEN 0x004ee388
class CAppFile : public std::ofstream { // SIZE 0xac
public:
    CAppFile(const char* p_path, bool p_binary); // 0x00465440, name guessed
    bool IsLinked(void* p_object); // 0x00465700, name guessed
    // The link ID of an object: a new one the first time, 0 for NULL.
    // name guessed
    unsigned long GetLinkId(void* p_object); // 0x00465760, name guessed

    bool m_binary;                          // 0x58, name guessed
    int m_unk0x5c;                          // 0x5c
    std::map<void*, unsigned long> m_links; // 0x60, name guessed
    unsigned long m_nextLinkId;             // 0x74, name guessed
};

// Writes the high scores to an open file; see iffids.cpp. name guessed
class CAppRecord;
void FUN_0040c3e0(CAppFile* p_file, CAppRecord* p_list);

// The table with the offset of the virtual base basic_ios.
// GLOBAL: GRACHTEN 0x004ee38c
// CAppFile::`vbtable'

// The destructor the compiler makes for a class with a virtual base: it calls
// the next one and then the basic_ios destructor.
// SYNTHETIC: GRACHTEN 0x0040a770
// ??_DCAppFile@@QAEXXZ

// SYNTHETIC: GRACHTEN 0x0040a9e0
// ??1CAppFile@@UAE@XZ

// SYNTHETIC: GRACHTEN 0x00465610
// ??_GCAppFile@@UAEPAXI@Z

// The link map's destructor. All its callers are functions with a CAppFile.
// TEMPLATE: GRACHTEN 0x0040ab60
// ??1?$_Tree@PAXU?$pair@QAXK@std@@U_Kfn@?$map@PAXKU?$less@PAX@std@@V?$allocator@K@2@@2@U?$less@PAX@2@V?$allocator@K@2@@std@@QAE@XZ

// The link map's iterator++(int), which the destructor calls per node.
// TEMPLATE: GRACHTEN 0x0040afc0
// ??Eiterator@?$_Tree@PAXU?$pair@QAXK@std@@U_Kfn@?$map@PAXKU?$less@PAX@std@@V?$allocator@K@2@@2@U?$less@PAX@2@V?$allocator@K@2@@std@@QAE?AV012@H@Z

#endif // APPFILE_H
