#include "game/gameinfo.h"
#include "game/objectlist.h"
#include "game/bridgebounds.h"
#include "game/canalbounds.h"
#include "game/gameconfig.h"
#include "game/grachtenapp.h" // theApp's load progress and settings
#include "game/level.h"
#include "game/unknowns.h" // CRefHolder::AddRefHolder (0x00403f20)
#include "game/watercontrol.h"
#include "engine/meutil.h" // MEGetFolder
#include <mmsystem.h> // mmioFOURCC; MEIffID comes from gameinfo.h

// One more copy of the game's chunk-ID list (see game/meiffid.cpp), for the
// globals at 0x0052067c down to 0x00520464. Each game source file that included the
// ID list got its own copy; the initializers here are at 0x0040db40-0x0040e3a0.
// VC6 puts a global's initializer where the global is defined, so this is the
// copy of the file whose code follows, CItemSource's (0x0040e620 on); its save
// function (0x0040fe80) uses it and is written at the end. The names are guesses, and
// `static` keeps the copies apart.

// GLOBAL: GRACHTEN 0x0052067c
static MEIffID g_idMDL = mmioFOURCC('M', 'D', 'L', ' '); // name guessed

// GLOBAL: GRACHTEN 0x00520678
static MEIffID g_idSMDL = mmioFOURCC('S', 'M', 'D', 'L'); // name guessed

// GLOBAL: GRACHTEN 0x00520674
static MEIffID g_idMESH = mmioFOURCC('M', 'E', 'S', 'H'); // name guessed

// GLOBAL: GRACHTEN 0x00520670
static MEIffID g_idMATR = mmioFOURCC('M', 'A', 'T', 'R'); // name guessed

// GLOBAL: GRACHTEN 0x0052066c
static MEIffID g_idVTXB = mmioFOURCC('V', 'T', 'X', 'B'); // name guessed; tag reads "VTXB"

// GLOBAL: GRACHTEN 0x00520668
static MEIffID g_idVTIB = mmioFOURCC('V', 'T', 'I', 'B'); // name guessed; tag reads "VTIB"

// GLOBAL: GRACHTEN 0x00520664
static MEIffID g_idSPLN = mmioFOURCC('S', 'P', 'L', 'N'); // name guessed

// GLOBAL: GRACHTEN 0x00520660
static MEIffID g_idPHYS = mmioFOURCC('P', 'H', 'Y', 'S'); // name guessed

// GLOBAL: GRACHTEN 0x0052065c
static MEIffID g_idFOG = mmioFOURCC('F', 'O', 'G', ' '); // name guessed; tag reads "FOG "

// GLOBAL: GRACHTEN 0x00520658
static MEIffID g_idAMBL = mmioFOURCC('A', 'M', 'B', 'L'); // name guessed

// GLOBAL: GRACHTEN 0x00520654
static MEIffID g_idDIRL = mmioFOURCC('D', 'I', 'R', 'L'); // name guessed

// GLOBAL: GRACHTEN 0x00520650
static MEIffID g_idLENS = mmioFOURCC('L', 'E', 'N', 'S'); // name guessed

// GLOBAL: GRACHTEN 0x0052064c
static MEIffID g_id3DST = mmioFOURCC('3', 'D', 'S', 'T'); // name guessed

// GLOBAL: GRACHTEN 0x00520648
static MEIffID g_idAUST = mmioFOURCC('A', 'U', 'S', 'T'); // name guessed

// GLOBAL: GRACHTEN 0x00520644
static MEIffID g_idAUSS = mmioFOURCC('A', 'U', 'S', 'S'); // name guessed

// GLOBAL: GRACHTEN 0x00520640
static MEIffID g_idPTCL = mmioFOURCC('P', 'T', 'C', 'L'); // name guessed

// GLOBAL: GRACHTEN 0x0052063c
static MEIffID g_idTDBE = mmioFOURCC('T', 'D', 'B', 'E'); // name guessed

// GLOBAL: GRACHTEN 0x00520638
static MEIffID g_idNAME = mmioFOURCC('N', 'A', 'M', 'E'); // name guessed

// GLOBAL: GRACHTEN 0x00520634
static MEIffID g_idLIST = mmioFOURCC('L', 'I', 'S', 'T'); // name guessed

// GLOBAL: GRACHTEN 0x00520630
static MEIffID g_idITEM = mmioFOURCC('I', 'T', 'E', 'M'); // name guessed

// GLOBAL: GRACHTEN 0x0052062c
static MEIffID g_idPROP = mmioFOURCC('P', 'R', 'O', 'P'); // name guessed

