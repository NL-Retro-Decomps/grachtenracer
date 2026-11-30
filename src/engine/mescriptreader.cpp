// The file name is a guess.
#include <stdlib.h>
#include <string.h>

#include "engine/mescriptreader.h"

DECOMP_SIZE_ASSERT(MEScriptLine, 0x1774)
DECOMP_SIZE_ASSERT(MEScriptReader, 0x1b68)

// STUB: GRACHTEN 0x004883a0
MEScriptLine::MEScriptLine(const char* p_line)
{
    // TODO
}

// FUNCTION: GRACHTEN 0x00488630
MEScriptReader::~MEScriptReader()
{
    if (m_file) {
        fclose(m_file);
    }
}

// FUNCTION: GRACHTEN 0x00488690
bool MEScriptReader::NextLine()
{
    if (!m_file) {
        return false;
    }
    if (!fgets(m_buffer, sizeof(m_buffer), m_file)) {
        return false;
    }
    m_line = MEScriptLine(m_buffer);
    return true;
}

// FUNCTION: GRACHTEN 0x00488700
CString MEScriptReader::GetWord(int p_index)
{
    return m_line.m_words[p_index];
}

// FUNCTION: GRACHTEN 0x00488730
int MEScriptReader::GetInt(int p_index)
{
    return atoi(m_line.m_words[p_index]);
}

// FUNCTION: GRACHTEN 0x00488750
float MEScriptReader::GetFloat(int p_index)
{
    return atof(m_line.m_words[p_index]);
}

// FUNCTION: GRACHTEN 0x00488770
bool MEScriptReader::IsOn(int p_index)
{
    if (strcmp(m_line.m_words[p_index], "On") == 0) {
        return true;
    }
    return false;
}
