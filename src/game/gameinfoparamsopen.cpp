/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
#include "gameinfo.h"
#include "engine/meutil.h"
#include <stdio.h>

static inline void RewindFile(MEIFFReader& p_reader)
{
    fseek(p_reader.m_file, 0, SEEK_SET);
}

namespace std {
// The game's newer <xtree> clears the size after setting both sentinels;
// VC6 SP4's header writes _Size = 0 before them. The constructor below builds
// the link map inline, so its _Init gets the newer order (as the set<int> in
// iffids/ids_00449150.cpp does).
template<>
inline void _Tree<long, pair<const long, void*>, map<long, void*, less<long>, allocator<void*> >::_Kfn,
    less<long>, allocator<void*> >::_Init()
{
    _Nil = _Buynode(0, _Black);
    _Isnil(_Nil) = 1;
    _Left(_Nil) = 0, _Right(_Nil) = 0;
    _Head = _Buynode(_Nil, _Red);
    _Lmost() = _Head, _Rmost() = _Head;
    _Size = 0;
}
}

// FUNCTION: GRACHTEN 0x00464f20
MEIFFReader::MEIFFReader(const char* p_name)
    : m_ok(0), m_binary(1), m_depth(0), m_inQuotes(0)
{
    SetProgress(NULL, 0.0f);
    m_progress = -1.0f;

    CString name = MENormalizeName(p_name);
    m_file = fopen(name, "rb");
    if (m_file == NULL) {
        MEDebugPrint("IFF: %s, unable to open stream.\n", name);
    }
    else {
        fseek(m_file, 0, SEEK_END);
        m_size = ftell(m_file);
        RewindFile(*this);
        if ((long) m_size < 4) {
            fclose(m_file);
            MEDebugPrint("IFF: %s, file is too small to be IFF.\n", name);
        }
        else {
            MEIFFReadChunk root(*this);
            m_binary = root.m_size + 8 == m_size;
            RewindFile(*this);
            m_ok = 1;
        }
    }
}

// Closes the file if one is open; the m_links map is destroyed by
// its own member destructor.
// FUNCTION: GRACHTEN 0x00465160
MEIFFReader::~MEIFFReader()
{
    if (m_file) {
        fclose(m_file);
    }
}

// FUNCTION: GRACHTEN 0x00465230
void MEIFFReader::SetProgress(MEIFFProgressFunc p_callback, float p_step)
{
    m_progressFunc = p_callback;
    m_progressStep = p_step;
}