// GLOBAL: GRACHTEN 0x00520628
static MEIffID g_idACOL = mmioFOURCC('A', 'C', 'O', 'L'); // name guessed

// GLOBAL: GRACHTEN 0x00520624
static MEIffID g_idDCOL = mmioFOURCC('D', 'C', 'O', 'L'); // name guessed

// GLOBAL: GRACHTEN 0x00520620
static MEIffID g_idSCOL = mmioFOURCC('S', 'C', 'O', 'L'); // name guessed

// GLOBAL: GRACHTEN 0x0052061c
static MEIffID g_idSLVL = mmioFOURCC('S', 'L', 'V', 'L'); // name guessed

// GLOBAL: GRACHTEN 0x00520618
static MEIffID g_idGLOS = mmioFOURCC('G', 'L', 'O', 'S'); // name guessed

// GLOBAL: GRACHTEN 0x00520614
static MEIffID g_idTEX = mmioFOURCC('T', 'E', 'X', ' '); // name guessed; tag reads "TEX "

// GLOBAL: GRACHTEN 0x00520610
static MEIffID g_idTEXA = mmioFOURCC('T', 'E', 'X', 'A'); // name guessed

// GLOBAL: GRACHTEN 0x0052060c
static MEIffID g_idTEXE = mmioFOURCC('T', 'E', 'X', 'E'); // name guessed

// GLOBAL: GRACHTEN 0x00520608
static MEIffID g_idALPH = mmioFOURCC('A', 'L', 'P', 'H'); // name guessed

// GLOBAL: GRACHTEN 0x00520604
static MEIffID g_idZRD = mmioFOURCC('Z', 'R', 'D', ' '); // name guessed; tag reads "ZRD "

// GLOBAL: GRACHTEN 0x00520600
static MEIffID g_idZWR = mmioFOURCC('Z', 'W', 'R', ' '); // name guessed; tag reads "ZWR "

// GLOBAL: GRACHTEN 0x005205fc
static MEIffID g_idSPHR = mmioFOURCC('S', 'P', 'H', 'R'); // name guessed

// GLOBAL: GRACHTEN 0x005205f8
static MEIffID g_idSPHT = mmioFOURCC('S', 'P', 'H', 'T'); // name guessed

// GLOBAL: GRACHTEN 0x005205f4
static MEIffID g_idDIM = mmioFOURCC('D', 'I', 'M', ' '); // name guessed; tag reads "DIM "

// GLOBAL: GRACHTEN 0x005205f0
static MEIffID g_idMASS = mmioFOURCC('M', 'A', 'S', 'S'); // name guessed

// GLOBAL: GRACHTEN 0x005205ec
static MEIffID g_idELAS = mmioFOURCC('E', 'L', 'A', 'S'); // name guessed

// GLOBAL: GRACHTEN 0x005205e8
static MEIffID g_idFRIC = mmioFOURCC('F', 'R', 'I', 'C'); // name guessed

// GLOBAL: GRACHTEN 0x005205e4
static MEIffID g_idCDMP = mmioFOURCC('C', 'D', 'M', 'P'); // name guessed

// GLOBAL: GRACHTEN 0x005205e0
static MEIffID g_idDMP = mmioFOURCC('D', 'M', 'P', ' '); // name guessed; tag reads "DMP "

// GLOBAL: GRACHTEN 0x005205dc
static MEIffID g_idFLAR = mmioFOURCC('F', 'L', 'A', 'R'); // name guessed

// GLOBAL: GRACHTEN 0x005205d8
static MEIffID g_idSPRG = mmioFOURCC('S', 'P', 'R', 'G'); // name guessed

// GLOBAL: GRACHTEN 0x005205d4
static MEIffID g_idDEST = mmioFOURCC('D', 'E', 'S', 'T'); // name guessed

// GLOBAL: GRACHTEN 0x005205d0
static MEIffID g_idEMIS = mmioFOURCC('E', 'M', 'I', 'S'); // name guessed

// GLOBAL: GRACHTEN 0x005205cc
static MEIffID g_idLIFE = mmioFOURCC('L', 'I', 'F', 'E'); // name guessed

// GLOBAL: GRACHTEN 0x005205c8
static MEIffID g_idSPRD = mmioFOURCC('S', 'P', 'R', 'D'); // name guessed

// GLOBAL: GRACHTEN 0x005205c4
static MEIffID g_idSPEE = mmioFOURCC('S', 'P', 'E', 'E'); // name guessed

// GLOBAL: GRACHTEN 0x005205c0
static MEIffID g_idPLAN = mmioFOURCC('P', 'L', 'A', 'N'); // name guessed

// GLOBAL: GRACHTEN 0x005205bc
static MEIffID g_idISPD = mmioFOURCC('I', 'S', 'P', 'D'); // name guessed

