#include "objectlist.h"
#include "grachtenapp.h" // theApp.m_config

#include "engine/melight.h"
#include "engine/mereferencable.h" // MEReferencable::ReleaseCount (0x00404530)
#include "engine/meutil.h" // MENormalizeName, MEGetFolder
#include "aicontroller.h" // CUserController, CRacerAIController
#include "ambientsoundcontrol.h"
#include "boatcontrol.h" // CBoatControl's constructor (0x00430be0)
#include "gameconfig.h"
#include "gameinfo.h"
#include "level.h"
#include "pickupcontrol.h"
#include "waterarea.h" // the waypoints
#include "unknowns.h" // CRefHolder::AddRefHolder (0x00403f20)

#include <math.h>
#include <mbstring.h> // _mbscmp (0x004b6e4a)
#include <mmsystem.h> // mmioFOURCC; MEIffID comes from gameinfo.h

// One more copy of the game's chunk-ID list (see game/meiffid.cpp), for the
// globals at 0x0052089c down to 0x00520684. Each game source file that included the
// ID list got its own copy; the initializers here are at 0x00410810-0x00411070.
// VC6 puts a global's initializer where the global is defined, so this is the
// copy of the file whose code follows (CItemListSource, 0x00411340 on); the
// stage's save function (0x00412700) uses it too. The names are guesses, and
// `static` keeps the copies apart.

// GLOBAL: GRACHTEN 0x0052089c
static MEIffID g_idMDL = mmioFOURCC('M', 'D', 'L', ' '); // name guessed

// GLOBAL: GRACHTEN 0x00520898
static MEIffID g_idSMDL = mmioFOURCC('S', 'M', 'D', 'L'); // name guessed

// GLOBAL: GRACHTEN 0x00520894
static MEIffID g_idMESH = mmioFOURCC('M', 'E', 'S', 'H'); // name guessed

// GLOBAL: GRACHTEN 0x00520890
static MEIffID g_idMATR = mmioFOURCC('M', 'A', 'T', 'R'); // name guessed

// GLOBAL: GRACHTEN 0x0052088c
static MEIffID g_idVTXB = mmioFOURCC('V', 'T', 'X', 'B'); // name guessed; tag reads "VTXB"

// GLOBAL: GRACHTEN 0x00520888
static MEIffID g_idVTIB = mmioFOURCC('V', 'T', 'I', 'B'); // name guessed; tag reads "VTIB"

// GLOBAL: GRACHTEN 0x00520884
static MEIffID g_idSPLN = mmioFOURCC('S', 'P', 'L', 'N'); // name guessed

// GLOBAL: GRACHTEN 0x00520880
static MEIffID g_idPHYS = mmioFOURCC('P', 'H', 'Y', 'S'); // name guessed

// GLOBAL: GRACHTEN 0x0052087c
static MEIffID g_idFOG = mmioFOURCC('F', 'O', 'G', ' '); // name guessed; tag reads "FOG "

// GLOBAL: GRACHTEN 0x00520878
static MEIffID g_idAMBL = mmioFOURCC('A', 'M', 'B', 'L'); // name guessed

// GLOBAL: GRACHTEN 0x00520874
static MEIffID g_idDIRL = mmioFOURCC('D', 'I', 'R', 'L'); // name guessed

// GLOBAL: GRACHTEN 0x00520870
static MEIffID g_idLENS = mmioFOURCC('L', 'E', 'N', 'S'); // name guessed

// GLOBAL: GRACHTEN 0x0052086c
static MEIffID g_id3DST = mmioFOURCC('3', 'D', 'S', 'T'); // name guessed

// GLOBAL: GRACHTEN 0x00520868
static MEIffID g_idAUST = mmioFOURCC('A', 'U', 'S', 'T'); // name guessed

// GLOBAL: GRACHTEN 0x00520864
static MEIffID g_idAUSS = mmioFOURCC('A', 'U', 'S', 'S'); // name guessed

// GLOBAL: GRACHTEN 0x00520860
static MEIffID g_idPTCL = mmioFOURCC('P', 'T', 'C', 'L'); // name guessed

// GLOBAL: GRACHTEN 0x0052085c
static MEIffID g_idTDBE = mmioFOURCC('T', 'D', 'B', 'E'); // name guessed

// GLOBAL: GRACHTEN 0x00520858
static MEIffID g_idNAME = mmioFOURCC('N', 'A', 'M', 'E'); // name guessed

// GLOBAL: GRACHTEN 0x00520854
static MEIffID g_idLIST = mmioFOURCC('L', 'I', 'S', 'T'); // name guessed

// GLOBAL: GRACHTEN 0x00520850
static MEIffID g_idITEM = mmioFOURCC('I', 'T', 'E', 'M'); // name guessed

// GLOBAL: GRACHTEN 0x0052084c
static MEIffID g_idPROP = mmioFOURCC('P', 'R', 'O', 'P'); // name guessed

// GLOBAL: GRACHTEN 0x00520848
static MEIffID g_idACOL = mmioFOURCC('A', 'C', 'O', 'L'); // name guessed

// GLOBAL: GRACHTEN 0x00520844
static MEIffID g_idDCOL = mmioFOURCC('D', 'C', 'O', 'L'); // name guessed

// GLOBAL: GRACHTEN 0x00520840
static MEIffID g_idSCOL = mmioFOURCC('S', 'C', 'O', 'L'); // name guessed

// GLOBAL: GRACHTEN 0x0052083c
static MEIffID g_idSLVL = mmioFOURCC('S', 'L', 'V', 'L'); // name guessed

// GLOBAL: GRACHTEN 0x00520838
static MEIffID g_idGLOS = mmioFOURCC('G', 'L', 'O', 'S'); // name guessed

// GLOBAL: GRACHTEN 0x00520834
static MEIffID g_idTEX = mmioFOURCC('T', 'E', 'X', ' '); // name guessed; tag reads "TEX "

// GLOBAL: GRACHTEN 0x00520830
static MEIffID g_idTEXA = mmioFOURCC('T', 'E', 'X', 'A'); // name guessed

// GLOBAL: GRACHTEN 0x0052082c
static MEIffID g_idTEXE = mmioFOURCC('T', 'E', 'X', 'E'); // name guessed

