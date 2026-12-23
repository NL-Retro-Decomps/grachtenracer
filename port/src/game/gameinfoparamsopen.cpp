// The port's version of src/game/gameinfoparamsopen.cpp: it opens the
// files of the game through platform/files.h.

#include "gameinfo.h"
#include "engine/meutil.h"
#include "files.h"

#include <stdio.h>

static inline void RewindFile(MEIFFReader& p_reader)
{
    fseek(p_reader.m_file, 0, SEEK_SET);
}

// 0x00464f20
MEIFFReader::MEIFFReader(const char* p_name)
    : m_ok(0), m_binary(1), m_depth(0), m_inQuotes(0)
{
    SetProgress(NULL, 0.0f);
    m_progress = -1.0f;

    CString name = MENormalizeName(p_name);
    m_file = PortOpenFile(name, "rb");
    if (m_file == NULL) {
        MEDebugPrint("IFF: %s, unable to open stream.\n", (const char*) name);
    }
    else {
        fseek(m_file, 0, SEEK_END);
        m_size = ftell(m_file);
        RewindFile(*this);
        if ((long) m_size < 4) {
            fclose(m_file);
            m_file = NULL; // the original closes it once more in the destructor
            MEDebugPrint("IFF: %s, file is too small to be IFF.\n", (const char*) name);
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
// 0x00465160
MEIFFReader::~MEIFFReader()
{
    if (m_file) {
        fclose(m_file);
    }
}

// 0x00465230
void MEIFFReader::SetProgress(MEIFFProgressFunc p_callback, float p_step)
{
    m_progressFunc = p_callback;
    m_progressStep = p_step;
}