// GLOBAL: GRACHTEN 0x005205b8
static MEIffID g_idACCL = mmioFOURCC('A', 'C', 'C', 'L'); // name guessed

// GLOBAL: GRACHTEN 0x005205b4
static MEIffID g_idLINE = mmioFOURCC('L', 'I', 'N', 'E'); // name guessed

// GLOBAL: GRACHTEN 0x005205b0
static MEIffID g_idRSPD = mmioFOURCC('R', 'S', 'P', 'D'); // name guessed

// GLOBAL: GRACHTEN 0x005205ac
static MEIffID g_idSSZE = mmioFOURCC('S', 'S', 'Z', 'E'); // name guessed

// GLOBAL: GRACHTEN 0x005205a8
static MEIffID g_idMSZE = mmioFOURCC('M', 'S', 'Z', 'E'); // name guessed

// GLOBAL: GRACHTEN 0x005205a4
static MEIffID g_idESZE = mmioFOURCC('E', 'S', 'Z', 'E'); // name guessed

// GLOBAL: GRACHTEN 0x005205a0
static MEIffID g_idSCOL2 = mmioFOURCC('S', 'C', 'O', 'L'); // name guessed; second global with tag "SCOL"

// GLOBAL: GRACHTEN 0x0052059c
static MEIffID g_idMCOL = mmioFOURCC('M', 'C', 'O', 'L'); // name guessed

// GLOBAL: GRACHTEN 0x00520598
static MEIffID g_idECOL = mmioFOURCC('E', 'C', 'O', 'L'); // name guessed

// GLOBAL: GRACHTEN 0x00520594
static MEIffID g_idANIT = mmioFOURCC('A', 'N', 'I', 'T'); // name guessed

// GLOBAL: GRACHTEN 0x00520590
static MEIffID g_idANIT2 = mmioFOURCC('A', 'N', 'I', 'T'); // name guessed; second global with tag "ANIT"

// GLOBAL: GRACHTEN 0x0052058c
static MEIffID g_idLGT1 = mmioFOURCC('L', 'G', 'T', '1'); // name guessed

// GLOBAL: GRACHTEN 0x00520588
static MEIffID g_idLGTA = mmioFOURCC('L', 'G', 'T', 'A'); // name guessed

// GLOBAL: GRACHTEN 0x00520584
static MEIffID g_idREFL = mmioFOURCC('R', 'E', 'F', 'L'); // name guessed

// GLOBAL: GRACHTEN 0x00520580
static MEIffID g_idMIPS = mmioFOURCC('M', 'I', 'P', 'S'); // name guessed

// GLOBAL: GRACHTEN 0x0052057c
static MEIffID g_idATES = mmioFOURCC('A', 'T', 'E', 'S'); // name guessed

// GLOBAL: GRACHTEN 0x00520578
static MEIffID g_idATVL = mmioFOURCC('A', 'T', 'V', 'L'); // name guessed

// GLOBAL: GRACHTEN 0x00520574
static MEIffID g_idWIND = mmioFOURCC('W', 'I', 'N', 'D'); // name guessed

// GLOBAL: GRACHTEN 0x00520570
static MEIffID g_idSMOO = mmioFOURCC('S', 'M', 'O', 'O'); // name guessed; tag reads "SMOO"

// GLOBAL: GRACHTEN 0x0052056c
static MEIffID g_idDFOG = mmioFOURCC('D', 'F', 'O', 'G'); // name guessed

// GLOBAL: GRACHTEN 0x00520568
static MEIffID g_idTEXF = mmioFOURCC('T', 'E', 'X', 'F'); // name guessed

// GLOBAL: GRACHTEN 0x00520564
static MEIffID g_idGINF = mmioFOURCC('G', 'I', 'N', 'F'); // name guessed

// GLOBAL: GRACHTEN 0x00520560
static MEIffID g_idGCHR = mmioFOURCC('G', 'C', 'H', 'R'); // name guessed

// GLOBAL: GRACHTEN 0x0052055c
static MEIffID g_idGCLI = mmioFOURCC('G', 'C', 'L', 'I'); // name guessed

// GLOBAL: GRACHTEN 0x00520558
static MEIffID g_idGCUL = mmioFOURCC('G', 'C', 'U', 'L'); // name guessed

// GLOBAL: GRACHTEN 0x00520554
static MEIffID g_idSSEE = mmioFOURCC('S', 'S', 'E', 'E'); // name guessed

// GLOBAL: GRACHTEN 0x00520550
static MEIffID g_idEEGG = mmioFOURCC('E', 'E', 'G', 'G'); // name guessed

