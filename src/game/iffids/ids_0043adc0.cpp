#include "library/newfstream.h"
#include <algorithm>
#include "game/gameinfo.h"
#include "game/appfile.h"
#include "game/grachtenapp.h"
#include "game/canalbounds.h"
#include <mmsystem.h> // mmioFOURCC; MEIffID comes from gameinfo.h
#pragma hdrstop

// One more copy of the game's chunk-ID list (see game/meiffid.cpp), for the
// globals at 0x00521168 down to 0x00520f50. Each game source file that included the
// ID list got its own copy; the initializers here are at 0x0043adc0-0x0043b620.
// They end right before the code of our canalbounds.cpp (0x0043b630), so this
// is that file's copy. Keep the text reader and the binary readers and
// writers with the IDs. The names are guesses. The static variables keep
// the copies apart.

// GLOBAL: GRACHTEN 0x00521168
static MEIffID g_idMDL = mmioFOURCC('M', 'D', 'L', ' '); // name guessed

// GLOBAL: GRACHTEN 0x00521164
static MEIffID g_idSMDL = mmioFOURCC('S', 'M', 'D', 'L'); // name guessed

// GLOBAL: GRACHTEN 0x00521160
static MEIffID g_idMESH = mmioFOURCC('M', 'E', 'S', 'H'); // name guessed

// GLOBAL: GRACHTEN 0x0052115c
static MEIffID g_idMATR = mmioFOURCC('M', 'A', 'T', 'R'); // name guessed

// GLOBAL: GRACHTEN 0x00521158
static MEIffID g_idVTXB = mmioFOURCC('V', 'T', 'X', 'B'); // name guessed; tag reads "VTXB"

// GLOBAL: GRACHTEN 0x00521154
static MEIffID g_idVTIB = mmioFOURCC('V', 'T', 'I', 'B'); // name guessed; tag reads "VTIB"

// GLOBAL: GRACHTEN 0x00521150
static MEIffID g_idSPLN = mmioFOURCC('S', 'P', 'L', 'N'); // name guessed

// GLOBAL: GRACHTEN 0x0052114c
static MEIffID g_idPHYS = mmioFOURCC('P', 'H', 'Y', 'S'); // name guessed

// GLOBAL: GRACHTEN 0x00521148
static MEIffID g_idFOG = mmioFOURCC('F', 'O', 'G', ' '); // name guessed; tag reads "FOG "

// GLOBAL: GRACHTEN 0x00521144
static MEIffID g_idAMBL = mmioFOURCC('A', 'M', 'B', 'L'); // name guessed

// GLOBAL: GRACHTEN 0x00521140
static MEIffID g_idDIRL = mmioFOURCC('D', 'I', 'R', 'L'); // name guessed

// GLOBAL: GRACHTEN 0x0052113c
static MEIffID g_idLENS = mmioFOURCC('L', 'E', 'N', 'S'); // name guessed

// GLOBAL: GRACHTEN 0x00521138
static MEIffID g_id3DST = mmioFOURCC('3', 'D', 'S', 'T'); // name guessed

// GLOBAL: GRACHTEN 0x00521134
static MEIffID g_idAUST = mmioFOURCC('A', 'U', 'S', 'T'); // name guessed

// GLOBAL: GRACHTEN 0x00521130
static MEIffID g_idAUSS = mmioFOURCC('A', 'U', 'S', 'S'); // name guessed

// GLOBAL: GRACHTEN 0x0052112c
static MEIffID g_idPTCL = mmioFOURCC('P', 'T', 'C', 'L'); // name guessed

// GLOBAL: GRACHTEN 0x00521128
static MEIffID g_idTDBE = mmioFOURCC('T', 'D', 'B', 'E'); // name guessed

// GLOBAL: GRACHTEN 0x00521124
static MEIffID g_idNAME = mmioFOURCC('N', 'A', 'M', 'E'); // name guessed

// GLOBAL: GRACHTEN 0x00521120
static MEIffID g_idLIST = mmioFOURCC('L', 'I', 'S', 'T'); // name guessed

// GLOBAL: GRACHTEN 0x0052111c
static MEIffID g_idITEM = mmioFOURCC('I', 'T', 'E', 'M'); // name guessed

// GLOBAL: GRACHTEN 0x00521118
static MEIffID g_idPROP = mmioFOURCC('P', 'R', 'O', 'P'); // name guessed

// GLOBAL: GRACHTEN 0x00521114
static MEIffID g_idACOL = mmioFOURCC('A', 'C', 'O', 'L'); // name guessed

// GLOBAL: GRACHTEN 0x00521110
static MEIffID g_idDCOL = mmioFOURCC('D', 'C', 'O', 'L'); // name guessed

// GLOBAL: GRACHTEN 0x0052110c
static MEIffID g_idSCOL = mmioFOURCC('S', 'C', 'O', 'L'); // name guessed

// GLOBAL: GRACHTEN 0x00521108
static MEIffID g_idSLVL = mmioFOURCC('S', 'L', 'V', 'L'); // name guessed

