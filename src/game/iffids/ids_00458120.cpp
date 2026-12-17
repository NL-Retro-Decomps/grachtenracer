#include "engine/methreedwords.h"
#include "game/gameinfo.h"
#include "game/waterarea.h"
#include "game/boatcontrol.h"
#include "engine/menavigator.h"
#include "game/unknowns.h"
#include <mmsystem.h> // mmioFOURCC; MEIffID comes from gameinfo.h

// One more copy of the game's chunk-ID list (see game/meiffid.cpp), for the
// globals at 0x00522240 down to 0x00522028. Each game source file that included the
// ID list got its own copy; the initializers here are at 0x00458120-0x00458980.
// The water area's save function (0x00458ad0) uses this copy, so it is
// written at the end; which file the copy belongs to is not known otherwise. The names are guesses, and
// `static` keeps the copies apart.

// GLOBAL: GRACHTEN 0x00522240
static MEIffID g_idMDL = mmioFOURCC('M', 'D', 'L', ' '); // name guessed

// GLOBAL: GRACHTEN 0x0052223c
static MEIffID g_idSMDL = mmioFOURCC('S', 'M', 'D', 'L'); // name guessed

// GLOBAL: GRACHTEN 0x00522238
static MEIffID g_idMESH = mmioFOURCC('M', 'E', 'S', 'H'); // name guessed

// GLOBAL: GRACHTEN 0x00522234
static MEIffID g_idMATR = mmioFOURCC('M', 'A', 'T', 'R'); // name guessed

// GLOBAL: GRACHTEN 0x00522230
static MEIffID g_idVTXB = mmioFOURCC('V', 'T', 'X', 'B'); // name guessed; tag reads "VTXB"

// GLOBAL: GRACHTEN 0x0052222c
static MEIffID g_idVTIB = mmioFOURCC('V', 'T', 'I', 'B'); // name guessed; tag reads "VTIB"

// GLOBAL: GRACHTEN 0x00522228
static MEIffID g_idSPLN = mmioFOURCC('S', 'P', 'L', 'N'); // name guessed

// GLOBAL: GRACHTEN 0x00522224
static MEIffID g_idPHYS = mmioFOURCC('P', 'H', 'Y', 'S'); // name guessed

// GLOBAL: GRACHTEN 0x00522220
static MEIffID g_idFOG = mmioFOURCC('F', 'O', 'G', ' '); // name guessed; tag reads "FOG "

// GLOBAL: GRACHTEN 0x0052221c
static MEIffID g_idAMBL = mmioFOURCC('A', 'M', 'B', 'L'); // name guessed

// GLOBAL: GRACHTEN 0x00522218
static MEIffID g_idDIRL = mmioFOURCC('D', 'I', 'R', 'L'); // name guessed

// GLOBAL: GRACHTEN 0x00522214
static MEIffID g_idLENS = mmioFOURCC('L', 'E', 'N', 'S'); // name guessed

// GLOBAL: GRACHTEN 0x00522210
static MEIffID g_id3DST = mmioFOURCC('3', 'D', 'S', 'T'); // name guessed

// GLOBAL: GRACHTEN 0x0052220c
static MEIffID g_idAUST = mmioFOURCC('A', 'U', 'S', 'T'); // name guessed

// GLOBAL: GRACHTEN 0x00522208
static MEIffID g_idAUSS = mmioFOURCC('A', 'U', 'S', 'S'); // name guessed

// GLOBAL: GRACHTEN 0x00522204
static MEIffID g_idPTCL = mmioFOURCC('P', 'T', 'C', 'L'); // name guessed

// GLOBAL: GRACHTEN 0x00522200
static MEIffID g_idTDBE = mmioFOURCC('T', 'D', 'B', 'E'); // name guessed

// GLOBAL: GRACHTEN 0x005221fc
static MEIffID g_idNAME = mmioFOURCC('N', 'A', 'M', 'E'); // name guessed

// GLOBAL: GRACHTEN 0x005221f8
static MEIffID g_idLIST = mmioFOURCC('L', 'I', 'S', 'T'); // name guessed

