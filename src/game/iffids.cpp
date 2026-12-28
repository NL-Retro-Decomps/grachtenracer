/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
#include "gameinfo.h"
#include "appfile.h"
#include "grachtenapp.h"
#include "highscoresort.h"

#include <mmsystem.h>
#pragma hdrstop

// The game code compiled the same list of chunk IDs a third time; these
// globals sit at 0x00520244 down to 0x0052002c. Which .cpp the original
// copy lived in is unknown (this file name and every g_id name are guesses).
// The high-score writers at 0x0040c3e0 and 0x0040c8e0 use these copies, so
// they are written below.
// They are `static` because other files already use these names; that is
// our choice, not something the exe shows.


// GLOBAL: GRACHTEN 0x00520244
static MEIffID g_idMDL = mmioFOURCC('M', 'D', 'L', ' '); // name guessed

// GLOBAL: GRACHTEN 0x00520240
static MEIffID g_idSMDL = mmioFOURCC('S', 'M', 'D', 'L'); // name guessed

// GLOBAL: GRACHTEN 0x0052023c
static MEIffID g_idMESH = mmioFOURCC('M', 'E', 'S', 'H'); // name guessed

// GLOBAL: GRACHTEN 0x00520238
static MEIffID g_idMATR = mmioFOURCC('M', 'A', 'T', 'R'); // name guessed

// GLOBAL: GRACHTEN 0x00520234
static MEIffID g_idVTXB = mmioFOURCC('V', 'T', 'X', 'B'); // name guessed

// GLOBAL: GRACHTEN 0x00520230
static MEIffID g_idVTIB = mmioFOURCC('V', 'T', 'I', 'B'); // name guessed

// GLOBAL: GRACHTEN 0x0052022c
static MEIffID g_idSPLN = mmioFOURCC('S', 'P', 'L', 'N'); // name guessed

// GLOBAL: GRACHTEN 0x00520228
static MEIffID g_idPHYS = mmioFOURCC('P', 'H', 'Y', 'S'); // name guessed

// GLOBAL: GRACHTEN 0x00520224
static MEIffID g_idFOG = mmioFOURCC('F', 'O', 'G', ' '); // name guessed

// GLOBAL: GRACHTEN 0x00520220
static MEIffID g_idAMBL = mmioFOURCC('A', 'M', 'B', 'L'); // name guessed

// GLOBAL: GRACHTEN 0x0052021c
static MEIffID g_idDIRL = mmioFOURCC('D', 'I', 'R', 'L'); // name guessed

// GLOBAL: GRACHTEN 0x00520218
static MEIffID g_idLENS = mmioFOURCC('L', 'E', 'N', 'S'); // name guessed

// GLOBAL: GRACHTEN 0x00520214
static MEIffID g_id3DST = mmioFOURCC('3', 'D', 'S', 'T'); // name guessed

// GLOBAL: GRACHTEN 0x00520210
static MEIffID g_idAUST = mmioFOURCC('A', 'U', 'S', 'T'); // name guessed

// GLOBAL: GRACHTEN 0x0052020c
static MEIffID g_idAUSS = mmioFOURCC('A', 'U', 'S', 'S'); // name guessed

// GLOBAL: GRACHTEN 0x00520208
static MEIffID g_idPTCL = mmioFOURCC('P', 'T', 'C', 'L'); // name guessed

// GLOBAL: GRACHTEN 0x00520204
static MEIffID g_idTDBE = mmioFOURCC('T', 'D', 'B', 'E'); // name guessed

// GLOBAL: GRACHTEN 0x00520200
static MEIffID g_idNAME = mmioFOURCC('N', 'A', 'M', 'E'); // name guessed

// GLOBAL: GRACHTEN 0x005201fc
static MEIffID g_idLIST = mmioFOURCC('L', 'I', 'S', 'T'); // name guessed

// GLOBAL: GRACHTEN 0x005201f8
static MEIffID g_idITEM = mmioFOURCC('I', 'T', 'E', 'M'); // name guessed

// GLOBAL: GRACHTEN 0x005201f4
static MEIffID g_idPROP = mmioFOURCC('P', 'R', 'O', 'P'); // name guessed

// GLOBAL: GRACHTEN 0x005201f0
static MEIffID g_idACOL = mmioFOURCC('A', 'C', 'O', 'L'); // name guessed