// GLOBAL: GRACHTEN 0x00521104
static MEIffID g_idGLOS = mmioFOURCC('G', 'L', 'O', 'S'); // name guessed

// GLOBAL: GRACHTEN 0x00521100
static MEIffID g_idTEX = mmioFOURCC('T', 'E', 'X', ' '); // name guessed; tag reads "TEX "

// GLOBAL: GRACHTEN 0x005210fc
static MEIffID g_idTEXA = mmioFOURCC('T', 'E', 'X', 'A'); // name guessed

// GLOBAL: GRACHTEN 0x005210f8
static MEIffID g_idTEXE = mmioFOURCC('T', 'E', 'X', 'E'); // name guessed

// GLOBAL: GRACHTEN 0x005210f4
static MEIffID g_idALPH = mmioFOURCC('A', 'L', 'P', 'H'); // name guessed

// GLOBAL: GRACHTEN 0x005210f0
static MEIffID g_idZRD = mmioFOURCC('Z', 'R', 'D', ' '); // name guessed; tag reads "ZRD "

// GLOBAL: GRACHTEN 0x005210ec
static MEIffID g_idZWR = mmioFOURCC('Z', 'W', 'R', ' '); // name guessed; tag reads "ZWR "

// GLOBAL: GRACHTEN 0x005210e8
static MEIffID g_idSPHR = mmioFOURCC('S', 'P', 'H', 'R'); // name guessed

// GLOBAL: GRACHTEN 0x005210e4
static MEIffID g_idSPHT = mmioFOURCC('S', 'P', 'H', 'T'); // name guessed

// GLOBAL: GRACHTEN 0x005210e0
static MEIffID g_idDIM = mmioFOURCC('D', 'I', 'M', ' '); // name guessed; tag reads "DIM "

// GLOBAL: GRACHTEN 0x005210dc
static MEIffID g_idMASS = mmioFOURCC('M', 'A', 'S', 'S'); // name guessed

// GLOBAL: GRACHTEN 0x005210d8
static MEIffID g_idELAS = mmioFOURCC('E', 'L', 'A', 'S'); // name guessed

// GLOBAL: GRACHTEN 0x005210d4
static MEIffID g_idFRIC = mmioFOURCC('F', 'R', 'I', 'C'); // name guessed

// GLOBAL: GRACHTEN 0x005210d0
static MEIffID g_idCDMP = mmioFOURCC('C', 'D', 'M', 'P'); // name guessed

// GLOBAL: GRACHTEN 0x005210cc
static MEIffID g_idDMP = mmioFOURCC('D', 'M', 'P', ' '); // name guessed; tag reads "DMP "

// GLOBAL: GRACHTEN 0x005210c8
static MEIffID g_idFLAR = mmioFOURCC('F', 'L', 'A', 'R'); // name guessed

// GLOBAL: GRACHTEN 0x005210c4
static MEIffID g_idSPRG = mmioFOURCC('S', 'P', 'R', 'G'); // name guessed

// GLOBAL: GRACHTEN 0x005210c0
static MEIffID g_idDEST = mmioFOURCC('D', 'E', 'S', 'T'); // name guessed

// GLOBAL: GRACHTEN 0x005210bc
static MEIffID g_idEMIS = mmioFOURCC('E', 'M', 'I', 'S'); // name guessed

// GLOBAL: GRACHTEN 0x005210b8
static MEIffID g_idLIFE = mmioFOURCC('L', 'I', 'F', 'E'); // name guessed

// GLOBAL: GRACHTEN 0x005210b4
static MEIffID g_idSPRD = mmioFOURCC('S', 'P', 'R', 'D'); // name guessed

// GLOBAL: GRACHTEN 0x005210b0
static MEIffID g_idSPEE = mmioFOURCC('S', 'P', 'E', 'E'); // name guessed

// GLOBAL: GRACHTEN 0x005210ac
static MEIffID g_idPLAN = mmioFOURCC('P', 'L', 'A', 'N'); // name guessed

// GLOBAL: GRACHTEN 0x005210a8
static MEIffID g_idISPD = mmioFOURCC('I', 'S', 'P', 'D'); // name guessed

// GLOBAL: GRACHTEN 0x005210a4
static MEIffID g_idACCL = mmioFOURCC('A', 'C', 'C', 'L'); // name guessed

// GLOBAL: GRACHTEN 0x005210a0
static MEIffID g_idLINE = mmioFOURCC('L', 'I', 'N', 'E'); // name guessed

// GLOBAL: GRACHTEN 0x0052109c
static MEIffID g_idRSPD = mmioFOURCC('R', 'S', 'P', 'D'); // name guessed

// GLOBAL: GRACHTEN 0x00521098
static MEIffID g_idSSZE = mmioFOURCC('S', 'S', 'Z', 'E'); // name guessed

// GLOBAL: GRACHTEN 0x00521094
static MEIffID g_idMSZE = mmioFOURCC('M', 'S', 'Z', 'E'); // name guessed