// GLOBAL: GRACHTEN 0x005221f4
static MEIffID g_idITEM = mmioFOURCC('I', 'T', 'E', 'M'); // name guessed

// GLOBAL: GRACHTEN 0x005221f0
static MEIffID g_idPROP = mmioFOURCC('P', 'R', 'O', 'P'); // name guessed

// GLOBAL: GRACHTEN 0x005221ec
static MEIffID g_idACOL = mmioFOURCC('A', 'C', 'O', 'L'); // name guessed

// GLOBAL: GRACHTEN 0x005221e8
static MEIffID g_idDCOL = mmioFOURCC('D', 'C', 'O', 'L'); // name guessed

// GLOBAL: GRACHTEN 0x005221e4
static MEIffID g_idSCOL = mmioFOURCC('S', 'C', 'O', 'L'); // name guessed

// GLOBAL: GRACHTEN 0x005221e0
static MEIffID g_idSLVL = mmioFOURCC('S', 'L', 'V', 'L'); // name guessed

// GLOBAL: GRACHTEN 0x005221dc
static MEIffID g_idGLOS = mmioFOURCC('G', 'L', 'O', 'S'); // name guessed

// GLOBAL: GRACHTEN 0x005221d8
static MEIffID g_idTEX = mmioFOURCC('T', 'E', 'X', ' '); // name guessed; tag reads "TEX "

// GLOBAL: GRACHTEN 0x005221d4
static MEIffID g_idTEXA = mmioFOURCC('T', 'E', 'X', 'A'); // name guessed

// GLOBAL: GRACHTEN 0x005221d0
static MEIffID g_idTEXE = mmioFOURCC('T', 'E', 'X', 'E'); // name guessed

// GLOBAL: GRACHTEN 0x005221cc
static MEIffID g_idALPH = mmioFOURCC('A', 'L', 'P', 'H'); // name guessed

// GLOBAL: GRACHTEN 0x005221c8
static MEIffID g_idZRD = mmioFOURCC('Z', 'R', 'D', ' '); // name guessed; tag reads "ZRD "

// GLOBAL: GRACHTEN 0x005221c4
static MEIffID g_idZWR = mmioFOURCC('Z', 'W', 'R', ' '); // name guessed; tag reads "ZWR "

// GLOBAL: GRACHTEN 0x005221c0
static MEIffID g_idSPHR = mmioFOURCC('S', 'P', 'H', 'R'); // name guessed

// GLOBAL: GRACHTEN 0x005221bc
static MEIffID g_idSPHT = mmioFOURCC('S', 'P', 'H', 'T'); // name guessed

// GLOBAL: GRACHTEN 0x005221b8
static MEIffID g_idDIM = mmioFOURCC('D', 'I', 'M', ' '); // name guessed; tag reads "DIM "

// GLOBAL: GRACHTEN 0x005221b4
static MEIffID g_idMASS = mmioFOURCC('M', 'A', 'S', 'S'); // name guessed

// GLOBAL: GRACHTEN 0x005221b0
static MEIffID g_idELAS = mmioFOURCC('E', 'L', 'A', 'S'); // name guessed

// GLOBAL: GRACHTEN 0x005221ac
static MEIffID g_idFRIC = mmioFOURCC('F', 'R', 'I', 'C'); // name guessed

// GLOBAL: GRACHTEN 0x005221a8
static MEIffID g_idCDMP = mmioFOURCC('C', 'D', 'M', 'P'); // name guessed

// GLOBAL: GRACHTEN 0x005221a4
static MEIffID g_idDMP = mmioFOURCC('D', 'M', 'P', ' '); // name guessed; tag reads "DMP "

// GLOBAL: GRACHTEN 0x005221a0
static MEIffID g_idFLAR = mmioFOURCC('F', 'L', 'A', 'R'); // name guessed

// GLOBAL: GRACHTEN 0x0052219c
static MEIffID g_idSPRG = mmioFOURCC('S', 'P', 'R', 'G'); // name guessed

