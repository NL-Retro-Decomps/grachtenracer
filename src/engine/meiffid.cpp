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

// GLOBAL: GRACHTEN 0x0051fc64
MEIffID g_idMESH = mmioFOURCC('M', 'E', 'S', 'H'); // name guessed

// GLOBAL: GRACHTEN 0x0051fc60
MEIffID g_idMATR = mmioFOURCC('M', 'A', 'T', 'R'); // name guessed

// GLOBAL: GRACHTEN 0x0051fc5c
MEIffID g_idVTXB = mmioFOURCC('V', 'T', 'X', 'B'); // name guessed; tag reads "VTXB"

// GLOBAL: GRACHTEN 0x0051fc58
MEIffID g_idVTIB = mmioFOURCC('V', 'T', 'I', 'B'); // name guessed; tag reads "VTIB"

// GLOBAL: GRACHTEN 0x0051fc54
MEIffID g_idSPLN = mmioFOURCC('S', 'P', 'L', 'N'); // name guessed