// GLOBAL: GRACHTEN 0x00521090
static MEIffID g_idESZE = mmioFOURCC('E', 'S', 'Z', 'E'); // name guessed

// GLOBAL: GRACHTEN 0x0052108c
static MEIffID g_idSCOL2 = mmioFOURCC('S', 'C', 'O', 'L'); // name guessed; second global with tag "SCOL"

// GLOBAL: GRACHTEN 0x00521088
static MEIffID g_idMCOL = mmioFOURCC('M', 'C', 'O', 'L'); // name guessed

// GLOBAL: GRACHTEN 0x00521084
static MEIffID g_idECOL = mmioFOURCC('E', 'C', 'O', 'L'); // name guessed

// GLOBAL: GRACHTEN 0x00521080
static MEIffID g_idANIT = mmioFOURCC('A', 'N', 'I', 'T'); // name guessed

// GLOBAL: GRACHTEN 0x0052107c
static MEIffID g_idANIT2 = mmioFOURCC('A', 'N', 'I', 'T'); // name guessed; second global with tag "ANIT"

// GLOBAL: GRACHTEN 0x00521078
static MEIffID g_idLGT1 = mmioFOURCC('L', 'G', 'T', '1'); // name guessed

// GLOBAL: GRACHTEN 0x00521074
static MEIffID g_idLGTA = mmioFOURCC('L', 'G', 'T', 'A'); // name guessed

// GLOBAL: GRACHTEN 0x00521070
static MEIffID g_idREFL = mmioFOURCC('R', 'E', 'F', 'L'); // name guessed

// GLOBAL: GRACHTEN 0x0052106c
static MEIffID g_idMIPS = mmioFOURCC('M', 'I', 'P', 'S'); // name guessed

// GLOBAL: GRACHTEN 0x00521068
static MEIffID g_idATES = mmioFOURCC('A', 'T', 'E', 'S'); // name guessed

// GLOBAL: GRACHTEN 0x00521064
static MEIffID g_idATVL = mmioFOURCC('A', 'T', 'V', 'L'); // name guessed

// GLOBAL: GRACHTEN 0x00521060
static MEIffID g_idWIND = mmioFOURCC('W', 'I', 'N', 'D'); // name guessed

// GLOBAL: GRACHTEN 0x0052105c
static MEIffID g_idSMOO = mmioFOURCC('S', 'M', 'O', 'O'); // name guessed; tag reads "SMOO"

// GLOBAL: GRACHTEN 0x00521058
static MEIffID g_idDFOG = mmioFOURCC('D', 'F', 'O', 'G'); // name guessed

// GLOBAL: GRACHTEN 0x00521054
static MEIffID g_idTEXF = mmioFOURCC('T', 'E', 'X', 'F'); // name guessed

// GLOBAL: GRACHTEN 0x00521050
static MEIffID g_idGINF = mmioFOURCC('G', 'I', 'N', 'F'); // name guessed

// GLOBAL: GRACHTEN 0x0052104c
static MEIffID g_idGCHR = mmioFOURCC('G', 'C', 'H', 'R'); // name guessed

// GLOBAL: GRACHTEN 0x00521048
static MEIffID g_idGCLI = mmioFOURCC('G', 'C', 'L', 'I'); // name guessed

// GLOBAL: GRACHTEN 0x00521044
static MEIffID g_idGCUL = mmioFOURCC('G', 'C', 'U', 'L'); // name guessed

// GLOBAL: GRACHTEN 0x00521040
static MEIffID g_idSSEE = mmioFOURCC('S', 'S', 'E', 'E'); // name guessed

// GLOBAL: GRACHTEN 0x0052103c
static MEIffID g_idEEGG = mmioFOURCC('E', 'E', 'G', 'G'); // name guessed

// GLOBAL: GRACHTEN 0x00521038
static MEIffID g_idGCHM = mmioFOURCC('G', 'C', 'H', 'M'); // name guessed

// GLOBAL: GRACHTEN 0x00521034
static MEIffID g_idGCHL = mmioFOURCC('G', 'C', 'H', 'L'); // name guessed

// GLOBAL: GRACHTEN 0x00521030
static MEIffID g_idGTRK = mmioFOURCC('G', 'T', 'R', 'K'); // name guessed

// GLOBAL: GRACHTEN 0x0052102c
static MEIffID g_idGTLI = mmioFOURCC('G', 'T', 'L', 'I'); // name guessed

// GLOBAL: GRACHTEN 0x00521028
static MEIffID g_idLVL = mmioFOURCC('L', 'V', 'L', ' '); // name guessed; tag reads "LVL "

// GLOBAL: GRACHTEN 0x00521024
static MEIffID g_idSECT = mmioFOURCC('S', 'E', 'C', 'T'); // name guessed

// GLOBAL: GRACHTEN 0x00521020
static MEIffID g_idSECD = mmioFOURCC('S', 'E', 'C', 'D'); // name guessed

// GLOBAL: GRACHTEN 0x0052101c
static MEIffID g_idCBND = mmioFOURCC('C', 'B', 'N', 'D'); // name guessed