// GLOBAL: GRACHTEN 0x00522198
static MEIffID g_idDEST = mmioFOURCC('D', 'E', 'S', 'T'); // name guessed

// GLOBAL: GRACHTEN 0x00522194
static MEIffID g_idEMIS = mmioFOURCC('E', 'M', 'I', 'S'); // name guessed

// GLOBAL: GRACHTEN 0x00522190
static MEIffID g_idLIFE = mmioFOURCC('L', 'I', 'F', 'E'); // name guessed

// GLOBAL: GRACHTEN 0x0052218c
static MEIffID g_idSPRD = mmioFOURCC('S', 'P', 'R', 'D'); // name guessed

// GLOBAL: GRACHTEN 0x00522188
static MEIffID g_idSPEE = mmioFOURCC('S', 'P', 'E', 'E'); // name guessed

// GLOBAL: GRACHTEN 0x00522184
static MEIffID g_idPLAN = mmioFOURCC('P', 'L', 'A', 'N'); // name guessed

// GLOBAL: GRACHTEN 0x00522180
static MEIffID g_idISPD = mmioFOURCC('I', 'S', 'P', 'D'); // name guessed

// GLOBAL: GRACHTEN 0x0052217c
static MEIffID g_idACCL = mmioFOURCC('A', 'C', 'C', 'L'); // name guessed

// GLOBAL: GRACHTEN 0x00522178
static MEIffID g_idLINE = mmioFOURCC('L', 'I', 'N', 'E'); // name guessed

// GLOBAL: GRACHTEN 0x00522174
static MEIffID g_idRSPD = mmioFOURCC('R', 'S', 'P', 'D'); // name guessed

// GLOBAL: GRACHTEN 0x00522170
static MEIffID g_idSSZE = mmioFOURCC('S', 'S', 'Z', 'E'); // name guessed

// GLOBAL: GRACHTEN 0x0052216c
static MEIffID g_idMSZE = mmioFOURCC('M', 'S', 'Z', 'E'); // name guessed

// GLOBAL: GRACHTEN 0x00522168
static MEIffID g_idESZE = mmioFOURCC('E', 'S', 'Z', 'E'); // name guessed

// GLOBAL: GRACHTEN 0x00522164
static MEIffID g_idSCOL2 = mmioFOURCC('S', 'C', 'O', 'L'); // name guessed; second global with tag "SCOL"

// GLOBAL: GRACHTEN 0x00522160
static MEIffID g_idMCOL = mmioFOURCC('M', 'C', 'O', 'L'); // name guessed

// GLOBAL: GRACHTEN 0x0052215c
static MEIffID g_idECOL = mmioFOURCC('E', 'C', 'O', 'L'); // name guessed

// GLOBAL: GRACHTEN 0x00522158
static MEIffID g_idANIT = mmioFOURCC('A', 'N', 'I', 'T'); // name guessed

// GLOBAL: GRACHTEN 0x00522154
static MEIffID g_idANIT2 = mmioFOURCC('A', 'N', 'I', 'T'); // name guessed; second global with tag "ANIT"

// GLOBAL: GRACHTEN 0x00522150
static MEIffID g_idLGT1 = mmioFOURCC('L', 'G', 'T', '1'); // name guessed

// GLOBAL: GRACHTEN 0x0052214c
static MEIffID g_idLGTA = mmioFOURCC('L', 'G', 'T', 'A'); // name guessed

// GLOBAL: GRACHTEN 0x00522148
static MEIffID g_idREFL = mmioFOURCC('R', 'E', 'F', 'L'); // name guessed

// GLOBAL: GRACHTEN 0x00522144
static MEIffID g_idMIPS = mmioFOURCC('M', 'I', 'P', 'S'); // name guessed

// GLOBAL: GRACHTEN 0x00522140
static MEIffID g_idATES = mmioFOURCC('A', 'T', 'E', 'S'); // name guessed

// GLOBAL: GRACHTEN 0x0052213c
static MEIffID g_idATVL = mmioFOURCC('A', 'T', 'V', 'L'); // name guessed

