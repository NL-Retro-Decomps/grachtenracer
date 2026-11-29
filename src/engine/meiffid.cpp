#include "decomp.h"

#include <windows.h>
#include <mmsystem.h>

// Class name not known yet (name guessed). A chunk ID of the engine's file
// format: four letters, the first one in the lowest byte.
class MEIffID {
public:
    MEIffID(unsigned long p_id) : m_id(p_id) {}

    unsigned long m_id; // 0x00
};

DECOMP_SIZE_ASSERT(MEIffID, 0x04)

// GLOBAL: GRACHTEN 0x0051fc6c
MEIffID g_idMDL = mmioFOURCC('M', 'D', 'L', ' '); // name guessed

// GLOBAL: GRACHTEN 0x0051fc68
MEIffID g_idSMDL = mmioFOURCC('S', 'M', 'D', 'L'); // name guessed