// GLOBAL: GRACHTEN 0x00521018
static MEIffID g_idBBND = mmioFOURCC('B', 'B', 'N', 'D'); // name guessed

// GLOBAL: GRACHTEN 0x00521014
static MEIffID g_idWTCL = mmioFOURCC('W', 'T', 'C', 'L'); // name guessed

// GLOBAL: GRACHTEN 0x00521010
static MEIffID g_idFLCL = mmioFOURCC('F', 'L', 'C', 'L'); // name guessed

// GLOBAL: GRACHTEN 0x0052100c
static MEIffID g_idFAKF = mmioFOURCC('F', 'A', 'K', 'F'); // name guessed

// GLOBAL: GRACHTEN 0x00521008
static MEIffID g_idBTCL = mmioFOURCC('B', 'T', 'C', 'L'); // name guessed

// GLOBAL: GRACHTEN 0x00521004
static MEIffID g_idWPCL = mmioFOURCC('W', 'P', 'C', 'L'); // name guessed

// GLOBAL: GRACHTEN 0x00521000
static MEIffID g_idSCEN = mmioFOURCC('S', 'C', 'E', 'N'); // name guessed

// GLOBAL: GRACHTEN 0x00520ffc
static MEIffID g_idSTAG = mmioFOURCC('S', 'T', 'A', 'G'); // name guessed

// GLOBAL: GRACHTEN 0x00520ff8
static MEIffID g_idHIGH = mmioFOURCC('H', 'I', 'G', 'H'); // name guessed

// GLOBAL: GRACHTEN 0x00520ff4
static MEIffID g_idPLYR = mmioFOURCC('P', 'L', 'Y', 'R'); // name guessed

// GLOBAL: GRACHTEN 0x00520ff0
static MEIffID g_idHELP = mmioFOURCC('H', 'E', 'L', 'P'); // name guessed

// GLOBAL: GRACHTEN 0x00520fec
static MEIffID g_idMPOS = mmioFOURCC('M', 'P', 'O', 'S'); // name guessed

// GLOBAL: GRACHTEN 0x00520fe8
static MEIffID g_idSTAN = mmioFOURCC('S', 'T', 'A', 'N'); // name guessed

// GLOBAL: GRACHTEN 0x00520fe4
static MEIffID g_idMPOW = mmioFOURCC('M', 'P', 'O', 'W'); // name guessed

// GLOBAL: GRACHTEN 0x00520fe0
static MEIffID g_idMAXV = mmioFOURCC('M', 'A', 'X', 'V'); // name guessed

// GLOBAL: GRACHTEN 0x00520fdc
static MEIffID g_idMSND = mmioFOURCC('M', 'S', 'N', 'D'); // name guessed

// GLOBAL: GRACHTEN 0x00520fd8
static MEIffID g_idPELE = mmioFOURCC('P', 'E', 'L', 'E'); // name guessed

// GLOBAL: GRACHTEN 0x00520fd4
static MEIffID g_idPPNT = mmioFOURCC('P', 'P', 'N', 'T'); // name guessed

// GLOBAL: GRACHTEN 0x00520fd0
static MEIffID g_idCPLS = mmioFOURCC('C', 'P', 'L', 'S'); // name guessed

// GLOBAL: GRACHTEN 0x00520fcc
static MEIffID g_idCPLG = mmioFOURCC('C', 'P', 'L', 'G'); // name guessed

// GLOBAL: GRACHTEN 0x00520fc8
static MEIffID g_idCPLC = mmioFOURCC('C', 'P', 'L', 'C'); // name guessed

// GLOBAL: GRACHTEN 0x00520fc4
static MEIffID g_idSTRT = mmioFOURCC('S', 'T', 'R', 'T'); // name guessed

// GLOBAL: GRACHTEN 0x00520fc0
static MEIffID g_idANIM = mmioFOURCC('A', 'N', 'I', 'M'); // name guessed

// GLOBAL: GRACHTEN 0x00520fbc
static MEIffID g_idSCFN = mmioFOURCC('S', 'C', 'F', 'N'); // name guessed

// GLOBAL: GRACHTEN 0x00520fb8
static MEIffID g_idSTFN = mmioFOURCC('S', 'T', 'F', 'N'); // name guessed

// GLOBAL: GRACHTEN 0x00520fb4
static MEIffID g_idGMOB = mmioFOURCC('G', 'M', 'O', 'B'); // name guessed

// GLOBAL: GRACHTEN 0x00520fb0
static MEIffID g_idMNOB = mmioFOURCC('M', 'N', 'O', 'B'); // name guessed

// GLOBAL: GRACHTEN 0x00520fac
static MEIffID g_idCHOB = mmioFOURCC('C', 'H', 'O', 'B'); // name guessed

// GLOBAL: GRACHTEN 0x00520fa8
static MEIffID g_idLVFN = mmioFOURCC('L', 'V', 'F', 'N'); // name guessed

// GLOBAL: GRACHTEN 0x00520fa4
static MEIffID g_idCBFN = mmioFOURCC('C', 'B', 'F', 'N'); // name guessed