// GLOBAL: GRACHTEN 0x0052054c
static MEIffID g_idGCHM = mmioFOURCC('G', 'C', 'H', 'M'); // name guessed

// GLOBAL: GRACHTEN 0x00520548
static MEIffID g_idGCHL = mmioFOURCC('G', 'C', 'H', 'L'); // name guessed

// GLOBAL: GRACHTEN 0x00520544
static MEIffID g_idGTRK = mmioFOURCC('G', 'T', 'R', 'K'); // name guessed

// GLOBAL: GRACHTEN 0x00520540
static MEIffID g_idGTLI = mmioFOURCC('G', 'T', 'L', 'I'); // name guessed

// GLOBAL: GRACHTEN 0x0052053c
static MEIffID g_idLVL = mmioFOURCC('L', 'V', 'L', ' '); // name guessed; tag reads "LVL "

// GLOBAL: GRACHTEN 0x00520538
static MEIffID g_idSECT = mmioFOURCC('S', 'E', 'C', 'T'); // name guessed

// GLOBAL: GRACHTEN 0x00520534
static MEIffID g_idSECD = mmioFOURCC('S', 'E', 'C', 'D'); // name guessed

// GLOBAL: GRACHTEN 0x00520530
static MEIffID g_idCBND = mmioFOURCC('C', 'B', 'N', 'D'); // name guessed

// GLOBAL: GRACHTEN 0x0052052c
static MEIffID g_idBBND = mmioFOURCC('B', 'B', 'N', 'D'); // name guessed

// GLOBAL: GRACHTEN 0x00520528
static MEIffID g_idWTCL = mmioFOURCC('W', 'T', 'C', 'L'); // name guessed

// GLOBAL: GRACHTEN 0x00520524
static MEIffID g_idFLCL = mmioFOURCC('F', 'L', 'C', 'L'); // name guessed

// GLOBAL: GRACHTEN 0x00520520
static MEIffID g_idFAKF = mmioFOURCC('F', 'A', 'K', 'F'); // name guessed

// GLOBAL: GRACHTEN 0x0052051c
static MEIffID g_idBTCL = mmioFOURCC('B', 'T', 'C', 'L'); // name guessed

// GLOBAL: GRACHTEN 0x00520518
static MEIffID g_idWPCL = mmioFOURCC('W', 'P', 'C', 'L'); // name guessed

// GLOBAL: GRACHTEN 0x00520514
MEIffID g_itemSourceIdSCEN = mmioFOURCC('S', 'C', 'E', 'N'); // name guessed

// GLOBAL: GRACHTEN 0x00520510
static MEIffID g_idSTAG = mmioFOURCC('S', 'T', 'A', 'G'); // name guessed

// GLOBAL: GRACHTEN 0x0052050c
static MEIffID g_idHIGH = mmioFOURCC('H', 'I', 'G', 'H'); // name guessed

// GLOBAL: GRACHTEN 0x00520508
static MEIffID g_idPLYR = mmioFOURCC('P', 'L', 'Y', 'R'); // name guessed

// GLOBAL: GRACHTEN 0x00520504
static MEIffID g_idHELP = mmioFOURCC('H', 'E', 'L', 'P'); // name guessed

// GLOBAL: GRACHTEN 0x00520500
static MEIffID g_idMPOS = mmioFOURCC('M', 'P', 'O', 'S'); // name guessed

// GLOBAL: GRACHTEN 0x005204fc
static MEIffID g_idSTAN = mmioFOURCC('S', 'T', 'A', 'N'); // name guessed

// GLOBAL: GRACHTEN 0x005204f8
static MEIffID g_idMPOW = mmioFOURCC('M', 'P', 'O', 'W'); // name guessed

// GLOBAL: GRACHTEN 0x005204f4
static MEIffID g_idMAXV = mmioFOURCC('M', 'A', 'X', 'V'); // name guessed

// GLOBAL: GRACHTEN 0x005204f0
static MEIffID g_idMSND = mmioFOURCC('M', 'S', 'N', 'D'); // name guessed

// GLOBAL: GRACHTEN 0x005204ec
static MEIffID g_idPELE = mmioFOURCC('P', 'E', 'L', 'E'); // name guessed

// GLOBAL: GRACHTEN 0x005204e8
static MEIffID g_idPPNT = mmioFOURCC('P', 'P', 'N', 'T'); // name guessed

// GLOBAL: GRACHTEN 0x005204e4
static MEIffID g_idCPLS = mmioFOURCC('C', 'P', 'L', 'S'); // name guessed

// GLOBAL: GRACHTEN 0x005204e0
static MEIffID g_idCPLG = mmioFOURCC('C', 'P', 'L', 'G'); // name guessed