// GLOBAL: GRACHTEN 0x005201ec
static MEIffID g_idDCOL = mmioFOURCC('D', 'C', 'O', 'L'); // name guessed

// GLOBAL: GRACHTEN 0x005201e8
static MEIffID g_idSCOL = mmioFOURCC('S', 'C', 'O', 'L'); // name guessed

// GLOBAL: GRACHTEN 0x005201e4
static MEIffID g_idSLVL = mmioFOURCC('S', 'L', 'V', 'L'); // name guessed

// GLOBAL: GRACHTEN 0x005201e0
static MEIffID g_idGLOS = mmioFOURCC('G', 'L', 'O', 'S'); // name guessed

// GLOBAL: GRACHTEN 0x005201dc
static MEIffID g_idTEX = mmioFOURCC('T', 'E', 'X', ' '); // name guessed

// GLOBAL: GRACHTEN 0x005201d8
static MEIffID g_idTEXA = mmioFOURCC('T', 'E', 'X', 'A'); // name guessed

// GLOBAL: GRACHTEN 0x005201d4
static MEIffID g_idTEXE = mmioFOURCC('T', 'E', 'X', 'E'); // name guessed

// GLOBAL: GRACHTEN 0x005201d0
static MEIffID g_idALPH = mmioFOURCC('A', 'L', 'P', 'H'); // name guessed

// GLOBAL: GRACHTEN 0x005201cc
static MEIffID g_idZRD = mmioFOURCC('Z', 'R', 'D', ' '); // name guessed

// GLOBAL: GRACHTEN 0x005201c8
static MEIffID g_idZWR = mmioFOURCC('Z', 'W', 'R', ' '); // name guessed

// GLOBAL: GRACHTEN 0x005201c4
static MEIffID g_idSPHR = mmioFOURCC('S', 'P', 'H', 'R'); // name guessed

// GLOBAL: GRACHTEN 0x005201c0
static MEIffID g_idSPHT = mmioFOURCC('S', 'P', 'H', 'T'); // name guessed

// GLOBAL: GRACHTEN 0x005201bc
static MEIffID g_idDIM = mmioFOURCC('D', 'I', 'M', ' '); // name guessed

// GLOBAL: GRACHTEN 0x005201b8
static MEIffID g_idMASS = mmioFOURCC('M', 'A', 'S', 'S'); // name guessed

// GLOBAL: GRACHTEN 0x005201b4
static MEIffID g_idELAS = mmioFOURCC('E', 'L', 'A', 'S'); // name guessed

// GLOBAL: GRACHTEN 0x005201b0
static MEIffID g_idFRIC = mmioFOURCC('F', 'R', 'I', 'C'); // name guessed

// GLOBAL: GRACHTEN 0x005201ac
static MEIffID g_idCDMP = mmioFOURCC('C', 'D', 'M', 'P'); // name guessed

// GLOBAL: GRACHTEN 0x005201a8
static MEIffID g_idDMP = mmioFOURCC('D', 'M', 'P', ' '); // name guessed

// GLOBAL: GRACHTEN 0x005201a4
static MEIffID g_idFLAR = mmioFOURCC('F', 'L', 'A', 'R'); // name guessed

// GLOBAL: GRACHTEN 0x005201a0
static MEIffID g_idSPRG = mmioFOURCC('S', 'P', 'R', 'G'); // name guessed

// GLOBAL: GRACHTEN 0x0052019c
static MEIffID g_idDEST = mmioFOURCC('D', 'E', 'S', 'T'); // name guessed

// GLOBAL: GRACHTEN 0x00520198
static MEIffID g_idEMIS = mmioFOURCC('E', 'M', 'I', 'S'); // name guessed

// GLOBAL: GRACHTEN 0x00520194
static MEIffID g_idLIFE = mmioFOURCC('L', 'I', 'F', 'E'); // name guessed

// GLOBAL: GRACHTEN 0x00520190
static MEIffID g_idSPRD = mmioFOURCC('S', 'P', 'R', 'D'); // name guessed

// GLOBAL: GRACHTEN 0x0052018c
static MEIffID g_idSPEE = mmioFOURCC('S', 'P', 'E', 'E'); // name guessed