// GLOBAL: GRACHTEN 0x00520828
static MEIffID g_idALPH = mmioFOURCC('A', 'L', 'P', 'H'); // name guessed

// GLOBAL: GRACHTEN 0x00520824
static MEIffID g_idZRD = mmioFOURCC('Z', 'R', 'D', ' '); // name guessed; tag reads "ZRD "

// GLOBAL: GRACHTEN 0x00520820
static MEIffID g_idZWR = mmioFOURCC('Z', 'W', 'R', ' '); // name guessed; tag reads "ZWR "

// GLOBAL: GRACHTEN 0x0052081c
static MEIffID g_idSPHR = mmioFOURCC('S', 'P', 'H', 'R'); // name guessed

// GLOBAL: GRACHTEN 0x00520818
static MEIffID g_idSPHT = mmioFOURCC('S', 'P', 'H', 'T'); // name guessed

// GLOBAL: GRACHTEN 0x00520814
static MEIffID g_idDIM = mmioFOURCC('D', 'I', 'M', ' '); // name guessed; tag reads "DIM "

// GLOBAL: GRACHTEN 0x00520810
static MEIffID g_idMASS = mmioFOURCC('M', 'A', 'S', 'S'); // name guessed

// GLOBAL: GRACHTEN 0x0052080c
static MEIffID g_idELAS = mmioFOURCC('E', 'L', 'A', 'S'); // name guessed

// GLOBAL: GRACHTEN 0x00520808
static MEIffID g_idFRIC = mmioFOURCC('F', 'R', 'I', 'C'); // name guessed

// GLOBAL: GRACHTEN 0x00520804
static MEIffID g_idCDMP = mmioFOURCC('C', 'D', 'M', 'P'); // name guessed

// GLOBAL: GRACHTEN 0x00520800
static MEIffID g_idDMP = mmioFOURCC('D', 'M', 'P', ' '); // name guessed; tag reads "DMP "

// GLOBAL: GRACHTEN 0x005207fc
static MEIffID g_idFLAR = mmioFOURCC('F', 'L', 'A', 'R'); // name guessed

// GLOBAL: GRACHTEN 0x005207f8
static MEIffID g_idSPRG = mmioFOURCC('S', 'P', 'R', 'G'); // name guessed

// GLOBAL: GRACHTEN 0x005207f4
static MEIffID g_idDEST = mmioFOURCC('D', 'E', 'S', 'T'); // name guessed

// GLOBAL: GRACHTEN 0x005207f0
static MEIffID g_idEMIS = mmioFOURCC('E', 'M', 'I', 'S'); // name guessed

// GLOBAL: GRACHTEN 0x005207ec
static MEIffID g_idLIFE = mmioFOURCC('L', 'I', 'F', 'E'); // name guessed

// GLOBAL: GRACHTEN 0x005207e8
static MEIffID g_idSPRD = mmioFOURCC('S', 'P', 'R', 'D'); // name guessed

// GLOBAL: GRACHTEN 0x005207e4
static MEIffID g_idSPEE = mmioFOURCC('S', 'P', 'E', 'E'); // name guessed

// GLOBAL: GRACHTEN 0x005207e0
static MEIffID g_idPLAN = mmioFOURCC('P', 'L', 'A', 'N'); // name guessed

// GLOBAL: GRACHTEN 0x005207dc
static MEIffID g_idISPD = mmioFOURCC('I', 'S', 'P', 'D'); // name guessed

// GLOBAL: GRACHTEN 0x005207d8
static MEIffID g_idACCL = mmioFOURCC('A', 'C', 'C', 'L'); // name guessed

// GLOBAL: GRACHTEN 0x005207d4
static MEIffID g_idLINE = mmioFOURCC('L', 'I', 'N', 'E'); // name guessed

// GLOBAL: GRACHTEN 0x005207d0
static MEIffID g_idRSPD = mmioFOURCC('R', 'S', 'P', 'D'); // name guessed

// GLOBAL: GRACHTEN 0x005207cc
static MEIffID g_idSSZE = mmioFOURCC('S', 'S', 'Z', 'E'); // name guessed

// GLOBAL: GRACHTEN 0x005207c8
static MEIffID g_idMSZE = mmioFOURCC('M', 'S', 'Z', 'E'); // name guessed

// GLOBAL: GRACHTEN 0x005207c4
static MEIffID g_idESZE = mmioFOURCC('E', 'S', 'Z', 'E'); // name guessed

// GLOBAL: GRACHTEN 0x005207c0
static MEIffID g_idSCOL2 = mmioFOURCC('S', 'C', 'O', 'L'); // name guessed; second global with tag "SCOL"

// GLOBAL: GRACHTEN 0x005207bc
static MEIffID g_idMCOL = mmioFOURCC('M', 'C', 'O', 'L'); // name guessed

// GLOBAL: GRACHTEN 0x005207b8
static MEIffID g_idECOL = mmioFOURCC('E', 'C', 'O', 'L'); // name guessed

// GLOBAL: GRACHTEN 0x005207b4
static MEIffID g_idANIT = mmioFOURCC('A', 'N', 'I', 'T'); // name guessed

// GLOBAL: GRACHTEN 0x005207b0
static MEIffID g_idANIT2 = mmioFOURCC('A', 'N', 'I', 'T'); // name guessed; second global with tag "ANIT"

// GLOBAL: GRACHTEN 0x005207ac
static MEIffID g_idLGT1 = mmioFOURCC('L', 'G', 'T', '1'); // name guessed

// GLOBAL: GRACHTEN 0x005207a8
static MEIffID g_idLGTA = mmioFOURCC('L', 'G', 'T', 'A'); // name guessed

// GLOBAL: GRACHTEN 0x005207a4
static MEIffID g_idREFL = mmioFOURCC('R', 'E', 'F', 'L'); // name guessed

// GLOBAL: GRACHTEN 0x005207a0
static MEIffID g_idMIPS = mmioFOURCC('M', 'I', 'P', 'S'); // name guessed

// GLOBAL: GRACHTEN 0x0052079c
static MEIffID g_idATES = mmioFOURCC('A', 'T', 'E', 'S'); // name guessed