// GLOBAL: GRACHTEN 0x00520fa0
static MEIffID g_idBBFN = mmioFOURCC('B', 'B', 'F', 'N'); // name guessed

// GLOBAL: GRACHTEN 0x00520f9c
static MEIffID g_idWFN = mmioFOURCC('W', 'F', 'N', ' '); // name guessed; tag reads "WFN "

// GLOBAL: GRACHTEN 0x00520f98
static MEIffID g_idBOOK = mmioFOURCC('B', 'O', 'O', 'K'); // name guessed

// GLOBAL: GRACHTEN 0x00520f94
static MEIffID g_idSKY = mmioFOURCC('S', 'K', 'Y', ' '); // name guessed; tag reads "SKY "

// GLOBAL: GRACHTEN 0x00520f90
static MEIffID g_idBTIM = mmioFOURCC('B', 'T', 'I', 'M'); // name guessed

// GLOBAL: GRACHTEN 0x00520f8c
static MEIffID g_idLABE = mmioFOURCC('L', 'A', 'B', 'E'); // name guessed

// GLOBAL: GRACHTEN 0x00520f88
static MEIffID g_idTOBE = mmioFOURCC('T', 'O', 'B', 'E'); // name guessed

// GLOBAL: GRACHTEN 0x00520f84
static MEIffID g_idTRHI = mmioFOURCC('T', 'R', 'H', 'I'); // name guessed

// GLOBAL: GRACHTEN 0x00520f80
static MEIffID g_idCHAM = mmioFOURCC('C', 'H', 'A', 'M'); // name guessed

// GLOBAL: GRACHTEN 0x00520f7c
static MEIffID g_idBOW = mmioFOURCC('B', 'O', 'W', ' '); // name guessed; tag reads "BOW "

// GLOBAL: GRACHTEN 0x00520f78
static MEIffID g_idSTRN = mmioFOURCC('S', 'T', 'R', 'N'); // name guessed

// GLOBAL: GRACHTEN 0x00520f74
static MEIffID g_idLAPS = mmioFOURCC('L', 'A', 'P', 'S'); // name guessed

// GLOBAL: GRACHTEN 0x00520f70
static MEIffID g_idPKUP = mmioFOURCC('P', 'K', 'U', 'P'); // name guessed

// GLOBAL: GRACHTEN 0x00520f6c
static MEIffID g_idWAYP = mmioFOURCC('W', 'A', 'Y', 'P'); // name guessed

// GLOBAL: GRACHTEN 0x00520f68
static MEIffID g_idSTSC = mmioFOURCC('S', 'T', 'S', 'C'); // name guessed

// GLOBAL: GRACHTEN 0x00520f64
static MEIffID g_idDIFF = mmioFOURCC('D', 'I', 'F', 'F'); // name guessed

// GLOBAL: GRACHTEN 0x00520f60
static MEIffID g_idUJOY = mmioFOURCC('U', 'J', 'O', 'Y'); // name guessed

// GLOBAL: GRACHTEN 0x00520f5c
static MEIffID g_idAISC = mmioFOURCC('A', 'I', 'S', 'C'); // name guessed

// GLOBAL: GRACHTEN 0x00520f58
static MEIffID g_idDESC = mmioFOURCC('D', 'E', 'S', 'C'); // name guessed

// GLOBAL: GRACHTEN 0x00520f54
static MEIffID g_idMAPR = mmioFOURCC('M', 'A', 'P', 'R'); // name guessed

// GLOBAL: GRACHTEN 0x00520f50
static MEIffID g_idEHLP = mmioFOURCC('E', 'H', 'L', 'P'); // name guessed

// Two more chunk IDs with their own initializers (0x0043e490-0x0043e4a0),
// which come right after the canal bounds' code: the link chunks the save
// functions below write. names guessed

// GLOBAL: GRACHTEN 0x00520f4c
static MEIffID g_idLINK = mmioFOURCC('L', 'I', 'N', 'K'); // name guessed

// GLOBAL: GRACHTEN 0x00520f48
static MEIffID g_idLKID = mmioFOURCC('L', 'K', 'I', 'D'); // name guessed

// Sort the nodes in both directions, just like SortByPoints in awardmodule.cpp.
// Names guessed.
static inline void SortNodes(std::vector<CCanalBoundsNode*>& p_nodes)
{
    if (p_nodes.end() - p_nodes.begin() <= 1) {
        return;
    }
    CCanalBoundsNode** low = p_nodes.begin();
    CCanalBoundsNode** last = p_nodes.end() - 1;
    CCanalBoundsNode** high = p_nodes.end() - 1;
    while (low < high) {
        CCanalBoundsNode** swapped = NULL;
        CCanalBoundsNode** p;
        for (p = low; p < high; p++) {
            if (ComparePoints(p[1], p[0])) {
                std::swap(p[0], p[1]);
                swapped = p;
            }
        }
        high = swapped;
        swapped = last;
        for (p = high; p > low; p--) {
            if (ComparePoints(p[0], p[-1])) {
                std::swap(p[-1], p[0]);
                swapped = p;
            }
        }
        low = swapped;
    }
}