// GLOBAL: GRACHTEN 0x00520188
static MEIffID g_idPLAN = mmioFOURCC('P', 'L', 'A', 'N'); // name guessed

// GLOBAL: GRACHTEN 0x00520184
static MEIffID g_idISPD = mmioFOURCC('I', 'S', 'P', 'D'); // name guessed

// GLOBAL: GRACHTEN 0x00520180
static MEIffID g_idACCL = mmioFOURCC('A', 'C', 'C', 'L'); // name guessed

// GLOBAL: GRACHTEN 0x0052017c
static MEIffID g_idLINE = mmioFOURCC('L', 'I', 'N', 'E'); // name guessed

// GLOBAL: GRACHTEN 0x00520178
static MEIffID g_idRSPD = mmioFOURCC('R', 'S', 'P', 'D'); // name guessed

// GLOBAL: GRACHTEN 0x00520174
static MEIffID g_idSSZE = mmioFOURCC('S', 'S', 'Z', 'E'); // name guessed

// GLOBAL: GRACHTEN 0x00520170
static MEIffID g_idMSZE = mmioFOURCC('M', 'S', 'Z', 'E'); // name guessed

// GLOBAL: GRACHTEN 0x0052016c
static MEIffID g_idESZE = mmioFOURCC('E', 'S', 'Z', 'E'); // name guessed

// GLOBAL: GRACHTEN 0x00520168
static MEIffID g_idSCOL2 = mmioFOURCC('S', 'C', 'O', 'L'); // name guessed; 2nd global with tag "SCOL"

// GLOBAL: GRACHTEN 0x00520164
static MEIffID g_idMCOL = mmioFOURCC('M', 'C', 'O', 'L'); // name guessed

// GLOBAL: GRACHTEN 0x00520160
static MEIffID g_idECOL = mmioFOURCC('E', 'C', 'O', 'L'); // name guessed

// GLOBAL: GRACHTEN 0x0052015c
static MEIffID g_idANIT = mmioFOURCC('A', 'N', 'I', 'T'); // name guessed

// GLOBAL: GRACHTEN 0x00520158
static MEIffID g_idANIT2 = mmioFOURCC('A', 'N', 'I', 'T'); // name guessed; 2nd global with tag "ANIT"

// GLOBAL: GRACHTEN 0x00520154
static MEIffID g_idLGT1 = mmioFOURCC('L', 'G', 'T', '1'); // name guessed

// GLOBAL: GRACHTEN 0x00520150
static MEIffID g_idLGTA = mmioFOURCC('L', 'G', 'T', 'A'); // name guessed

// GLOBAL: GRACHTEN 0x0052014c
static MEIffID g_idREFL = mmioFOURCC('R', 'E', 'F', 'L'); // name guessed

// GLOBAL: GRACHTEN 0x00520148
static MEIffID g_idMIPS = mmioFOURCC('M', 'I', 'P', 'S'); // name guessed

// GLOBAL: GRACHTEN 0x00520144
static MEIffID g_idATES = mmioFOURCC('A', 'T', 'E', 'S'); // name guessed

// GLOBAL: GRACHTEN 0x00520140
static MEIffID g_idATVL = mmioFOURCC('A', 'T', 'V', 'L'); // name guessed

// GLOBAL: GRACHTEN 0x0052013c
static MEIffID g_idWIND = mmioFOURCC('W', 'I', 'N', 'D'); // name guessed

// GLOBAL: GRACHTEN 0x00520138
static MEIffID g_idSMOO = mmioFOURCC('S', 'M', 'O', 'O'); // name guessed

// GLOBAL: GRACHTEN 0x00520134
static MEIffID g_idDFOG = mmioFOURCC('D', 'F', 'O', 'G'); // name guessed

// GLOBAL: GRACHTEN 0x00520130
static MEIffID g_idTEXF = mmioFOURCC('T', 'E', 'X', 'F'); // name guessed

// GLOBAL: GRACHTEN 0x0052012c
static MEIffID g_idGINF = mmioFOURCC('G', 'I', 'N', 'F'); // name guessed

// GLOBAL: GRACHTEN 0x00520128
static MEIffID g_idGCHR = mmioFOURCC('G', 'C', 'H', 'R'); // name guessed