// GLOBAL: GRACHTEN 0x00520798
static MEIffID g_idATVL = mmioFOURCC('A', 'T', 'V', 'L'); // name guessed

// GLOBAL: GRACHTEN 0x00520794
static MEIffID g_idWIND = mmioFOURCC('W', 'I', 'N', 'D'); // name guessed

// GLOBAL: GRACHTEN 0x00520790
static MEIffID g_idSMOO = mmioFOURCC('S', 'M', 'O', 'O'); // name guessed; tag reads "SMOO"

// GLOBAL: GRACHTEN 0x0052078c
static MEIffID g_idDFOG = mmioFOURCC('D', 'F', 'O', 'G'); // name guessed

// GLOBAL: GRACHTEN 0x00520788
static MEIffID g_idTEXF = mmioFOURCC('T', 'E', 'X', 'F'); // name guessed

// GLOBAL: GRACHTEN 0x00520784
static MEIffID g_idGINF = mmioFOURCC('G', 'I', 'N', 'F'); // name guessed

// GLOBAL: GRACHTEN 0x00520780
static MEIffID g_idGCHR = mmioFOURCC('G', 'C', 'H', 'R'); // name guessed

// GLOBAL: GRACHTEN 0x0052077c
static MEIffID g_idGCLI = mmioFOURCC('G', 'C', 'L', 'I'); // name guessed

// GLOBAL: GRACHTEN 0x00520778
static MEIffID g_idGCUL = mmioFOURCC('G', 'C', 'U', 'L'); // name guessed

// GLOBAL: GRACHTEN 0x00520774
static MEIffID g_idSSEE = mmioFOURCC('S', 'S', 'E', 'E'); // name guessed

// GLOBAL: GRACHTEN 0x00520770
static MEIffID g_idEEGG = mmioFOURCC('E', 'E', 'G', 'G'); // name guessed

// GLOBAL: GRACHTEN 0x0052076c
static MEIffID g_idGCHM = mmioFOURCC('G', 'C', 'H', 'M'); // name guessed

// GLOBAL: GRACHTEN 0x00520768
static MEIffID g_idGCHL = mmioFOURCC('G', 'C', 'H', 'L'); // name guessed

// GLOBAL: GRACHTEN 0x00520764
static MEIffID g_idGTRK = mmioFOURCC('G', 'T', 'R', 'K'); // name guessed

// GLOBAL: GRACHTEN 0x00520760
static MEIffID g_idGTLI = mmioFOURCC('G', 'T', 'L', 'I'); // name guessed

// GLOBAL: GRACHTEN 0x0052075c
static MEIffID g_idLVL = mmioFOURCC('L', 'V', 'L', ' '); // name guessed; tag reads "LVL "

// GLOBAL: GRACHTEN 0x00520758
static MEIffID g_idSECT = mmioFOURCC('S', 'E', 'C', 'T'); // name guessed

// GLOBAL: GRACHTEN 0x00520754
static MEIffID g_idSECD = mmioFOURCC('S', 'E', 'C', 'D'); // name guessed

// GLOBAL: GRACHTEN 0x00520750
static MEIffID g_idCBND = mmioFOURCC('C', 'B', 'N', 'D'); // name guessed

// GLOBAL: GRACHTEN 0x0052074c
static MEIffID g_idBBND = mmioFOURCC('B', 'B', 'N', 'D'); // name guessed

// GLOBAL: GRACHTEN 0x00520748
static MEIffID g_idWTCL = mmioFOURCC('W', 'T', 'C', 'L'); // name guessed

// GLOBAL: GRACHTEN 0x00520744
static MEIffID g_idFLCL = mmioFOURCC('F', 'L', 'C', 'L'); // name guessed

// GLOBAL: GRACHTEN 0x00520740
static MEIffID g_idFAKF = mmioFOURCC('F', 'A', 'K', 'F'); // name guessed

// GLOBAL: GRACHTEN 0x0052073c
static MEIffID g_idBTCL = mmioFOURCC('B', 'T', 'C', 'L'); // name guessed

// GLOBAL: GRACHTEN 0x00520738
static MEIffID g_idWPCL = mmioFOURCC('W', 'P', 'C', 'L'); // name guessed

// GLOBAL: GRACHTEN 0x00520734
static MEIffID g_idSCEN = mmioFOURCC('S', 'C', 'E', 'N'); // name guessed

// GLOBAL: GRACHTEN 0x00520730
static MEIffID g_idSTAG = mmioFOURCC('S', 'T', 'A', 'G'); // name guessed

// GLOBAL: GRACHTEN 0x0052072c
static MEIffID g_idHIGH = mmioFOURCC('H', 'I', 'G', 'H'); // name guessed

// GLOBAL: GRACHTEN 0x00520728
static MEIffID g_idPLYR = mmioFOURCC('P', 'L', 'Y', 'R'); // name guessed

// GLOBAL: GRACHTEN 0x00520724
static MEIffID g_idHELP = mmioFOURCC('H', 'E', 'L', 'P'); // name guessed

// GLOBAL: GRACHTEN 0x00520720
static MEIffID g_idMPOS = mmioFOURCC('M', 'P', 'O', 'S'); // name guessed

// GLOBAL: GRACHTEN 0x0052071c
static MEIffID g_idSTAN = mmioFOURCC('S', 'T', 'A', 'N'); // name guessed

// GLOBAL: GRACHTEN 0x00520718
static MEIffID g_idMPOW = mmioFOURCC('M', 'P', 'O', 'W'); // name guessed

// GLOBAL: GRACHTEN 0x00520714
static MEIffID g_idMAXV = mmioFOURCC('M', 'A', 'X', 'V'); // name guessed

// GLOBAL: GRACHTEN 0x00520710
static MEIffID g_idMSND = mmioFOURCC('M', 'S', 'N', 'D'); // name guessed

// GLOBAL: GRACHTEN 0x0052070c
static MEIffID g_idPELE = mmioFOURCC('P', 'E', 'L', 'E'); // name guessed

// GLOBAL: GRACHTEN 0x00520708
static MEIffID g_idPPNT = mmioFOURCC('P', 'P', 'N', 'T'); // name guessed