// The same as size(), through the iterators. In LoadText's loop over the nodes
// VC6 then loads the end before the start, as the exe does. name guessed
static inline unsigned int CountNodes(const std::vector<CCanalBoundsNode*>& p_nodes)
{
    return p_nodes.begin() == NULL ? 0 : p_nodes.end() - p_nodes.begin();
}

// The position list releases its buffer directly in LoadText. Iterating
// through the allocator lets VC6 drop the empty MEVector3 destruction loop.
namespace std {
template <>
inline vector<MEVector3>::~vector()
{
    for (iterator it = _First; it != _Last; ++it) {
        allocator.destroy(it);
    }
    allocator.deallocate(_First, _First ? _End - _First : 0);
    _End = _Last = _First = NULL;
}
}

// The editor's bounds.txt contains the positions followed by polygons
// indexing them. The original expects valid indices and at least one polygon.
// Names guessed.
// FUNCTION: GRACHTEN 0x0043ba40
bool CCanalBounds::LoadText(const char* p_path)
{
    std::vector<CCanalBoundsNode*> nodes;
    std::ifstream file(p_path);
    if (!file.is_open()) {
        return false;
    }

    std::vector<MEVector3> positions;
    int positionCount;
    file >> positionCount;
    for (int i = 0; i < positionCount; i++) {
        MEVector3 position(0.0f, 0.0f, 0.0f);
        file >> position.m_x >> position.m_y >> position.m_z;
        position.m_y = 0.0f;
        positions.push_back(position);
    }

    int nodeCount;
    file >> nodeCount;
    for (int j = 0; j < nodeCount; j++) {
        CCanalBoundsNode* node = new CCanalBoundsNode;
        int pointCount;
        file >> pointCount;
        for (int k = 0; k < pointCount; k++) {
            int index;
            file >> index;
            node->AddPoint(CCanalBoundsPoint(positions[index]));
        }
        if (m_unk0xb4.m_x > node->m_box.m_min.m_x) {
            m_unk0xb4.m_x = node->m_box.m_min.m_x;
        }
        if (m_unk0xb4.m_z > node->m_box.m_min.m_y) {
            m_unk0xb4.m_z = node->m_box.m_min.m_y;
        }
        if (m_unk0xc0.m_x < node->m_box.m_max.m_x) {
            m_unk0xc0.m_x = node->m_box.m_max.m_x;
        }
        if (m_unk0xc0.m_z < node->m_box.m_max.m_y) {
            m_unk0xc0.m_z = node->m_box.m_max.m_y;
        }
        nodes.push_back(node);
    }

    while (JoinPass(nodes) > 0) {
    }
    for (unsigned int a = 0; a < CountNodes(nodes); a++) {
        for (unsigned int b = a + 1; b < CountNodes(nodes); b++) {
            LinkNodes(nodes[a], nodes[b]);
        }
    }
    SortNodes(nodes);
    m_unk0xb0 = BuildTree(nodes);
    return true;
}

namespace std {
// In JoinPass the temporary node calls _Destroy for its points. Depth 2
// still inlines that loop in the node's own destructor. Keep this local to
// the loader so deleting the root in canalbounds.cpp inlines it too.
template <>
inline vector<CCanalBoundsPoint>::~vector()
{
#pragma inline_depth(2)
    _Destroy(_First, _Last);
#pragma inline_depth()
    allocator.deallocate(_First, _End - _First);
    _First = 0;
    _Last = 0;
    _End = 0;
}
}

// The loader repeats this pass until no more pairs can be joined. The
// original erases the second pointer without deleting the node. Names guessed.
// FUNCTION: GRACHTEN 0x0043bf80
int CCanalBounds::JoinPass(std::vector<CCanalBoundsNode*>& p_nodes)
{
    int joined = 0; // name guessed
    for (unsigned int i = 0; i < p_nodes.size(); i++) {
        for (unsigned int j = i + 1; j < p_nodes.size(); j++) {
            CCanalBoundsNode merged; // name guessed
            if (TryJoin(p_nodes[i], p_nodes[j], &merged)) {
                joined++;
                *p_nodes[i] = merged;
                p_nodes.erase(p_nodes.begin() + j);
                j--;
            }
        }
    }
    return joined;
}

void WriteNodeLink(CGameInfoParams& p_params, CCanalBoundsNode* p_node);
void WriteNodeContents(CGameInfoParams& p_params, CCanalBoundsNode* p_node);
void ReadNodeLink(CGameInfoParams& p_params, CGameInfoFile& p_file, CCanalBoundsNode** p_out);

// Two floats. name guessed
inline void ReadFloatPair(CGameInfoParams& p_params, float* p_out)
{
    ReadParamValue(p_params, &p_out[0]);
    ReadParamValue(p_params, &p_out[1]);
}