// GLOBAL: GRACHTEN 0x00520124
static MEIffID g_idGCLI = mmioFOURCC('G', 'C', 'L', 'I'); // name guessed

// GLOBAL: GRACHTEN 0x00520120
static MEIffID g_idGCUL = mmioFOURCC('G', 'C', 'U', 'L'); // name guessed

// GLOBAL: GRACHTEN 0x0052011c
static MEIffID g_idSSEE = mmioFOURCC('S', 'S', 'E', 'E'); // name guessed

// GLOBAL: GRACHTEN 0x00520118
static MEIffID g_idEEGG = mmioFOURCC('E', 'E', 'G', 'G'); // name guessed

// GLOBAL: GRACHTEN 0x00520114
static MEIffID g_idGCHM = mmioFOURCC('G', 'C', 'H', 'M'); // name guessed

// GLOBAL: GRACHTEN 0x00520110
static MEIffID g_idGCHL = mmioFOURCC('G', 'C', 'H', 'L'); // name guessed

// GLOBAL: GRACHTEN 0x0052010c
static MEIffID g_idGTRK = mmioFOURCC('G', 'T', 'R', 'K'); // name guessed

// GLOBAL: GRACHTEN 0x00520108
static MEIffID g_idGTLI = mmioFOURCC('G', 'T', 'L', 'I'); // name guessed

// GLOBAL: GRACHTEN 0x00520104
static MEIffID g_idLVL = mmioFOURCC('L', 'V', 'L', ' '); // name guessed

// GLOBAL: GRACHTEN 0x00520100
static MEIffID g_idSECT = mmioFOURCC('S', 'E', 'C', 'T'); // name guessed

// GLOBAL: GRACHTEN 0x005200fc
static MEIffID g_idSECD = mmioFOURCC('S', 'E', 'C', 'D'); // name guessed

// GLOBAL: GRACHTEN 0x005200f8
static MEIffID g_idCBND = mmioFOURCC('C', 'B', 'N', 'D'); // name guessed

// GLOBAL: GRACHTEN 0x005200f4
static MEIffID g_idBBND = mmioFOURCC('B', 'B', 'N', 'D'); // name guessed

// GLOBAL: GRACHTEN 0x005200f0
static MEIffID g_idWTCL = mmioFOURCC('W', 'T', 'C', 'L'); // name guessed

// GLOBAL: GRACHTEN 0x005200ec
static MEIffID g_idFLCL = mmioFOURCC('F', 'L', 'C', 'L'); // name guessed

// GLOBAL: GRACHTEN 0x005200e8
static MEIffID g_idFAKF = mmioFOURCC('F', 'A', 'K', 'F'); // name guessed

// GLOBAL: GRACHTEN 0x005200e4
static MEIffID g_idBTCL = mmioFOURCC('B', 'T', 'C', 'L'); // name guessed

// GLOBAL: GRACHTEN 0x005200e0
static MEIffID g_idWPCL = mmioFOURCC('W', 'P', 'C', 'L'); // name guessed

// GLOBAL: GRACHTEN 0x005200dc
static MEIffID g_idSCEN = mmioFOURCC('S', 'C', 'E', 'N'); // name guessed

// GLOBAL: GRACHTEN 0x005200d8
static MEIffID g_idSTAG = mmioFOURCC('S', 'T', 'A', 'G'); // name guessed

// GLOBAL: GRACHTEN 0x005200d4
static MEIffID g_idHIGH = mmioFOURCC('H', 'I', 'G', 'H'); // name guessed

// GLOBAL: GRACHTEN 0x005200d0
static MEIffID g_idPLYR = mmioFOURCC('P', 'L', 'Y', 'R'); // name guessed

// GLOBAL: GRACHTEN 0x005200cc
static MEIffID g_idHELP = mmioFOURCC('H', 'E', 'L', 'P'); // name guessed

// GLOBAL: GRACHTEN 0x005200c8
static MEIffID g_idMPOS = mmioFOURCC('M', 'P', 'O', 'S'); // name guessed

// GLOBAL: GRACHTEN 0x005200c4
static MEIffID g_idSTAN = mmioFOURCC('S', 'T', 'A', 'N'); // name guessed

// GLOBAL: GRACHTEN 0x005200c0
static MEIffID g_idMPOW = mmioFOURCC('M', 'P', 'O', 'W'); // name guessed