// GLOBAL: GRACHTEN 0x00520704
static MEIffID g_idCPLS = mmioFOURCC('C', 'P', 'L', 'S'); // name guessed

// GLOBAL: GRACHTEN 0x00520700
static MEIffID g_idCPLG = mmioFOURCC('C', 'P', 'L', 'G'); // name guessed

// GLOBAL: GRACHTEN 0x005206fc
static MEIffID g_idCPLC = mmioFOURCC('C', 'P', 'L', 'C'); // name guessed

// GLOBAL: GRACHTEN 0x005206f8
static MEIffID g_idSTRT = mmioFOURCC('S', 'T', 'R', 'T'); // name guessed

// GLOBAL: GRACHTEN 0x005206f4
static MEIffID g_idANIM = mmioFOURCC('A', 'N', 'I', 'M'); // name guessed

// GLOBAL: GRACHTEN 0x005206f0
static MEIffID g_idSCFN = mmioFOURCC('S', 'C', 'F', 'N'); // name guessed

// GLOBAL: GRACHTEN 0x005206ec
static MEIffID g_idSTFN = mmioFOURCC('S', 'T', 'F', 'N'); // name guessed

// GLOBAL: GRACHTEN 0x005206e8
static MEIffID g_idGMOB = mmioFOURCC('G', 'M', 'O', 'B'); // name guessed

// GLOBAL: GRACHTEN 0x005206e4
static MEIffID g_idMNOB = mmioFOURCC('M', 'N', 'O', 'B'); // name guessed

// GLOBAL: GRACHTEN 0x005206e0
static MEIffID g_idCHOB = mmioFOURCC('C', 'H', 'O', 'B'); // name guessed

// GLOBAL: GRACHTEN 0x005206dc
static MEIffID g_idLVFN = mmioFOURCC('L', 'V', 'F', 'N'); // name guessed

// GLOBAL: GRACHTEN 0x005206d8
static MEIffID g_idCBFN = mmioFOURCC('C', 'B', 'F', 'N'); // name guessed

// GLOBAL: GRACHTEN 0x005206d4
static MEIffID g_idBBFN = mmioFOURCC('B', 'B', 'F', 'N'); // name guessed

// GLOBAL: GRACHTEN 0x005206d0
static MEIffID g_idWFN = mmioFOURCC('W', 'F', 'N', ' '); // name guessed; tag reads "WFN "

// GLOBAL: GRACHTEN 0x005206cc
static MEIffID g_idBOOK = mmioFOURCC('B', 'O', 'O', 'K'); // name guessed

// GLOBAL: GRACHTEN 0x005206c8
static MEIffID g_idSKY = mmioFOURCC('S', 'K', 'Y', ' '); // name guessed; tag reads "SKY "

// GLOBAL: GRACHTEN 0x005206c4
static MEIffID g_idBTIM = mmioFOURCC('B', 'T', 'I', 'M'); // name guessed

// GLOBAL: GRACHTEN 0x005206c0
static MEIffID g_idLABE = mmioFOURCC('L', 'A', 'B', 'E'); // name guessed

// GLOBAL: GRACHTEN 0x005206bc
static MEIffID g_idTOBE = mmioFOURCC('T', 'O', 'B', 'E'); // name guessed

// GLOBAL: GRACHTEN 0x005206b8
static MEIffID g_idTRHI = mmioFOURCC('T', 'R', 'H', 'I'); // name guessed

// GLOBAL: GRACHTEN 0x005206b4
static MEIffID g_idCHAM = mmioFOURCC('C', 'H', 'A', 'M'); // name guessed

// GLOBAL: GRACHTEN 0x005206b0
static MEIffID g_idBOW = mmioFOURCC('B', 'O', 'W', ' '); // name guessed; tag reads "BOW "

// GLOBAL: GRACHTEN 0x005206ac
static MEIffID g_idSTRN = mmioFOURCC('S', 'T', 'R', 'N'); // name guessed

// GLOBAL: GRACHTEN 0x005206a8
static MEIffID g_idLAPS = mmioFOURCC('L', 'A', 'P', 'S'); // name guessed

// GLOBAL: GRACHTEN 0x005206a4
static MEIffID g_idPKUP = mmioFOURCC('P', 'K', 'U', 'P'); // name guessed

// GLOBAL: GRACHTEN 0x005206a0
static MEIffID g_idWAYP = mmioFOURCC('W', 'A', 'Y', 'P'); // name guessed

// GLOBAL: GRACHTEN 0x0052069c
static MEIffID g_idSTSC = mmioFOURCC('S', 'T', 'S', 'C'); // name guessed

// GLOBAL: GRACHTEN 0x00520698
static MEIffID g_idDIFF = mmioFOURCC('D', 'I', 'F', 'F'); // name guessed

// GLOBAL: GRACHTEN 0x00520694
static MEIffID g_idUJOY = mmioFOURCC('U', 'J', 'O', 'Y'); // name guessed

// GLOBAL: GRACHTEN 0x00520690
static MEIffID g_idAISC = mmioFOURCC('A', 'I', 'S', 'C'); // name guessed

// GLOBAL: GRACHTEN 0x0052068c
static MEIffID g_idDESC = mmioFOURCC('D', 'E', 'S', 'C'); // name guessed

// GLOBAL: GRACHTEN 0x00520688
static MEIffID g_idMAPR = mmioFOURCC('M', 'A', 'P', 'R'); // name guessed

// GLOBAL: GRACHTEN 0x00520684
static MEIffID g_idEHLP = mmioFOURCC('E', 'H', 'L', 'P'); // name guessed

DECOMP_SIZE_ASSERT(CItemListPoint, 0x10)
DECOMP_SIZE_ASSERT(CItemListSourceUnk0x78, 0x10)

