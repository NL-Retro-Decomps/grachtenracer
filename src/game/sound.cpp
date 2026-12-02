#include "sound.h"

// GLOBAL: GRACHTEN 0x005226e0
CStringTable g_stringTable; // name guessed

// STUB: GRACHTEN 0x0046d3a0
const char* CStringTable::GetString(int p_id) // name guessed
{
    // TODO: a lookup in a std::map; returns a fixed text when the number is
    // not in the table.
    return 0;
}