// GLOBAL: GRACHTEN 0x005200bc
static MEIffID g_idMAXV = mmioFOURCC('M', 'A', 'X', 'V'); // name guessed

// GLOBAL: GRACHTEN 0x005200b8
static MEIffID g_idMSND = mmioFOURCC('M', 'S', 'N', 'D'); // name guessed

// GLOBAL: GRACHTEN 0x005200b4
static MEIffID g_idPELE = mmioFOURCC('P', 'E', 'L', 'E'); // name guessed

// GLOBAL: GRACHTEN 0x005200b0
static MEIffID g_idPPNT = mmioFOURCC('P', 'P', 'N', 'T'); // name guessed

// GLOBAL: GRACHTEN 0x005200ac
static MEIffID g_idCPLS = mmioFOURCC('C', 'P', 'L', 'S'); // name guessed

// GLOBAL: GRACHTEN 0x005200a8
static MEIffID g_idCPLG = mmioFOURCC('C', 'P', 'L', 'G'); // name guessed

// GLOBAL: GRACHTEN 0x005200a4
static MEIffID g_idCPLC = mmioFOURCC('C', 'P', 'L', 'C'); // name guessed

// GLOBAL: GRACHTEN 0x005200a0
static MEIffID g_idSTRT = mmioFOURCC('S', 'T', 'R', 'T'); // name guessed

// GLOBAL: GRACHTEN 0x0052009c
static MEIffID g_idANIM = mmioFOURCC('A', 'N', 'I', 'M'); // name guessed

// GLOBAL: GRACHTEN 0x00520098
static MEIffID g_idSCFN = mmioFOURCC('S', 'C', 'F', 'N'); // name guessed

// GLOBAL: GRACHTEN 0x00520094
static MEIffID g_idSTFN = mmioFOURCC('S', 'T', 'F', 'N'); // name guessed

// GLOBAL: GRACHTEN 0x00520090
static MEIffID g_idGMOB = mmioFOURCC('G', 'M', 'O', 'B'); // name guessed

// GLOBAL: GRACHTEN 0x0052008c
static MEIffID g_idMNOB = mmioFOURCC('M', 'N', 'O', 'B'); // name guessed

// GLOBAL: GRACHTEN 0x00520088
static MEIffID g_idCHOB = mmioFOURCC('C', 'H', 'O', 'B'); // name guessed

// GLOBAL: GRACHTEN 0x00520084
static MEIffID g_idLVFN = mmioFOURCC('L', 'V', 'F', 'N'); // name guessed

// GLOBAL: GRACHTEN 0x00520080
static MEIffID g_idCBFN = mmioFOURCC('C', 'B', 'F', 'N'); // name guessed

// GLOBAL: GRACHTEN 0x0052007c
static MEIffID g_idBBFN = mmioFOURCC('B', 'B', 'F', 'N'); // name guessed

// GLOBAL: GRACHTEN 0x00520078
static MEIffID g_idWFN = mmioFOURCC('W', 'F', 'N', ' '); // name guessed; tag reads "WFN "

// GLOBAL: GRACHTEN 0x00520074
static MEIffID g_idBOOK = mmioFOURCC('B', 'O', 'O', 'K'); // name guessed

// GLOBAL: GRACHTEN 0x00520070
static MEIffID g_idSKY = mmioFOURCC('S', 'K', 'Y', ' '); // name guessed; tag reads "SKY "

// GLOBAL: GRACHTEN 0x0052006c
static MEIffID g_idBTIM = mmioFOURCC('B', 'T', 'I', 'M'); // name guessed

// GLOBAL: GRACHTEN 0x00520068
static MEIffID g_idLABE = mmioFOURCC('L', 'A', 'B', 'E'); // name guessed

// GLOBAL: GRACHTEN 0x00520064
static MEIffID g_idTOBE = mmioFOURCC('T', 'O', 'B', 'E'); // name guessed

// GLOBAL: GRACHTEN 0x00520060
static MEIffID g_idTRHI = mmioFOURCC('T', 'R', 'H', 'I'); // name guessed

// GLOBAL: GRACHTEN 0x0052005c
static MEIffID g_idCHAM = mmioFOURCC('C', 'H', 'A', 'M'); // name guessed