// Three floats. name guessed
inline void ReadVector3(CGameInfoParams& p_params, MEVector3* p_out)
{
    ReadParamValue(p_params, &p_out->m_x);
    ReadParamValue(p_params, &p_out->m_y);
    ReadParamValue(p_params, &p_out->m_z);
}

void ReadNodeContents(CGameInfoParams& p_params, CGameInfoFile& p_file, CCanalBoundsNode* p_node);

// Reads the canal bounds that WriteCanalBounds writes: the two corners
// (PROP), the link to the root and the contents of every node. names guessed
// FUNCTION: GRACHTEN 0x0043d280
void ReadCanalBounds(CGameInfoParams& p_params, CGameInfoFile& p_file, CCanalBounds* p_bounds) // name guessed
{
    CGameInfoFile prop(p_params); // name guessed
    ReadVector3(p_params, &p_bounds->m_unk0xb4);
    ReadVector3(p_params, &p_bounds->m_unk0xc0);
    prop.Close();
    CGameInfoFile link(p_params); // name guessed
    ReadNodeLink(p_params, link, &p_bounds->m_unk0xb0);
    link.Close();
    CGameInfoFile contents(p_params); // name guessed
    ReadNodeContents(p_params, contents, p_bounds->m_unk0xb0);
    contents.Close();
    p_file.Close();
}

// name guessed
static inline float EdgeLength(const MEVector2& p_edge)
{
    return (float) sqrt((p_edge.m_y * p_edge.m_y) + p_edge.m_x * p_edge.m_x);
}

// name guessed
static inline float EdgeLength(const MEVector2& p_from, const MEVector2& p_to)
{
    MEVector2 edge(p_to.m_x - p_from.m_x, p_to.m_y - p_from.m_y); // name guessed
    return EdgeLength(edge);
}

// name guessed
static inline MEVector2 EdgeDirection(const MEVector2& p_from, const MEVector2& p_to)
{
    MEVector2 edge; // name guessed
    edge.m_x = p_to.m_x - p_from.m_x;
    edge.m_y = p_to.m_y - p_from.m_y;
    MEVector2 direction = edge * (1.0f / EdgeLength(edge)); // name guessed
    return direction;
}

// Reads what WriteNodeContents writes: the children's contents first, then
// one chunk per corner with its position (PROP) and the link to the node
// beyond its edge. Then works out the edges. names guessed
// FUNCTION: GRACHTEN 0x0043d350
void ReadNodeContents(CGameInfoParams& p_params, CGameInfoFile& p_file, CCanalBoundsNode* p_node) // name guessed
{
    if (p_node->m_unk0x10) {
        CGameInfoFile child(p_params); // name guessed
        ReadNodeContents(p_params, child, p_node->m_unk0x10);
        child.Close();
    }
    if (p_node->m_unk0x14) {
        CGameInfoFile child(p_params); // name guessed
        ReadNodeContents(p_params, child, p_node->m_unk0x14);
        child.Close();
    }
    if (p_file.NextChunk()) {
        do {
            CGameInfoFile chunk(p_params); // name guessed
            p_node->m_points.push_back(CCanalBoundsPoint());
            CCanalBoundsPoint& point = p_node->m_points.back(); // name guessed
            CGameInfoFile prop(p_params); // name guessed
            ReadFloatPair(p_params, &point.m_position.m_x);
            prop.Close();
            CGameInfoFile link(p_params); // name guessed
            ReadNodeLink(p_params, link, &point.m_neighbour);
            link.Close();
            chunk.Close();
            chunk.Close();
        } while (p_file.NextChunk());
    }
    for (unsigned int i = 0; i < p_node->m_points.size(); i++) {
        CCanalBoundsPoint& corner = p_node->m_points[i]; // name guessed
        corner.m_next = p_node->m_points[(i + 1) % p_node->m_points.size()].m_position;
        corner.m_direction = EdgeDirection(corner.m_position, corner.m_next);
        corner.m_length = EdgeLength(corner.m_position, corner.m_next);
        corner.m_normal = MEVector2(corner.m_direction.m_y, -corner.m_direction.m_x);
        corner.m_distance = -corner.m_position.Dot(corner.m_normal);
    }
}

// Saves the canal bounds: the corners of the box around them (PROP), a link
// to the tree's root and the contents of every node. names guessed
// FUNCTION: GRACHTEN 0x0043d5f0
void WriteCanalBounds(CGameInfoParams& p_params, CCanalBounds* p_bounds) // name guessed
{
    CGameInfoChunk group(p_params, g_idCBND, true); // name guessed
    CGameInfoChunk prop(p_params, g_idPROP, false); // name guessed
    WriteParamValue(p_params, p_bounds->m_unk0xb4.m_x);
    WriteParamValue(p_params, p_bounds->m_unk0xb4.m_y);
    WriteParamValue(p_params, p_bounds->m_unk0xb4.m_z);
    WriteParamValue(p_params, p_bounds->m_unk0xc0.m_x);
    WriteParamValue(p_params, p_bounds->m_unk0xc0.m_y);
    WriteParamValue(p_params, p_bounds->m_unk0xc0.m_z);
    prop.End();
    WriteNodeLink(p_params, p_bounds->m_unk0xb0);
    WriteNodeContents(p_params, p_bounds->m_unk0xb0);
    group.End();
}