// GLOBAL: GRACHTEN 0x005204dc
static MEIffID g_idCPLC = mmioFOURCC('C', 'P', 'L', 'C'); // name guessed

// GLOBAL: GRACHTEN 0x005204d8
static MEIffID g_idSTRT = mmioFOURCC('S', 'T', 'R', 'T'); // name guessed

// GLOBAL: GRACHTEN 0x005204d4
static MEIffID g_idANIM = mmioFOURCC('A', 'N', 'I', 'M'); // name guessed

// GLOBAL: GRACHTEN 0x005204d0
static MEIffID g_idSCFN = mmioFOURCC('S', 'C', 'F', 'N'); // name guessed

// GLOBAL: GRACHTEN 0x005204cc
static MEIffID g_idSTFN = mmioFOURCC('S', 'T', 'F', 'N'); // name guessed

// GLOBAL: GRACHTEN 0x005204c8
static MEIffID g_idGMOB = mmioFOURCC('G', 'M', 'O', 'B'); // name guessed

// GLOBAL: GRACHTEN 0x005204c4
static MEIffID g_idMNOB = mmioFOURCC('M', 'N', 'O', 'B'); // name guessed

// GLOBAL: GRACHTEN 0x005204c0
static MEIffID g_idCHOB = mmioFOURCC('C', 'H', 'O', 'B'); // name guessed

// GLOBAL: GRACHTEN 0x005204bc
static MEIffID g_idLVFN = mmioFOURCC('L', 'V', 'F', 'N'); // name guessed

// GLOBAL: GRACHTEN 0x005204b8
static MEIffID g_idCBFN = mmioFOURCC('C', 'B', 'F', 'N'); // name guessed

// GLOBAL: GRACHTEN 0x005204b4
static MEIffID g_idBBFN = mmioFOURCC('B', 'B', 'F', 'N'); // name guessed

// GLOBAL: GRACHTEN 0x005204b0
static MEIffID g_idWFN = mmioFOURCC('W', 'F', 'N', ' '); // name guessed; tag reads "WFN "

// GLOBAL: GRACHTEN 0x005204ac
static MEIffID g_idBOOK = mmioFOURCC('B', 'O', 'O', 'K'); // name guessed

// GLOBAL: GRACHTEN 0x005204a8
static MEIffID g_idSKY = mmioFOURCC('S', 'K', 'Y', ' '); // name guessed; tag reads "SKY "

// GLOBAL: GRACHTEN 0x005204a4
static MEIffID g_idBTIM = mmioFOURCC('B', 'T', 'I', 'M'); // name guessed

// GLOBAL: GRACHTEN 0x005204a0
static MEIffID g_idLABE = mmioFOURCC('L', 'A', 'B', 'E'); // name guessed

// GLOBAL: GRACHTEN 0x0052049c
static MEIffID g_idTOBE = mmioFOURCC('T', 'O', 'B', 'E'); // name guessed

// GLOBAL: GRACHTEN 0x00520498
static MEIffID g_idTRHI = mmioFOURCC('T', 'R', 'H', 'I'); // name guessed

// GLOBAL: GRACHTEN 0x00520494
static MEIffID g_idCHAM = mmioFOURCC('C', 'H', 'A', 'M'); // name guessed

// GLOBAL: GRACHTEN 0x00520490
static MEIffID g_idBOW = mmioFOURCC('B', 'O', 'W', ' '); // name guessed; tag reads "BOW "

// GLOBAL: GRACHTEN 0x0052048c
static MEIffID g_idSTRN = mmioFOURCC('S', 'T', 'R', 'N'); // name guessed

// GLOBAL: GRACHTEN 0x00520488
static MEIffID g_idLAPS = mmioFOURCC('L', 'A', 'P', 'S'); // name guessed

// GLOBAL: GRACHTEN 0x00520484
static MEIffID g_idPKUP = mmioFOURCC('P', 'K', 'U', 'P'); // name guessed

// GLOBAL: GRACHTEN 0x00520480
static MEIffID g_idWAYP = mmioFOURCC('W', 'A', 'Y', 'P'); // name guessed

// GLOBAL: GRACHTEN 0x0052047c
static MEIffID g_idSTSC = mmioFOURCC('S', 'T', 'S', 'C'); // name guessed

// GLOBAL: GRACHTEN 0x00520478
static MEIffID g_idDIFF = mmioFOURCC('D', 'I', 'F', 'F'); // name guessed

// GLOBAL: GRACHTEN 0x00520474
static MEIffID g_idUJOY = mmioFOURCC('U', 'J', 'O', 'Y'); // name guessed

