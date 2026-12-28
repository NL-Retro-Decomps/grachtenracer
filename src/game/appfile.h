/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
#ifndef APPFILE_H
#define APPFILE_H

#include <fstream>
#include <map>

#include "decomp.h"

// An IFF file being written: a std::ofstream with a map from the objects
// written so far to their link IDs. MEIFFReader (gameinfo.h) reads the file
// back. The class name is from the RTTI.
// VTABLE: GRACHTEN 0x004ee388
class MEIFFOStream : public std::ofstream { // SIZE 0xac
public:
    MEIFFOStream(const char* p_path, bool p_binary); // 0x00465440
    bool IsLinked(void* p_object);                   // 0x00465700
    // The link ID of an object: a new one the first time, 0 for NULL.
    unsigned long GetLinkId(void* p_object); // 0x00465760

    bool m_binary;                          // 0x58
    int m_depth;                            // 0x5c, how far a text file is indented
    std::map<void*, unsigned long> m_links; // 0x60
    unsigned long m_nextLinkId;             // 0x74
};

// Writes the high scores to an open file; see iffids.cpp.
class CHighScores;
void WriteHighScores(MEIFFOStream* p_writer, CHighScores* p_list);

// The table with the offset of the virtual base basic_ios.
// GLOBAL: GRACHTEN 0x004ee38c
// MEIFFOStream::`vbtable'

// The destructor the compiler makes for a class with a virtual base: it calls
// the next one and then the basic_ios destructor.
// SYNTHETIC: GRACHTEN 0x0040a770
// ??_DMEIFFOStream@@QAEXXZ

// SYNTHETIC: GRACHTEN 0x0040a9e0
// ??1MEIFFOStream@@UAE@XZ

// SYNTHETIC: GRACHTEN 0x00465610
// ??_GMEIFFOStream@@UAEPAXI@Z

// The link map's destructor. All its callers are functions with an MEIFFOStream.
// TEMPLATE: GRACHTEN 0x0040ab60
// ??1?$_Tree@PAXU?$pair@QAXK@std@@U_Kfn@?$map@PAXKU?$less@PAX@std@@V?$allocator@K@2@@2@U?$less@PAX@2@V?$allocator@K@2@@std@@QAE@XZ

// The link map's iterator++(int), which the destructor calls per node.
// TEMPLATE: GRACHTEN 0x0040afc0
// ??Eiterator@?$_Tree@PAXU?$pair@QAXK@std@@U_Kfn@?$map@PAXKU?$less@PAX@std@@V?$allocator@K@2@@2@U?$less@PAX@2@V?$allocator@K@2@@std@@QAE?AV012@H@Z

#endif // APPFILE_H