// Face along the direction of this start, as in CLevelEditor::PickTransform.
// FUNCTION: GRACHTEN 0x00411080
METransform CItemListPoint::GetTransform() const
{
    METransform result;
    {
        MEVector3 axis(-m_unk0x08.m_y, 0.0f, m_unk0x08.m_x); // name guessed
        result.m_unk0x00[0] = axis.m_x;
        result.m_unk0x00[4] = axis.m_y;
        result.m_unk0x00[8] = axis.m_z;
        result.m_unk0x00[1] = 0.0f;
        result.m_unk0x00[5] = 1.0f;
        result.m_unk0x00[9] = 0.0f;
        axis = MEVector3(-m_unk0x08.m_x, 0.0f, -m_unk0x08.m_y);
        result.m_unk0x00[2] = axis.m_x;
        result.m_unk0x00[6] = axis.m_y;
        result.m_unk0x00[10] = axis.m_z;
    }
    result.SetPosition(MEVector3(m_unk0x00.m_x, 0.0f, m_unk0x00.m_y));
    return result;
}

// Creates an empty stage for the editor: one lap, a lens flare, a white
// ambient light and a white light from straight ahead, and the default fog.
// name guessed
// FUNCTION: GRACHTEN 0x00411130
CItemListSource::CItemListSource()
    : m_unk0x04(1), m_unk0x28(NULL),
      m_lensFlare(new MELensFlareControl(MEVector3(0.0f, 0.0f, 1.0f))),
      m_ambientLight(new MEAmbientLightControl(g_colorWhite, 1.0f, NULL)),
      m_directionalLight(new MEDirectionalLightControl(g_colorWhite, 1.0f, MEVector3(0.0f, 0.0f, 1.0f), NULL)),
      m_fog(1)
{
}

extern MEIffID g_pathIdLINK; // 0x00520680, in iffids/ids_00413480.cpp
void FUN_00408200(float p_progress); // 0x00408200, in grachtenapp.cpp, name guessed
void ReadItemListSource(CGameInfoParams& p_params, CGameInfoFile& p_file, CItemListSource* p_source); // 0x00411d30, below
void ReadPathNodeLink(CGameInfoParams& p_params, CGameInfoFile& p_file, CPathNode** p_out); // 0x00413370, name guessed

// Reads the path graph of the AI boats from the LINK file p_name into
// *p_out, which stays NULL when the file cannot be read. names guessed
inline void ReadPathFile(const char* p_name, CPathNode** p_out)
{
    *p_out = NULL;
    CGameInfoParams params(p_name); // name guessed
    if (params.m_unk0x00) {
        params.SetRange(NULL, 0.1f);
        CGameInfoFile file(params); // name guessed
        if (file.m_unk0x04.m_id != g_pathIdLINK.m_id) {
            MEDebugPrint("ERROR: %s, unexpected chunk %s, expected link.\n", p_name,
                         file.m_unk0x04.GetIdString());
        }
        else {
            ReadPathNodeLink(params, file, p_out);
            file.Close();
        }
    }
}

// Loads the stage p_name (a STAG file) and the path graph of the AI boats
// from path.iff in the same folder, and works out the graph's turns.
// SetListSource (0x00403e10) and 0x00429cd0 make one. names guessed
// FUNCTION: GRACHTEN 0x00411340
CItemListSource::CItemListSource(const char* p_name)
    : m_unk0x00(p_name), m_unk0x04(1), m_unk0x28(NULL), m_fog(1)
{
    {
        CGameInfoParams params(p_name); // name guessed
        if (params.m_unk0x00) {
            params.SetRange(FUN_00408200, 0.1f);
            CGameInfoFile file(params); // name guessed
            if (file.m_unk0x04.m_id != g_idSTAG.m_id) {
                MEDebugPrint("ERROR: %s, unexpected chunk %s, expected %s.\n", p_name,
                             file.m_unk0x04.GetIdString(), g_idSTAG.GetIdString());
            }
            else {
                ReadItemListSource(params, file, this);
                file.Close();
            }
        }
    }

    ReadPathFile(MEGetFolder(p_name) + "\\path.iff", &m_unk0x28);
    if (m_unk0x28) {
        m_unk0x28->UpdateTurns();
    }
}

// MERefPtr's assignments as the exe has them here: the count drops through
// the out-of-line ReleaseCount (0x00404530), and goes up through
// CRefHolder::AddRefHolder (0x00403f20) or inline. names guessed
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