// GLOBAL: GRACHTEN 0x00520470
static MEIffID g_idAISC = mmioFOURCC('A', 'I', 'S', 'C'); // name guessed

// GLOBAL: GRACHTEN 0x0052046c
static MEIffID g_idDESC = mmioFOURCC('D', 'E', 'S', 'C'); // name guessed

// GLOBAL: GRACHTEN 0x00520468
static MEIffID g_idMAPR = mmioFOURCC('M', 'A', 'P', 'R'); // name guessed

// GLOBAL: GRACHTEN 0x00520464
static MEIffID g_idEHLP = mmioFOURCC('E', 'H', 'L', 'P'); // name guessed

// Reads one STSC chunk into an entry the loader makes on its stack: the two
// names, the transform, 0x38 and 0x3c. 0x3c keeps 2 when the file leaves it
// out, and the entry gives up the reference it held at 0x40. names guessed
// FUNCTION: GRACHTEN 0x0040e3b0
void ReadItemSourceEntry(CGameInfoParams& p_params, CItemSourceEntry* p_entry)
{
    long unk = 2; // name guessed
    ReadParamToken(p_params, p_entry->m_unk0x00);
    ReadTransform(p_params, (float*) &p_entry->m_unk0x08);
    ReadParamToken(p_params, p_entry->m_unk0x04);
    ReadParamBool(p_params, &p_entry->m_unk0x38);
    ReadParamLong(p_params, &unk);
    p_entry->m_unk0x3c = unk;
    p_entry->m_unk0x40.Clear();
}

// Writes one STSC chunk of a placed object: its two names, its transform,
// 0x38 and 0x3c. The item source's save inlines this copy (same file); the
// stage save (0x00412700) calls it. names guessed
// FUNCTION: GRACHTEN 0x0040e430
void WriteItemSourceEntry(CGameInfoParams& p_params, CItemSourceEntry* p_entry)
{
    WriteParamString(p_params, p_entry->m_unk0x00);
    WriteTransform(p_params, p_entry->m_unk0x08);
    WriteParamString(p_params, p_entry->m_unk0x04);
    WriteParamByte(p_params, p_entry->m_unk0x38);
    WriteParamLong(p_params, p_entry->m_unk0x3c);
}

void ReadCanalBounds(CGameInfoParams& p_params, CGameInfoFile& p_file, CCanalBounds* p_bounds); // 0x0043d280, in game/iffids/ids_0043adc0.cpp
void FUN_00408200(float p_progress); // 0x00408200, in game/grachtenapp.cpp: moves the shutter while a level loads

// MERefPtr's assignments as the exe has them here, the same helpers as in
// game/itemlistsource.cpp: the count drops through the out-of-line
// ReleaseCount (0x00404530), and goes up through CRefHolder::AddRefHolder
// (0x00403f20) or inline. names guessed
template <class T>
inline void DropRef(MERefPtr<T>& p_ref)
{
    if (p_ref.m_ptr) {
        p_ref.m_ptr->ReleaseCount();
        p_ref.m_ptr = NULL;
    }
}

template <class T>
inline void ClearRef(MERefPtr<T>& p_ref)
{
    if (p_ref.m_ptr) {
        p_ref.m_ptr->ReleaseCount();
        p_ref.m_ptr = NULL;
        ((CRefHolder*) &p_ref)->AddRefHolder();
    }
}

template <class T>
inline void AssignRef(MERefPtr<T>& p_ref, T* p_ptr)
{
    if (p_ref.m_ptr != p_ptr) {
        if (p_ref.m_ptr) {
            p_ref.m_ptr->ReleaseCount();
            p_ref.m_ptr = NULL;
        }
        p_ref.m_ptr = p_ptr;
        ((CRefHolder*) &p_ref)->AddRefHolder();
    }
}

template <class T>
inline void AssignRefInline(MERefPtr<T>& p_ref, T* p_ptr)
{
    if (p_ref.m_ptr != p_ptr) {
        DropRef(p_ref);
        p_ref.m_ptr = p_ptr;
        if (p_ptr) {
            p_ptr->AddRef();
        }
    }
}

inline bool IsSameId(const MEIffID& p_a, const MEIffID& p_b)
{
    return p_a.m_id == p_b.m_id;
}

// Reads a canal bounds file; false when it can't be read or holds no CBND
// group. The item source's reader inlines it. names guessed
static bool LoadCanalBounds(CCanalBounds* p_bounds, const char* p_path)
{
    CGameInfoParams params(p_path); // name guessed
    if (!params.m_unk0x00) {
        return false;
    }
    params.SetRange(FUN_00408200, 0.1f);
    CGameInfoFile file(params); // name guessed
    if (file.m_unk0x04.m_id != g_idCBND.m_id) {
        MEDebugPrint("ERROR: %s, unexpected chunk %s, expected %s.\n", p_path,
                     file.m_unk0x04.GetIdString(), g_idCBND.GetIdString());
        return false;
    }
    ReadCanalBounds(params, file, p_bounds);
    file.Close();
    return true;
}