// GLOBAL: GRACHTEN 0x00522138
static MEIffID g_idWIND = mmioFOURCC('W', 'I', 'N', 'D'); // name guessed

// GLOBAL: GRACHTEN 0x00522134
static MEIffID g_idSMOO = mmioFOURCC('S', 'M', 'O', 'O'); // name guessed; tag reads "SMOO"

// GLOBAL: GRACHTEN 0x00522130
static MEIffID g_idDFOG = mmioFOURCC('D', 'F', 'O', 'G'); // name guessed

// GLOBAL: GRACHTEN 0x0052212c
static MEIffID g_idTEXF = mmioFOURCC('T', 'E', 'X', 'F'); // name guessed

// GLOBAL: GRACHTEN 0x00522128
static MEIffID g_idGINF = mmioFOURCC('G', 'I', 'N', 'F'); // name guessed

// GLOBAL: GRACHTEN 0x00522124
static MEIffID g_idGCHR = mmioFOURCC('G', 'C', 'H', 'R'); // name guessed

// GLOBAL: GRACHTEN 0x00522120
static MEIffID g_idGCLI = mmioFOURCC('G', 'C', 'L', 'I'); // name guessed

// GLOBAL: GRACHTEN 0x0052211c
static MEIffID g_idGCUL = mmioFOURCC('G', 'C', 'U', 'L'); // name guessed

// GLOBAL: GRACHTEN 0x00522118
static MEIffID g_idSSEE = mmioFOURCC('S', 'S', 'E', 'E'); // name guessed

// GLOBAL: GRACHTEN 0x00522114
static MEIffID g_idEEGG = mmioFOURCC('E', 'E', 'G', 'G'); // name guessed

// GLOBAL: GRACHTEN 0x00522110
static MEIffID g_idGCHM = mmioFOURCC('G', 'C', 'H', 'M'); // name guessed

// GLOBAL: GRACHTEN 0x0052210c
static MEIffID g_idGCHL = mmioFOURCC('G', 'C', 'H', 'L'); // name guessed

// GLOBAL: GRACHTEN 0x00522108
static MEIffID g_idGTRK = mmioFOURCC('G', 'T', 'R', 'K'); // name guessed

// GLOBAL: GRACHTEN 0x00522104
static MEIffID g_idGTLI = mmioFOURCC('G', 'T', 'L', 'I'); // name guessed

// GLOBAL: GRACHTEN 0x00522100
static MEIffID g_idLVL = mmioFOURCC('L', 'V', 'L', ' '); // name guessed; tag reads "LVL "

// GLOBAL: GRACHTEN 0x005220fc
static MEIffID g_idSECT = mmioFOURCC('S', 'E', 'C', 'T'); // name guessed

// GLOBAL: GRACHTEN 0x005220f8
static MEIffID g_idSECD = mmioFOURCC('S', 'E', 'C', 'D'); // name guessed

// GLOBAL: GRACHTEN 0x005220f4
static MEIffID g_idCBND = mmioFOURCC('C', 'B', 'N', 'D'); // name guessed

// GLOBAL: GRACHTEN 0x005220f0
static MEIffID g_idBBND = mmioFOURCC('B', 'B', 'N', 'D'); // name guessed

// GLOBAL: GRACHTEN 0x005220ec
static MEIffID g_idWTCL = mmioFOURCC('W', 'T', 'C', 'L'); // name guessed

// GLOBAL: GRACHTEN 0x005220e8
static MEIffID g_idFLCL = mmioFOURCC('F', 'L', 'C', 'L'); // name guessed

// GLOBAL: GRACHTEN 0x005220e4
static MEIffID g_idFAKF = mmioFOURCC('F', 'A', 'K', 'F'); // name guessed

// GLOBAL: GRACHTEN 0x005220e0
static MEIffID g_idBTCL = mmioFOURCC('B', 'T', 'C', 'L'); // name guessed