// Saves a node's own plane (PROP) and links to its two children (CPLG).
// It and WriteNodeLink call each other; each inlines the other once, so the
// two out-of-line copies differ. names guessed
// FUNCTION: GRACHTEN 0x0043d8b0
void WriteNodePlane(CGameInfoParams& p_params, CCanalBoundsNode* p_node) // name guessed
{
    CGameInfoChunk group(p_params, g_idCPLG, true); // name guessed
    CGameInfoChunk prop(p_params, g_idPROP, false); // name guessed
    WriteParamValue(p_params, p_node->m_box.m_min.m_x);
    WriteParamValue(p_params, p_node->m_box.m_min.m_y);
    WriteParamValue(p_params, p_node->m_box.m_max.m_x);
    WriteParamValue(p_params, p_node->m_box.m_max.m_y);
    prop.End();
    WriteNodeLink(p_params, p_node->m_unk0x10);
    WriteNodeLink(p_params, p_node->m_unk0x14);
    group.End();
}

// Saves a node's contents (CPLC): first its two children, then each corner
// of its outline (CPLS) with the position and a link to the neighbouring
// node. It calls itself, so the original keeps an out-of-line copy of this
// inline function too. names guessed
// FUNCTION: GRACHTEN 0x0043da10
inline void WriteNodeContents(CGameInfoParams& p_params, CCanalBoundsNode* p_node) // name guessed
{
    CGameInfoChunk group(p_params, g_idCPLC, true); // name guessed
    if (p_node->m_unk0x10) {
        WriteNodeContents(p_params, p_node->m_unk0x10);
    }
    if (p_node->m_unk0x14) {
        WriteNodeContents(p_params, p_node->m_unk0x14);
    }
    for (std::vector<CCanalBoundsPoint>::iterator it = p_node->m_points.begin(); it != p_node->m_points.end(); it++) {
        CGameInfoChunk point(p_params, g_idCPLS, true); // name guessed
        CGameInfoChunk prop(p_params, g_idPROP, false); // name guessed
        WriteParamValue(p_params, it->m_position.m_x);
        WriteParamValue(p_params, it->m_position.m_y);
        prop.End();
        WriteNodeLink(p_params, it->m_neighbour);
        point.End();
    }
    group.End();
}

// Reads a LINK chunk (what WriteNodeLink writes) into *p_out: its LKID, and
// when a CPLG group follows, a new node with its plane (PROP) and its two
// children, read the same way. Without one the ID names a node that was read
// before. names guessed
// FUNCTION: GRACHTEN 0x0043e110
void ReadNodeLink(CGameInfoParams& p_params, CGameInfoFile& p_file, CCanalBoundsNode** p_out) // name guessed
{
    if (p_file.m_unk0x04.m_id == g_idLINK.m_id) {
        long id; // name guessed
        CGameInfoFile lkid(p_params); // name guessed
        ReadParamLong(p_params, &id);
        lkid.Close();
        if (p_file.NextChunk()) {
            *p_out = new CCanalBoundsNode;
            p_params.AddLink(id, *p_out);
            CGameInfoFile plane(p_params); // name guessed
            CCanalBoundsNode* node = *p_out; // name guessed
            CGameInfoFile prop(p_params); // name guessed
            ReadFloatPair(p_params, &node->m_box.m_min.m_x);
            ReadFloatPair(p_params, &node->m_box.m_max.m_x);
            prop.Close();
            CGameInfoFile first(p_params); // name guessed
            ReadNodeLink(p_params, first, &node->m_unk0x10);
            first.Close();
            CGameInfoFile second(p_params); // name guessed
            ReadNodeLink(p_params, second, &node->m_unk0x14);
            second.Close();
            plane.Close();
        }
        else {
            *p_out = (CCanalBoundsNode*) p_params.FindLink(id);
        }
    }
    p_file.Close();
}

// A LINK chunk with the node's link ID (LKID); the first time a node is
// linked, its CPLG chunk follows. names guessed
// WriteCanalBounds inlines WriteNodePlane for the root and calls it when
// WriteNodeLink is already nested inside WriteNodeContents.
#pragma inline_depth(2)
// FUNCTION: GRACHTEN 0x0043e290
inline void WriteNodeLink(CGameInfoParams& p_params, CCanalBoundsNode* p_node) // name guessed
{
    CGameInfoChunk link(p_params, g_idLINK, true); // name guessed
    bool written = ((CAppFile&) p_params).IsLinked(p_node); // name guessed
    unsigned long id = ((CAppFile&) p_params).GetLinkId(p_node); // name guessed
    CGameInfoChunk lkid(p_params, g_idLKID, false); // name guessed
    WriteParamLong(p_params, id);
    lkid.End();
    if (p_node && !written) {
        WriteNodePlane(p_params, p_node);
    }
    link.End();
}
#pragma inline_depth()