// Loads the water from the file of the detail setting. name guessed
inline void ReadWater(CGameInfoParams& p_params, CItemSource* p_source, const CString& p_folder)
{
    if (p_source->m_unk0x20) {
        p_source->m_unk0x20->VTable0x04();
        ClearRef(p_source->m_unk0x20);
    }
    ReadParamToken(p_params, p_source->m_waterFile0);
    ReadParamToken(p_params, p_source->m_waterFile1);
    ReadParamToken(p_params, p_source->m_waterFile2);
    int quality = theApp.m_config.GetUnk0x50(); // name guessed
    DWORD start = GetTickCount(); // name guessed
    AssignRefInline(p_source->m_unk0x20, new CWaterControl());
    p_source->m_unk0x20->SetQuality(quality);
    bool loaded; // name guessed
    switch (quality) {
    case 0:
        loaded = p_source->m_unk0x20->Load(p_folder + p_source->m_waterFile0);
        break;
    case 1:
        loaded = p_source->m_unk0x20->Load(p_folder + p_source->m_waterFile1);
        break;
    case 2:
        loaded = p_source->m_unk0x20->Load(p_folder + p_source->m_waterFile2);
        break;
    }
    if (!loaded) {
        if (p_source->m_unk0x20) {
            p_source->m_unk0x20->VTable0x04();
            DropRef(p_source->m_unk0x20);
        }
    }
    MEDebugPrint("Loading of water took: %d ms\n", GetTickCount() - start);
}

// Reads what WriteItemSource writes: loads the level, the canal and bridge
// bounds and the water from the files the chunks name, adds the placed
// objects the detail setting allows, and the BOOK points. It moves the
// shutter on as it goes and prints how long each part took. names guessed
// 85.09%: the inline budget. With the water in a helper of its own the frame
// and the vector insert of the BOOK points come out as in the exe, but the
// exe also calls ReleaseCount in the inlined ReadItemSourceEntry and inlines
// DropRef in the water, which needs a smaller budget at the entry and a
// bigger one in the water than any split into helpers gave; msvc6t's plan of
// 32 splits found none. The folder and the detail setting swap stack slots.
// FUNCTION: GRACHTEN 0x0040f290
void ReadItemSource(CGameInfoParams& p_params, CGameInfoFile& p_file, CItemSource* p_source) // name guessed
{
    theApp.m_loadStep = 0.3f;
    if (p_file.IsGroup() && IsSameId(p_file.m_unk0x04, g_itemSourceIdSCEN)) {
        CString folder = GetModulePath() + CString("\\"); // name guessed
        if (p_file.NextChunk()) {
            do {
                CGameInfoFile chunk(p_params); // name guessed
                if (IsSameId(chunk.m_unk0x04, g_idLVFN)) {
                    MERefPtr<CLevel>& level = (MERefPtr<CLevel>&) p_source->m_unk0x08; // name guessed
                    if (level) {
                        level->VTable0x04();
                        ClearRef(level);
                    }
                    ReadParamToken(p_params, p_source->m_levelFile);
                    DWORD start = GetTickCount(); // name guessed
                    theApp.m_loadStep = 0.6f;
                    AssignRef(level, LoadLevel(folder + p_source->m_levelFile, FUN_00408200, 0.01f));
                    level->FUN_00449ec0(MEGetFolder(p_source->m_levelFile) + "\\NAMES.IFF");
                    theApp.m_loadTotal += theApp.m_loadStep;
                    theApp.m_loadStep = 0.3f;
                    MEDebugPrint("Loading of level took: %d ms\n", GetTickCount() - start);
                }
                else if (IsSameId(chunk.m_unk0x04, g_idCBFN)) {
                    MERefPtr<CCanalBounds>& canal = (MERefPtr<CCanalBounds>&) p_source->m_unk0x10; // name guessed
                    if (canal) {
                        canal->VTable0x04();
                        ClearRef(canal);
                    }
                    ReadParamToken(p_params, p_source->m_canalBoundsFile);
                    DWORD start = GetTickCount(); // name guessed
                    theApp.m_loadStep = 0.06f;
                    AssignRef(canal, new CCanalBounds());
                    if (!LoadCanalBounds(canal, folder + p_source->m_canalBoundsFile)) {
                        if (canal) {
                            canal->VTable0x04();
                            ClearRef(canal);
                        }
                    }
                    theApp.m_loadTotal += theApp.m_loadStep;
                    theApp.m_loadStep = 0.3f;
                    MEDebugPrint("Loading of canal bounds took: %d ms\n", GetTickCount() - start);
                }
                else if (IsSameId(chunk.m_unk0x04, g_idBBFN)) {
                    MERefPtr<CBridgeBounds>& bridge = (MERefPtr<CBridgeBounds>&) p_source->m_unk0x18; // name guessed
                    if (bridge) {
                        bridge->VTable0x04();
                        ClearRef(bridge);
                    }
                    ReadParamToken(p_params, p_source->m_bridgeBoundsFile);
                    DWORD start = GetTickCount(); // name guessed
                    AssignRef(bridge, new CBridgeBounds());
                    if (!bridge->Load(folder + p_source->m_bridgeBoundsFile)) {
                        if (bridge) {
                            bridge->VTable0x04();
                            ClearRef(bridge);
                        }
                    }
                    MEDebugPrint("Loading of bridge bounds took: %d ms\n", GetTickCount() - start);
                }
                else if (IsSameId(chunk.m_unk0x04, g_idWFN)) {
                    ReadWater(p_params, p_source, folder);
                }
                else if (IsSameId(chunk.m_unk0x04, g_idSTSC)) {
                    if (theApp.m_config.GetUnk0x4c() != 3) {
                        CItemSourceEntry entry; // name guessed
                        ReadItemSourceEntry(p_params, &entry);
                        if ((int) entry.m_unk0x3c <= (int) theApp.m_config.GetUnk0x4c()) {
                            p_source->AddEntry(entry);
                        }
                    }
                }
                else if (IsSameId(chunk.m_unk0x04, g_idBOOK)) {
                    MEVector3 point; // name guessed
                    ReadParamValue(p_params, &point.m_x);
                    ReadParamValue(p_params, &point.m_y);
                    ReadParamValue(p_params, &point.m_z);
                    p_source->m_unk0x48.push_back(point);
                }
                chunk.Close();
            } while (p_file.NextChunk());
        }
    }
    theApp.m_loadTotal += theApp.m_loadStep;
    p_file.Close();
}