// GLOBAL: GRACHTEN 0x00520058
static MEIffID g_idBOW = mmioFOURCC('B', 'O', 'W', ' '); // name guessed; tag reads "BOW "

// GLOBAL: GRACHTEN 0x00520054
static MEIffID g_idSTRN = mmioFOURCC('S', 'T', 'R', 'N'); // name guessed

// GLOBAL: GRACHTEN 0x00520050
static MEIffID g_idLAPS = mmioFOURCC('L', 'A', 'P', 'S'); // name guessed

// GLOBAL: GRACHTEN 0x0052004c
static MEIffID g_idPKUP = mmioFOURCC('P', 'K', 'U', 'P'); // name guessed

// GLOBAL: GRACHTEN 0x00520048
static MEIffID g_idWAYP = mmioFOURCC('W', 'A', 'Y', 'P'); // name guessed

// GLOBAL: GRACHTEN 0x00520044
static MEIffID g_idSTSC = mmioFOURCC('S', 'T', 'S', 'C'); // name guessed

// GLOBAL: GRACHTEN 0x00520040
static MEIffID g_idDIFF = mmioFOURCC('D', 'I', 'F', 'F'); // name guessed

// GLOBAL: GRACHTEN 0x0052003c
static MEIffID g_idUJOY = mmioFOURCC('U', 'J', 'O', 'Y'); // name guessed

// GLOBAL: GRACHTEN 0x00520038
static MEIffID g_idAISC = mmioFOURCC('A', 'I', 'S', 'C'); // name guessed

// GLOBAL: GRACHTEN 0x00520034
static MEIffID g_idDESC = mmioFOURCC('D', 'E', 'S', 'C'); // name guessed

// GLOBAL: GRACHTEN 0x00520030
static MEIffID g_idMAPR = mmioFOURCC('M', 'A', 'P', 'R'); // name guessed

// GLOBAL: GRACHTEN 0x0052002c
static MEIffID g_idEHLP = mmioFOURCC('E', 'H', 'L', 'P'); // name guessed

void WriteTrackHighScores(MEIFFOStream& p_writer, CTrackHighScores* p_track); // 0x0040c8e0, name guessed

void ReadTrackHighScores(MEIFFReader& p_reader, MEIFFReadChunk& p_chunk, CTrackHighScores* p_track); // 0x0040c580, name guessed

// Reads the high-score file that WriteHighScores writes: a HIGH group with one
// TRHI chunk per track, each read into a new list that is appended to
// p_list. names guessed
// push_back's call to vector<void*>::_Destroy (a bare `ret 8`) goes to the
// exe's folded copy 0x0040ca20 (see MEMaterial::ReadImage).
// FUNCTION: GRACHTEN 0x0040c1b0
void ReadHighScores(MEIFFReader& p_reader, MEIFFReadChunk& p_chunk, CHighScores* p_list) // name guessed
{
    if (p_chunk.m_isGroup && p_chunk.m_id.m_id == g_idHIGH.m_id) {
        p_list->m_unk0x10 = true;
        if (p_chunk.NextChunk()) {
            do {
                MEIFFReadChunk chunk(p_reader);
                if (chunk.m_id.m_id == g_idTRHI.m_id) {
                    void* track = new CTrackHighScores; // name guessed
                    ReadTrackHighScores(p_reader, chunk, (CTrackHighScores*) track);
                    p_list->m_items.push_back(track);
                }
            } while (p_chunk.NextChunk());
        }
    }
    p_chunk.Close();
}

// Writes the high-score file: a HIGH group with every track's scores. The
// file is the MEIFFOStream CGrachtenApp opens.
// FUNCTION: GRACHTEN 0x0040c3e0
void WriteHighScores(MEIFFOStream* p_writer, CHighScores* p_list)
{
    MEIFFOStream& writer = *(MEIFFOStream*) p_writer;
    MEIFFWriteChunk high(writer, g_idHIGH, true);
    for (unsigned int i = 0; i < p_list->m_items.size(); i++) {
        WriteTrackHighScores(writer, (CTrackHighScores*) p_list->m_items[i]);
    }
    high.End();
}

