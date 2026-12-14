#ifndef MEFILE_H
#define MEFILE_H

#include <afx.h>

#include "decomp.h"

// A file opened through MFC's CFile; the model loader reads its header with
// it. The constructor (0x004887d0) opens the file for writing when the mode
// is 1. The class name and the member names are guesses.
// SIZE 0x0c
class MEFile {
public:
    MEFile(const char* p_name, int p_mode, int p_unk2); // 0x004887d0, names guessed
    ~MEFile();

    bool Read(void* p_buffer, UINT p_count); // name guessed

    bool m_ok;     // 0x00, name guessed
    CFile* m_file; // 0x04, name guessed
    int m_mode;    // 0x08, name guessed: 1 to write, else read
};

#endif // MEFILE_H