// GLOBAL: GRACHTEN 0x005220dc
static MEIffID g_idWPCL = mmioFOURCC('W', 'P', 'C', 'L'); // name guessed

// GLOBAL: GRACHTEN 0x005220d8
static MEIffID g_idSCEN = mmioFOURCC('S', 'C', 'E', 'N'); // name guessed

// GLOBAL: GRACHTEN 0x005220d4
static MEIffID g_idSTAG = mmioFOURCC('S', 'T', 'A', 'G'); // name guessed

// GLOBAL: GRACHTEN 0x005220d0
static MEIffID g_idHIGH = mmioFOURCC('H', 'I', 'G', 'H'); // name guessed

// GLOBAL: GRACHTEN 0x005220cc
static MEIffID g_idPLYR = mmioFOURCC('P', 'L', 'Y', 'R'); // name guessed

// GLOBAL: GRACHTEN 0x005220c8
static MEIffID g_idHELP = mmioFOURCC('H', 'E', 'L', 'P'); // name guessed

// GLOBAL: GRACHTEN 0x005220c4
static MEIffID g_idMPOS = mmioFOURCC('M', 'P', 'O', 'S'); // name guessed

// GLOBAL: GRACHTEN 0x005220c0
static MEIffID g_idSTAN = mmioFOURCC('S', 'T', 'A', 'N'); // name guessed

// GLOBAL: GRACHTEN 0x005220bc
static MEIffID g_idMPOW = mmioFOURCC('M', 'P', 'O', 'W'); // name guessed

// GLOBAL: GRACHTEN 0x005220b8
static MEIffID g_idMAXV = mmioFOURCC('M', 'A', 'X', 'V'); // name guessed

// GLOBAL: GRACHTEN 0x005220b4
static MEIffID g_idMSND = mmioFOURCC('M', 'S', 'N', 'D'); // name guessed

// GLOBAL: GRACHTEN 0x005220b0
static MEIffID g_idPELE = mmioFOURCC('P', 'E', 'L', 'E'); // name guessed

// GLOBAL: GRACHTEN 0x005220ac
static MEIffID g_idPPNT = mmioFOURCC('P', 'P', 'N', 'T'); // name guessed

// GLOBAL: GRACHTEN 0x005220a8
static MEIffID g_idCPLS = mmioFOURCC('C', 'P', 'L', 'S'); // name guessed

// GLOBAL: GRACHTEN 0x005220a4
static MEIffID g_idCPLG = mmioFOURCC('C', 'P', 'L', 'G'); // name guessed

// GLOBAL: GRACHTEN 0x005220a0
static MEIffID g_idCPLC = mmioFOURCC('C', 'P', 'L', 'C'); // name guessed

// GLOBAL: GRACHTEN 0x0052209c
static MEIffID g_idSTRT = mmioFOURCC('S', 'T', 'R', 'T'); // name guessed

// GLOBAL: GRACHTEN 0x00522098
static MEIffID g_idANIM = mmioFOURCC('A', 'N', 'I', 'M'); // name guessed

// GLOBAL: GRACHTEN 0x00522094
static MEIffID g_idSCFN = mmioFOURCC('S', 'C', 'F', 'N'); // name guessed

// GLOBAL: GRACHTEN 0x00522090
static MEIffID g_idSTFN = mmioFOURCC('S', 'T', 'F', 'N'); // name guessed

// GLOBAL: GRACHTEN 0x0052208c
static MEIffID g_idGMOB = mmioFOURCC('G', 'M', 'O', 'B'); // name guessed

// GLOBAL: GRACHTEN 0x00522088
static MEIffID g_idMNOB = mmioFOURCC('M', 'N', 'O', 'B'); // name guessed

// GLOBAL: GRACHTEN 0x00522084
static MEIffID g_idCHOB = mmioFOURCC('C', 'H', 'O', 'B'); // name guessed

// GLOBAL: GRACHTEN 0x00522080
static MEIffID g_idLVFN = mmioFOURCC('L', 'V', 'F', 'N'); // name guessed

