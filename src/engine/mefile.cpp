#include "engine/mefile.h"

DECOMP_SIZE_ASSERT(MEFile, 0x0c)

#pragma auto_inline(off) // a stub: the original's body is too big to inline
// STUB: GRACHTEN 0x004887d0
MEFile::MEFile(const char* p_name, int p_unk, int p_unk2)
{
    // TODO
}
#pragma auto_inline(on)

// FUNCTION: GRACHTEN 0x00488930
MEFile::~MEFile()
{
    delete m_file;
}

// FUNCTION: GRACHTEN 0x00488940
bool MEFile::Read(void* p_buffer, UINT p_count)
{
    if (!m_ok) {
        return false;
    }
    m_file->Read(p_buffer, p_count);
    return true;
}
