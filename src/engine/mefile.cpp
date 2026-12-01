#include "engine/mefile.h"

DECOMP_SIZE_ASSERT(MEFile, 0x0c)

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