// GLOBAL: GRACHTEN 0x0052207c
static MEIffID g_idCBFN = mmioFOURCC('C', 'B', 'F', 'N'); // name guessed

// GLOBAL: GRACHTEN 0x00522078
static MEIffID g_idBBFN = mmioFOURCC('B', 'B', 'F', 'N'); // name guessed

// GLOBAL: GRACHTEN 0x00522074
static MEIffID g_idWFN = mmioFOURCC('W', 'F', 'N', ' '); // name guessed; tag reads "WFN "

// GLOBAL: GRACHTEN 0x00522070
static MEIffID g_idBOOK = mmioFOURCC('B', 'O', 'O', 'K'); // name guessed

// GLOBAL: GRACHTEN 0x0052206c
static MEIffID g_idSKY = mmioFOURCC('S', 'K', 'Y', ' '); // name guessed; tag reads "SKY "

// GLOBAL: GRACHTEN 0x00522068
static MEIffID g_idBTIM = mmioFOURCC('B', 'T', 'I', 'M'); // name guessed

// GLOBAL: GRACHTEN 0x00522064
static MEIffID g_idLABE = mmioFOURCC('L', 'A', 'B', 'E'); // name guessed

// GLOBAL: GRACHTEN 0x00522060
static MEIffID g_idTOBE = mmioFOURCC('T', 'O', 'B', 'E'); // name guessed

// GLOBAL: GRACHTEN 0x0052205c
static MEIffID g_idTRHI = mmioFOURCC('T', 'R', 'H', 'I'); // name guessed

// GLOBAL: GRACHTEN 0x00522058
static MEIffID g_idCHAM = mmioFOURCC('C', 'H', 'A', 'M'); // name guessed

// GLOBAL: GRACHTEN 0x00522054
static MEIffID g_idBOW = mmioFOURCC('B', 'O', 'W', ' '); // name guessed; tag reads "BOW "

// GLOBAL: GRACHTEN 0x00522050
static MEIffID g_idSTRN = mmioFOURCC('S', 'T', 'R', 'N'); // name guessed

// GLOBAL: GRACHTEN 0x0052204c
static MEIffID g_idLAPS = mmioFOURCC('L', 'A', 'P', 'S'); // name guessed

// GLOBAL: GRACHTEN 0x00522048
static MEIffID g_idPKUP = mmioFOURCC('P', 'K', 'U', 'P'); // name guessed

// GLOBAL: GRACHTEN 0x00522044
static MEIffID g_idWAYP = mmioFOURCC('W', 'A', 'Y', 'P'); // name guessed

// GLOBAL: GRACHTEN 0x00522040
static MEIffID g_idSTSC = mmioFOURCC('S', 'T', 'S', 'C'); // name guessed

// GLOBAL: GRACHTEN 0x0052203c
static MEIffID g_idDIFF = mmioFOURCC('D', 'I', 'F', 'F'); // name guessed

// GLOBAL: GRACHTEN 0x00522038
static MEIffID g_idUJOY = mmioFOURCC('U', 'J', 'O', 'Y'); // name guessed

// GLOBAL: GRACHTEN 0x00522034
static MEIffID g_idAISC = mmioFOURCC('A', 'I', 'S', 'C'); // name guessed

// GLOBAL: GRACHTEN 0x00522030
static MEIffID g_idDESC = mmioFOURCC('D', 'E', 'S', 'C'); // name guessed

// GLOBAL: GRACHTEN 0x0052202c
static MEIffID g_idMAPR = mmioFOURCC('M', 'A', 'P', 'R'); // name guessed

// GLOBAL: GRACHTEN 0x00522028
static MEIffID g_idEHLP = mmioFOURCC('E', 'H', 'L', 'P'); // name guessed

// The two floats of a point. name guessed
inline void ReadVector2(CGameInfoParams& p_params, MEVector2* p_out)
{
    ReadParamValue(p_params, &p_out->m_x);
    ReadParamValue(p_params, &p_out->m_y);
}