// Saves an item source as a SCEN group: the level, canal bounds and bridge
// bounds files, the three water files, every placed object whose control the
// item list source does not hold (STSC: names, transform, 0x38 and 0x3c) and the BOOK
// points. names guessed
// 91.89%: from the string after WriteTransform on, the original takes its
// scratch registers one step further along (eax, ecx, edx where ours uses
// ecx, edx, eax), up to the end of the BOOK loop. A reference local for the
// transform, a pointer parameter for it and a reference for each BOOK point
// changed nothing.
// FUNCTION: GRACHTEN 0x0040fe80
void WriteItemSource(CGameInfoParams& p_params, CItemSource* p_source) // name guessed
{
    CGameInfoChunk group(p_params, g_itemSourceIdSCEN, true); // name guessed
    CGameInfoChunk level(p_params, g_idLVFN, false); // name guessed
    WriteParamString(p_params, p_source->m_levelFile);
    level.End();
    CGameInfoChunk canal(p_params, g_idCBFN, false); // name guessed
    WriteParamString(p_params, p_source->m_canalBoundsFile);
    canal.End();
    CGameInfoChunk bridge(p_params, g_idBBFN, false); // name guessed
    WriteParamString(p_params, p_source->m_bridgeBoundsFile);
    bridge.End();
    CGameInfoChunk water(p_params, g_idWFN, false); // name guessed
    WriteParamString(p_params, p_source->m_waterFile0);
    WriteParamString(p_params, p_source->m_waterFile1);
    WriteParamString(p_params, p_source->m_waterFile2);
    water.End();
    for (std::vector<CItemSourceEntry>::iterator it = p_source->m_unk0x38.begin(); it != p_source->m_unk0x38.end(); it++) {
        if (!g_objectList.m_unk0x04 || !g_objectList.m_unk0x04->FUN_00411d00(it->m_unk0x40.m_ptr)) {
            CGameInfoChunk chunk(p_params, g_idSTSC, false); // name guessed
            WriteItemSourceEntry(p_params, it);
            chunk.End();
        }
    }
    for (std::vector<MEVector3>::iterator point = p_source->m_unk0x48.begin(); point != p_source->m_unk0x48.end(); point++) {
        CGameInfoChunk chunk(p_params, g_idBOOK, false);
        WriteParamValue(p_params, point->m_x);
        WriteParamValue(p_params, point->m_y);
        WriteParamValue(p_params, point->m_z);
        chunk.End();
    }
    group.End();
}
