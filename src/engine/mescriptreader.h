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

    char m_text[1000];     // 0x000, name guessed: the line as passed in
    int m_wordCount;       // 0x3e8, name guessed: words parsed so far
    char m_words[50][100]; // 0x3ec, name guessed
};

// Reads a script file one line at a time.
// SIZE 0x1b6c
class MEScriptReader {
public:
    MEScriptReader(const char* p_file, int p_write, int p_unk); // name guessed
    ~MEScriptReader();

    bool NextLine();               // name guessed
    CString GetWord(int p_index);  // name guessed
    int GetInt(int p_index);       // name guessed
    float GetFloat(int p_index);   // name guessed
    bool IsOn(int p_index);        // name guessed: the word is "On"

    undefined m_unk0x00;       // 0x0000
    char m_buffer[1000];       // 0x0001, name guessed
    FILE* m_file;              // 0x03ec, name guessed
    MEScriptLine m_line;       // 0x03f0, name guessed
    CString m_unk0x1b64;       // 0x1b64
    int m_unk0x1b68;           // 0x1b68, name guessed: the p_write flag of the constructor
};

#endif // MESCRIPTREADER_H
