/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
#ifndef MESCRIPTREADER_H
#define MESCRIPTREADER_H

#include <afx.h>
#include <stdio.h>

#include "decomp.h"

// The class names are guessed; neither class has a vtable or RTTI.

// One line of a script, split into words at spaces, commas, '=', brackets
// and line ends. Text in double quotes stays one word.
// SIZE 0x1774
struct MEScriptLine {
    MEScriptLine(const char* p_line);
    ~MEScriptLine() {}

    char m_text[1000];     // 0x000, the line as passed in
    int m_wordCount;       // 0x3e8, words parsed so far
    char m_words[50][100]; // 0x3ec
};

// Reads a script file one line at a time.
// SIZE 0x1b6c
class MEScriptReader {
public:
    MEScriptReader(const char* p_file, int p_mode, int p_unk);
    ~MEScriptReader();

    bool NextLine();
    CString GetWord(int p_index);
    int GetInt(int p_index);
    float GetFloat(int p_index);
    bool IsOn(int p_index);        // the word is "On"

    undefined m_ok;       // 0x0000
    char m_buffer[1000];       // 0x0001
    FILE* m_file;              // 0x03ec
    MEScriptLine m_line;       // 0x03f0
    CString m_unk0x1b64;       // 0x1b64
    int m_mode;           // 0x1b68, 1 to write, else read
};

#endif // MESCRIPTREADER_H