// Takes a control out (slot 0x04) and drops the reference. name guessed
template <class T>
inline void RemoveRef(MERefPtr<T>& p_ref)
{
    if (p_ref) {
        p_ref->VTable0x04();
        ClearRef(p_ref);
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

// Takes everything the stage put in the world out again: the item source
// forgets the stage's controls, the pick-ups, the AI boats and the lights,
// the sky and the lens flare are taken out (slot 0x04) and dropped, the
// waypoints deleted and the path graph freed. names guessed
// 95.93%: the exe inlines the waypoint vector's _Destroy, ours calls it. The
// RemoveRef helper on three of the five references spends the inline budget
// the exe spends here; on two the last vector is inlined, on four Release
// is. Reading .m_ptr instead of the operators lets operator= inline Clear.
// FUNCTION: GRACHTEN 0x00411620
CItemListSource::~CItemListSource()
{
    for (std::vector<MEControl*>::iterator control = m_unk0x64.begin(); control != m_unk0x64.end(); control++) {
        if (g_objectList.m_unk0x00) {
            g_objectList.m_unk0x00->RemoveControl(*control);
        }
    }
    for (std::vector<MERefPtr<MEControl> >::iterator pickup = m_pickups.begin(); pickup != m_pickups.end(); pickup++) {
        if (*pickup) {
            (*pickup)->VTable0x04();
            *pickup = NULL;
        }
    }
    for (std::vector<CWaterArea*>::iterator waypoint = m_waypoints.begin(); waypoint != m_waypoints.end(); waypoint++) {
        delete *waypoint;
    }
    for (std::vector<CItemListSourceUnk0x78>::iterator ai = m_unk0x74.begin(); ai != m_unk0x74.end(); ai++) {
        ai->m_unk0x08->DeleteGraph();
        ai->m_unk0x08 = NULL;
        if (ai->m_unk0x0c) {
            ((CBoatControl*) (MEControl*) ai->m_unk0x0c)->SetController(NULL);
        }
        RemoveRef(ai->m_unk0x0c);
    }
    RemoveRef(m_skyBox);
    RemoveRef(m_lensFlare);
    if (m_ambientLight) {
        m_ambientLight->VTable0x04();
        ClearRef(m_ambientLight);
    }
    if (m_directionalLight) {
        m_directionalLight->VTable0x04();
        ClearRef(m_directionalLight);
    }
    if (m_unk0x28) {
        m_unk0x28->DeleteGraph();
        m_unk0x28 = NULL;
    }
}

// The point on the water as in FUN_0044a1e0. name guessed
static inline MEVector3 WorldPosition(const MEVector2& p_point)
{
    return MEVector3(p_point.m_x, 0.0f, p_point.m_y);
}

// Adds the stage to the world and puts each AI boat at the start of its
// path. The last waypoint marks the finish. Names guessed.
// VC6 shares -1 in ebp between the two exception state stores after reading
// the path and creating the boat. The original stores it directly both times.
// FUNCTION: GRACHTEN 0x004119e0
void CItemListSource::FUN_004119e0()
{
    for (std::vector<MERefPtr<MEControl> >::iterator pickup = m_pickups.begin(); pickup != m_pickups.end(); pickup++) {
        g_world->AddChild(*pickup);
    }
    for (std::vector<CWaterArea*>::iterator waypoint = m_waypoints.begin(); waypoint != m_waypoints.end(); waypoint++) {
        (*waypoint)->CreateBuoys(waypoint == m_waypoints.end() - 1);
    }
    for (std::vector<CItemListSourceUnk0x78>::iterator ai = m_unk0x74.begin(); ai != m_unk0x74.end(); ai++) {
        CRacerAIController* controller = new CRacerAIController; // name guessed
        if (controller) {
            if (!MEFileExists(ai->m_unk0x04)) {
                MEDebugPrint("CStage: cannot find path %s\n", ai->m_unk0x04);
            }
            ReadPathFile(ai->m_unk0x04, &ai->m_unk0x08);
            ai->m_unk0x08->UpdateTurns();
            controller->VTable0x0c(ai->m_unk0x08);
            MEControl* boat = new CBoatControl(ai->m_unk0x00, controller); // name guessed
            MERefPtr<MEControl>& ref = ai->m_unk0x0c; // name guessed
            if (ref.m_ptr != boat) {
                // Clear stays out of line, as in CItemSource::AddEntry.
#pragma inline_depth(0)
                ref.Clear();
#pragma inline_depth()
                ref.m_ptr = boat;
                if (boat) {
                    boat->AddRef();
                }
            }
            if (!ai->m_unk0x0c->m_unk0x18) {
                MEDebugPrint("CStage: unable to add %s\n", (const char*) ai->m_unk0x00);
            }
        }
        g_world->AddChild(ai->m_unk0x0c);
        CBoatControl* control = static_cast<CBoatControl*>(ai->m_unk0x0c.m_ptr); // name guessed
        CRacerAIController* racer = dynamic_cast<CRacerAIController*>(control->m_controller); // name guessed
        if (racer && racer->m_unk0x0c) {
            MEVector3 position = WorldPosition(racer->m_unk0x0c->m_position); // name guessed
            ai->m_unk0x0c->m_matrix.SetPosition(position);
        }
    }
    g_world->AddChild(m_skyBox);
    if (theApp.m_config.GetUnk0x48()) {
        g_world->AddChild(m_lensFlare);
    }
    g_world->AddChild(m_ambientLight);
    g_world->AddChild(m_directionalLight);
    for (pickup = m_pickups.begin(); pickup != m_pickups.end(); pickup++) {
        (*pickup)->VTable0x3c(1);
    }
}

// True when p_control is one of the controls of the vector at 0x64. name guessed
// FUNCTION: GRACHTEN 0x00411d00
bool CItemListSource::FUN_00411d00(MEControl* p_control)
{
    for (std::vector<MEControl*>::iterator p = m_unk0x64.begin(); p != m_unk0x64.end(); p++) {
        if (*p == p_control) {
            return true;
        }
    }
    return false;
}

// Nothing decompiled calls back() of the vector<CString> at 0x2c of
// CItemListSource yet; its only call sits in the stubbed
// CLevelEditor::VTable0x14. Taking the member's address instantiates the
// out-of-line copy the original obj kept (docs/COMPILER.md). Delete this
// holder once that method is decompiled.
static CString& (std::vector<CString>::*const g_listSourceBack)() =
    &std::vector<CString>::back;

// operator[] of the same vector (0x0042bcc0); the level editor and
// 0x0044f360 call it out of line. Taking its address keeps the
// instantiation in the build. name guessed
static CString& (std::vector<CString>::*const g_listSourceIndex)(size_t) =
    &std::vector<CString>::operator[];

void WriteWaterArea(CGameInfoParams& p_params, CWaterArea* p_area);              // 0x00458ad0
void WriteFog(CGameInfoParams& p_params, MEWorldUnk0xb0* p_fog);                 // 0x00478420
void WriteAmbientLight(CGameInfoParams& p_params, MELightControl* p_control);     // 0x004839d0
void WriteDirectionalLight(CGameInfoParams& p_params, MELightControl* p_control); // 0x00483840

// Two floats of a point. name guessed
inline void WriteVector2(CGameInfoParams& p_params, const MEVector2& p_vector)
{
    WriteParamValue(p_params, p_vector.m_x);
    WriteParamValue(p_params, p_vector.m_y);
}

void ReadWaterArea(CGameInfoParams& p_params, CGameInfoFile& p_file, CWaterArea* p_area); // 0x004589d0
void ReadFog(CGameInfoParams& p_params, CGameInfoFile& p_file, MEWorldUnk0xb0* p_fog);     // 0x00478390
void ReadAmbientLight(CGameInfoParams& p_params, CGameInfoFile& p_file, MELightControl* p_control); // 0x00483910
void ReadDirectionalLight(CGameInfoParams& p_params, CGameInfoFile& p_file, MEDirectionalLightControl* p_control); // 0x00483720
extern CString g_unk0x522d48;

// Small helpers of the reader below. The exe has them all inlined; that there
// were some shows in which vector insert the inline budget still reached (see
// docs/COMPILER.md on push_back). names guessed
inline bool IsSameId(const MEIffID& p_a, const MEIffID& p_b)
{
    return p_a.m_id == p_b.m_id;
}

inline void ReadVector2(CGameInfoParams& p_params, MEVector2& p_vector)
{
    ReadParamValue(p_params, &p_vector.m_x);
    ReadParamValue(p_params, &p_vector.m_y);
}

inline void ReadVector3(CGameInfoParams& p_params, MEVector3& p_vector)
{
    ReadParamValue(p_params, &p_vector.m_x);
    ReadParamValue(p_params, &p_vector.m_y);
    ReadParamValue(p_params, &p_vector.m_z);
}

// A file name, in the form the game uses.
inline void ReadPath(CGameInfoParams& p_params, CString& p_path)
{
    ReadParamToken(p_params, p_path);
    p_path = MENormalizeName(p_path);
}

// A reference that is dropped through ReleaseCount. name guessed
class CCountedRef {
public:
    CCountedRef(MEControl* p_control) : m_ref(p_control)
    {
        if (p_control) {
            p_control->AddRef();
        }
    }
    ~CCountedRef()
    {
        if (m_ref) {
            m_ref->ReleaseCount();
            m_ref = NULL;
        }
    }

    MEControl* m_ref; // 0x00
};

// The flare shines from where the directional light comes from.
inline void SetFlareDirection(MELensFlareControl* p_flare, MERefPtr<MELightControl>& p_light)
{
    if (p_flare && p_light) {
        p_flare->m_direction = ((MEDirectionalLightControl*) p_light.m_ptr)->GetDirection();
    }
}

// Reads the stage group (STAG) WriteItemListSource writes: the laps, the start
// points, the waypoints, the pickups, fog, lights, sky and lens flare, the
// placed objects and the AI files. names guessed
// FUNCTION: GRACHTEN 0x00411d30
void ReadItemListSource(CGameInfoParams& p_params, CGameInfoFile& p_file, CItemListSource* p_source) // name guessed
{
    if (p_file.IsGroup() && IsSameId(p_file.m_unk0x04, g_idSTAG)) {
        if (p_file.NextChunk()) {
            do {
                CGameInfoFile chunk(p_params); // name guessed
                if (IsSameId(chunk.m_unk0x04, g_idSTRT)) {
                    CItemListPoint point; // name guessed
                    ReadVector2(p_params, point.m_unk0x00);
                    ReadVector2(p_params, point.m_unk0x08);
                    p_source->m_unk0x08.push_back(point);
                }
                else if (IsSameId(chunk.m_unk0x04, g_idLAPS)) {
                    ReadParamLong(p_params, &p_source->m_unk0x04);
                }
                else if (IsSameId(chunk.m_unk0x04, g_idWPCL) || IsSameId(chunk.m_unk0x04, g_idWAYP)) {
                    CWaterArea* waypoint = new CWaterArea; // name guessed
                    ReadWaterArea(p_params, chunk, waypoint);
                    p_source->m_waypoints.push_back(waypoint);
                }
                else if (IsSameId(chunk.m_unk0x04, g_idPKUP)) {
                    long type; // name guessed
                    MEVector3 position(0.0f, 0.0f, 0.0f); // name guessed
                    ReadParamLong(p_params, &type);
                    ReadVector3(p_params, position);
                    CCountedRef pickup = new CPickUpControl(METransform(position), type); // name guessed
                    p_source->m_pickups.push_back((MERefPtr<MEControl>&) pickup);
                }
                else if (IsSameId(chunk.m_unk0x04, g_idFOG)) {
                    ReadFog(p_params, chunk, &p_source->m_fog);
                }
                else if (IsSameId(chunk.m_unk0x04, g_idAMBL)) {
                    MERefPtr<MELightControl>& ambient = p_source->m_ambientLight; // name guessed
                    if (ambient) {
                        ambient->VTable0x04();
                        ClearRef(ambient);
                    }
                    AssignRef(ambient, (MELightControl*) new MEAmbientLightControl(g_colorWhite, 1.0f, NULL));
                    ReadAmbientLight(p_params, chunk, p_source->m_ambientLight);
                }
                else if (IsSameId(chunk.m_unk0x04, g_idDIRL)) {
                    if (p_source->m_directionalLight) {
                        p_source->m_directionalLight->VTable0x04();
                        ClearRef(p_source->m_directionalLight);
                    }
                    AssignRef(p_source->m_directionalLight, (MELightControl*) new MEDirectionalLightControl(
                        g_colorWhite, 1.0f, MEVector3(0.0f, 0.0f, 1.0f), NULL));
                    ReadDirectionalLight(p_params, chunk, (MEDirectionalLightControl*) p_source->m_directionalLight.m_ptr);
                }
                else if (IsSameId(chunk.m_unk0x04, g_idSKY)) {
                    MERefPtr<MEControl>& sky = p_source->m_skyBox; // name guessed
                    if (sky) {
                        sky->VTable0x04();
                        ClearRef(sky);
                    }
                    ReadPath(p_params, p_source->m_sky);
                    g_unk0x522d48 = (const char*) MEGetFolder(p_source->m_sky);
                    AssignRefInline(sky, (MEControl*) new MESkyBoxControl(MEGetFileName(p_source->m_sky), false));
                }
                else if (IsSameId(chunk.m_unk0x04, g_idLENS)) {
                    MERefPtr<MELensFlareControl>& flare = p_source->m_lensFlare; // name guessed
                    if (flare) {
                        flare->VTable0x04();
                        DropRef(flare);
                    }
                    AssignRefInline(flare, (MELensFlareControl*) new MELensFlareControl(MEVector3(0.0f, 0.0f, 1.0f)));
                    ReadLensFlare(p_params, chunk, p_source->m_lensFlare);
                }
                else if (IsSameId(chunk.m_unk0x04, g_idSTSC)) {
                    CItemSourceEntry entry; // name guessed
                    ReadItemSourceEntry(p_params, &entry);
                    if ((int) entry.m_unk0x3c <= (int) theApp.m_config.GetUnk0x4c() && g_objectList.m_unk0x00) {
                        p_source->m_unk0x64.push_back(g_objectList.m_unk0x00->AddEntry(entry)->m_unk0x40);
                    }
                }
                else if (IsSameId(chunk.m_unk0x04, g_idAISC)) {
                    CItemListSourceUnk0x78 files; // name guessed
                    ReadPath(p_params, files.m_unk0x00);
                    ReadPath(p_params, files.m_unk0x04);
                    files.m_unk0x08 = NULL;
                    if (files.m_unk0x0c) {
                        files.m_unk0x0c->ReleaseCount();
                        files.m_unk0x0c.m_ptr = NULL;
                    }
                    p_source->m_unk0x74.push_back(files);
                }
                chunk.Close();
            } while (p_file.NextChunk());
        }
        SetFlareDirection(p_source->m_lensFlare, p_source->m_directionalLight);
    }
    p_file.Close();
}

// The compiler's destructor of one element: the vector's out-of-line
// destructor (0x00412ab0) calls it once per element, and the item source's
// destructor (0x00411620) calls the element's scalar deleting destructor
// (0x00413350), which calls this. It is written out of line so that the
// holders at the end of this file do not make the build emit a copy of their
// own under `#pragma inline_depth(0)`. names guessed
// FUNCTION: GRACHTEN 0x00412680
CItemListSourceUnk0x78::~CItemListSourceUnk0x78()
{
}

// Saves the stage as a STAG group: the laps, the start points, the
// waypoints, the pickups, fog, lights and sky, the lens flare, the placed
// objects the item source knows and the AI files. names guessed
// 96.81%: the original keeps a pointer to the second point of a start, as
// WriteVector2 does for the first, but calling that for both turns every
// register after the loop around (81.71%). The other three lines are register
// choices.
// FUNCTION: GRACHTEN 0x00412700
void WriteItemListSource(CGameInfoParams& p_params, CItemListSource* p_source) // name guessed
{
    CGameInfoChunk group(p_params, g_idSTAG, true); // name guessed
    CGameInfoChunk laps(p_params, g_idLAPS, false); // name guessed
    WriteParamLong(p_params, p_source->m_unk0x04);
    laps.End();
    for (int i = 0; i < p_source->m_unk0x08.size(); i++) {
        CGameInfoChunk chunk(p_params, g_idSTRT, false); // name guessed
        WriteVector2(p_params, p_source->m_unk0x08[i].m_unk0x00);
        WriteParamValue(p_params, p_source->m_unk0x08[i].m_unk0x08.m_x);
        WriteParamValue(p_params, p_source->m_unk0x08[i].m_unk0x08.m_y);
        chunk.End();
    }
    for (std::vector<CWaterArea*>::iterator waypoint = p_source->m_waypoints.begin(); waypoint != p_source->m_waypoints.end(); waypoint++) {
        WriteWaterArea(p_params, *waypoint);
    }
    for (std::vector<CPickUpControl*>::iterator pickup = ((std::vector<CPickUpControl*>&) p_source->m_pickups).begin(); pickup != ((std::vector<CPickUpControl*>&) p_source->m_pickups).end(); pickup++) {
        CGameInfoChunk chunk(p_params, g_idPKUP, false); // name guessed
        WriteParamLong(p_params, (*pickup)->m_type);
        MEVector3 position((*pickup)->m_matrix.m_unk0x00[3], (*pickup)->m_matrix.m_unk0x00[7], (*pickup)->m_matrix.m_unk0x00[11]); // name guessed
        WriteParamValue(p_params, position.m_x);
        WriteParamValue(p_params, position.m_y);
        WriteParamValue(p_params, position.m_z);
        chunk.End();
    }
    WriteFog(p_params, &p_source->m_fog);
    if (p_source->m_ambientLight) {
        WriteAmbientLight(p_params, p_source->m_ambientLight);
    }
    if (p_source->m_directionalLight) {
        WriteDirectionalLight(p_params, p_source->m_directionalLight);
    }
    CGameInfoChunk sky(p_params, g_idSKY, false); // name guessed
    CString file = p_source->m_sky; // name guessed
    MakeRelativePath(file, GetModulePath());
    WriteParamString(p_params, file);
    sky.End();
    if (p_source->m_lensFlare) {
        WriteLensFlare(p_params, p_source->m_lensFlare);
    }
    for (std::vector<MEControl*>::iterator control = p_source->m_unk0x64.begin(); control != p_source->m_unk0x64.end(); control++) {
        CItemSourceEntry* entry = g_objectList.m_unk0x00->FindControl(*control); // name guessed
        if (entry) {
            CGameInfoChunk chunk(p_params, g_idSTSC, false); // name guessed
            WriteItemSourceEntry(p_params, entry);
            chunk.End();
        }
    }
    for (std::vector<CItemListSourceUnk0x78>::iterator ai = p_source->m_unk0x74.begin(); ai != p_source->m_unk0x74.end(); ai++) {
        CGameInfoChunk chunk(p_params, g_idAISC, false); // name guessed
        CString path = ai->m_unk0x00; // name guessed
        MakeRelativePath(path, GetModulePath());
        WriteParamString(p_params, path);
        path = ai->m_unk0x04;
        MakeRelativePath(path, GetModulePath());
        WriteParamString(p_params, path);
        chunk.End();
    }
    group.End();
}

// The exe keeps the AI list's out-of-line destructor (0x00412ab0), though
// nothing calls it. This unused function makes the build emit it. name guessed
#pragma inline_depth(0)
void FUN_ai_list_dtor_holder(std::vector<CItemListSourceUnk0x78>* p_list) // name guessed
{
    p_list->~vector();
}

// The exe also keeps the elements' scalar deleting destructor (0x00413350):
// the item source's destructor (0x00411620) calls it with 0 for every element
// of the list. This unused destructor call keeps the copy in the build; remove
// it once that destructor is decompiled. name guessed
void FUN_ai_list_entry_holder(CItemListSourceUnk0x78* p_entry) // name guessed
{
    p_entry->~CItemListSourceUnk0x78();
}
#pragma inline_depth()

// An engine loader (0x00485580) also adds to a list of control references; the
// exe keeps push_back (0x0042bce0) and the helpers they call out of line. name guessed
#pragma inline_depth(0)
void FUN_control_list_holder(std::vector<MERefPtr<MEControl> >& p_list, const MERefPtr<MEControl>& p_control) // name guessed
{
    p_list.push_back(p_control);
}
#pragma inline_depth()