// Reads one BTIM chunk: the name and the time. name guessed
inline void ReadHighScoreEntry(MEIFFReader& p_reader, MEIFFReadChunk& p_chunk, CHighScoreEntry* p_entry)
{
    if (p_chunk.m_id.m_id == g_idBTIM.m_id) {
        ReadIffString(p_reader, p_entry->m_name);
        ReadIffFloat(p_reader, &p_entry->m_time);
    }
    p_chunk.Close();
}

// Reads what WriteTrackHighScores writes: the name and the two lists of
// BTIM chunks, each list sorted by time afterwards. names guessed
// The original linker kept one copy of the vector insert for every pointer
// type, so the two push_back calls go there (see MEWorld::AddLight).
// FUNCTION: GRACHTEN 0x0040c580
void ReadTrackHighScores(MEIFFReader& p_reader, MEIFFReadChunk& p_chunk, CTrackHighScores* p_track) // name guessed
{
    if (p_chunk.m_isGroup && p_chunk.m_id.m_id == g_idTRHI.m_id) {
        p_track->m_ok = true;
        if (p_chunk.NextChunk()) {
            do {
                MEIFFReadChunk chunk(p_reader);
                if (chunk.m_id.m_id == g_idNAME.m_id) {
                    ReadIffString(p_reader, p_track->m_name);
                }
                else if (chunk.m_id.m_id == g_idLABE.m_id) {
                    if (chunk.NextChunk()) {
                        do {
                            MEIFFReadChunk time(p_reader);
                            if (time.m_id.m_id == g_idBTIM.m_id) {
                                CHighScoreEntry* entry = new CHighScoreEntry; // name guessed
                                if (entry) {
                                    ReadHighScoreEntry(p_reader, time, entry);
                                    p_track->m_lapTimes.push_back(entry);
                                }
                            }
                            time.Close();
                        } while (chunk.NextChunk());
                    }
                    SortByTime(p_track->m_lapTimes.begin(), p_track->m_lapTimes.end());
                }
                else if (chunk.m_id.m_id == g_idTOBE.m_id) {
                    if (chunk.NextChunk()) {
                        do {
                            MEIFFReadChunk time(p_reader);
                            if (time.m_id.m_id == g_idBTIM.m_id) {
                                CHighScoreEntry* entry = new CHighScoreEntry; // name guessed
                                if (entry) {
                                    ReadHighScoreEntry(p_reader, time, entry);
                                    p_track->m_raceTimes.push_back(entry);
                                }
                            }
                            time.Close();
                        } while (chunk.NextChunk());
                    }
                    SortByTime(p_track->m_raceTimes.begin(), p_track->m_raceTimes.end());
                }
                else {
                    p_track->m_ok = false;
                }
                chunk.Close();
            } while (p_chunk.NextChunk());
        }
    }
}

// Writes one track's high scores: a TRHI group with the track's name and the
// two lists, each time as a BTIM chunk with the name and the time. After each
// list the original ends the NAME chunk a second time instead of the list's
// own group; the code below does the same. names guessed
// FUNCTION: GRACHTEN 0x0040c8e0
void WriteTrackHighScores(MEIFFOStream& p_writer, CTrackHighScores* p_track) // name guessed
{
    MEIFFWriteChunk track(p_writer, g_idTRHI, true);
    MEIFFWriteChunk name(p_writer, g_idNAME, false);
    WriteIffString(p_writer, p_track->m_name);
    name.End();

    MEIFFWriteChunk labe(p_writer, g_idLABE, true);
    for (unsigned int i = 0; i < p_track->m_lapTimes.size(); i++) {
        CHighScoreEntry* entry = p_track->m_lapTimes[i]; // name guessed
        MEIFFWriteChunk time(p_writer, g_idBTIM, false);
        WriteIffString(p_writer, entry->m_name);
        WriteIffFloat(p_writer, entry->m_time);
        time.End();
    }
    name.End();

    MEIFFWriteChunk tobe(p_writer, g_idTOBE, true);
    for (unsigned int j = 0; j < p_track->m_raceTimes.size(); j++) {
        CHighScoreEntry* entry = p_track->m_raceTimes[j]; // name guessed
        MEIFFWriteChunk time(p_writer, g_idBTIM, false);
        WriteIffString(p_writer, entry->m_name);
        WriteIffFloat(p_writer, entry->m_time);
        time.End();
    }
    name.End();
    track.End();
}