// Reads a water area: either one WAYP chunk with the position, the size and
// 0x10 (what WriteWaterArea writes), or a WPCL group whose SPHR chunk gives
// only the position, with a default size and 0x10. Then the area puts its
// controls and springs in place. names guessed
// FUNCTION: GRACHTEN 0x004589d0
void ReadWaterArea(CGameInfoParams& p_params, CGameInfoFile& p_file, CWaterArea* p_area) // name guessed
{
    if (!p_file.m_unk0x10 && p_file.m_unk0x04.m_id == g_idWAYP.m_id) {
        ReadVector2(p_params, &p_area->m_position);
        ReadVector2(p_params, &p_area->m_size);
        ReadParamValue(p_params, &p_area->m_unk0x10);
        p_area->FUN_004591f0();
    }
    else if (p_file.m_unk0x10 && p_file.m_unk0x04.m_id == g_idWPCL.m_id) {
        if (p_file.NextChunk()) {
            do {
                CGameInfoFile chunk(p_params);
                if (chunk.m_unk0x04.m_id == g_idSPHR.m_id) {
                    ReadVector2(p_params, &p_area->m_position);
                    p_area->m_unk0x10 = 2.0f;
                    p_area->m_size = MEVector2(0.0f, 1.0f);
                }
                chunk.Close();
            } while (p_file.NextChunk());
        }
        p_area->FUN_004591f0();
    }
    p_file.Close();
}

// Saves a water area as one WAYP chunk: the position, the size and 0x10.
// names guessed
// FUNCTION: GRACHTEN 0x00458ad0
void WriteWaterArea(CGameInfoParams& p_params, CWaterArea* p_area) // name guessed
{
    CGameInfoChunk chunk(p_params, g_idWAYP, false); // name guessed
    WriteParamValue(p_params, p_area->m_position.m_x);
    WriteParamValue(p_params, p_area->m_position.m_y);
    WriteParamValue(p_params, p_area->m_size.m_x);
    WriteParamValue(p_params, p_area->m_size.m_y);
    WriteParamValue(p_params, p_area->m_unk0x10);
    chunk.End();
}

void ReadFloatingControl(CGameInfoParams& p_params, CGameInfoFile& p_file, CFloatingControl* p_control); // 0x004420c0

// GLOBAL: GRACHTEN 0x004edabc
static const float g_buoySpring = 200.0f; // name guessed

// GLOBAL: GRACHTEN 0x004edac0
static const float g_buoyDamping = 1.0f; // name guessed

// An end of a spring, as MESpringEnd, that copies its point with the
// out-of-line copy constructor 0x00419e20 (see engine/methreedwords.h).
// names guessed
struct CBuoySpringEnd {
    CBuoySpringEnd(const CThreeDwords& p_point) : m_control(NULL), m_point(p_point) {}
    CBuoySpringEnd(MEControl* p_control, const CThreeDwords& p_point) : m_control(p_control), m_point(p_point) {}

    MEControl* m_control; // 0x00
    CThreeDwords m_point; // 0x04
};

// The spring that ties p_buoy to its place. name guessed
inline MESpringActuator* CreateBuoySpring(MEControl* p_buoy)
{
    return new MESpringActuator(
        (const MESpringEnd&) CBuoySpringEnd((const CThreeDwords&) MEVector3(0.0f, 0.0f, 0.0f)),
        (const MESpringEnd&) CBuoySpringEnd(p_buoy, (const CThreeDwords&) MEVector3(0.0f, -1.0f, 0.0f)),
        1.0f,
        g_buoySpring,
        g_buoyDamping
    );
}

