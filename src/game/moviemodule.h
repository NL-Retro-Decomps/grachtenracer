/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
#ifndef MOVIEMODULE_H
#define MOVIEMODULE_H

#include "module.h"
#include "engine/memovie.h"

// The class chain comes from the RTTI. Its own slots are not declared yet.
// VTABLE: GRACHTEN 0x004ed06c
// SIZE 0x54
class CMovieModule : public CModule {
public:
    CMovieModule(CString p_file); // p_file name guessed
    // FUNCTION: GRACHTEN 0x0042d880
    // CMovieModule::`scalar deleting destructor'
    virtual ~CMovieModule();
    void Open();  // vtable+0x0c, starts the movie
    void Close(); // vtable+0x10
    int Update(); // vtable+0x14

    CString m_file;     // 0x18, name guessed
    MEMovie m_movie;    // 0x1c, name guessed
    bool m_replacedAPI; // 0x50
};

#endif // MOVIEMODULE_H