// Loads the two buoys of the area, one at each side, and ties each to its
// place with a spring; a finish line gets the finish buoy twice.
// names guessed
// Still different: registers, and some places on the stack. The inline budget
// of the original left MERefPtr's Clear and AddRef as calls, which the
// inline_depth(0) blocks copy.
// FUNCTION: GRACHTEN 0x00458c50
void CWaterArea::CreateBuoys(bool p_finish)
{
    ((CRefHolder*) &m_unk0x14)->SetRef(NULL);
    ((CRefHolder*) &m_unk0x18)->SetRef(NULL);
    if (m_unk0x1c) {
        m_unk0x1c->VTable0x04();
        ((CRefHolder*) &m_unk0x1c)->SetRef(NULL);
    }
    if (m_unk0x20) {
        m_unk0x20->VTable0x04();
        ((CRefHolder*) &m_unk0x20)->SetRef(NULL);
    }

    CFloatingControl* buoy = new CFloatingControl(); // name guessed
    const char* name = p_finish ? "Media\\InGameInfo\\finishbuoy.fct" : "Media\\InGameInfo\\leftbuoy.fct"; // name guessed
    {
        CGameInfoParams params(name); // name guessed
        if (params.m_unk0x00) {
            params.SetRange(0, 0.1f);
            CGameInfoFile file(params); // name guessed
            if (file.m_unk0x04.m_id != g_idFLCL.m_id) {
                MEDebugPrint("ERROR: %s, unexpected chunk %s, expected %s.\n", name, file.m_unk0x04.GetIdString(),
                             g_idFLCL.GetIdString());
            }
            else {
                ReadFloatingControl(params, file, buoy);
                file.Close();
            }
        }
    }
    buoy->m_physics->m_unk0x111 = true;
    buoy->m_physics->m_unk0x112 = true;
#pragma inline_depth(0)
    if (m_unk0x1c.m_ptr != buoy) {
        ((MERefPtr<MEReferencable>*) &m_unk0x1c)->Clear();
        m_unk0x1c.m_ptr = buoy;
        ((CRefHolder*) &m_unk0x1c)->AddRefHolder();
    }
#pragma inline_depth()
    MESpringActuator* spring = CreateBuoySpring(m_unk0x1c); // name guessed
#pragma inline_depth(0)
    if (m_unk0x14.m_ptr != spring) {
        ((MERefPtr<MEReferencable>*) &m_unk0x14)->Clear();
        m_unk0x14.m_ptr = spring;
        ((CRefHolder*) &m_unk0x14)->AddRefHolder();
    }
#pragma inline_depth()
    m_unk0x1c->AddObserver((MEControlObserver*) m_unk0x14.m_ptr);
    g_world->AddChild(m_unk0x1c);

    buoy = new CFloatingControl();
    name = p_finish ? "Media\\InGameInfo\\finishbuoy.fct" : "Media\\InGameInfo\\rightbuoy.fct";
    {
        CGameInfoParams params(name); // name guessed
        if (params.m_unk0x00) {
            params.SetRange(0, 0.1f);
            CGameInfoFile file(params); // name guessed
            if (file.m_unk0x04.m_id != g_idFLCL.m_id) {
                MEDebugPrint("ERROR: %s, unexpected chunk %s, expected %s.\n", name, file.m_unk0x04.GetIdString(),
                             g_idFLCL.GetIdString());
            }
            else {
                ReadFloatingControl(params, file, buoy);
                file.Close();
            }
        }
    }
    buoy->m_physics->m_unk0x111 = true;
    buoy->m_physics->m_unk0x112 = true;
#pragma inline_depth(0)
    if (m_unk0x20.m_ptr != buoy) {
        ((MERefPtr<MEReferencable>*) &m_unk0x20)->Clear();
        m_unk0x20.m_ptr = buoy;
        ((CRefHolder*) &m_unk0x20)->AddRefHolder();
    }
#pragma inline_depth()
    ((CRefHolder*) &m_unk0x18)->SetRef(new MESpringActuator(
        MEVector3(0.0f, 0.0f, 0.0f),
        (const MESpringEnd&) CBuoySpringEnd(m_unk0x20, (const CThreeDwords&) MEVector3(0.0f, -1.0f, 0.0f)),
        1.0f,
        g_buoySpring,
        g_buoyDamping
    ));
    m_unk0x20->AddObserver((MEControlObserver*) m_unk0x18.m_ptr);
    g_world->AddChild(m_unk0x20);
    FUN_004591f0();
}
