/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
#include "game/gameinfo.h"
#include "engine/mecontrol.h"
#include "engine/melight.h"
#include <mmsystem.h> // mmioFOURCC; MEIffID comes from gameinfo.h
#pragma hdrstop

// One more copy of the chunk-ID list, for the globals at 0x005232f8 down to
// 0x005231e4. Each source file that included the ID list got its own copy; the
// initializers here are at 0x00482d40-0x00483190. VC6 puts a global's
// initializer where the global is defined, so a list included at the top of a
// file comes before that file's code: this is the copy of the light controls'
// file, whose save functions (0x00483840, 0x004839d0) use it and are written
// at the end. The names are guesses, and `static` keeps the copies apart.

// GLOBAL: GRACHTEN 0x005232f8
static MEIffID g_idMDL = mmioFOURCC('M', 'D', 'L', ' '); // name guessed

// GLOBAL: GRACHTEN 0x005232f4
static MEIffID g_idSMDL = mmioFOURCC('S', 'M', 'D', 'L'); // name guessed

// GLOBAL: GRACHTEN 0x005232f0
static MEIffID g_idMESH = mmioFOURCC('M', 'E', 'S', 'H'); // name guessed

// GLOBAL: GRACHTEN 0x005232ec
static MEIffID g_idMATR = mmioFOURCC('M', 'A', 'T', 'R'); // name guessed

// GLOBAL: GRACHTEN 0x005232e8
static MEIffID g_idVTXB = mmioFOURCC('V', 'T', 'X', 'B'); // name guessed

// GLOBAL: GRACHTEN 0x005232e4
static MEIffID g_idVTIB = mmioFOURCC('V', 'T', 'I', 'B'); // name guessed

// GLOBAL: GRACHTEN 0x005232e0
static MEIffID g_idSPLN = mmioFOURCC('S', 'P', 'L', 'N'); // name guessed

// GLOBAL: GRACHTEN 0x005232dc
static MEIffID g_idPHYS = mmioFOURCC('P', 'H', 'Y', 'S'); // name guessed

// GLOBAL: GRACHTEN 0x005232d8
static MEIffID g_idFOG = mmioFOURCC('F', 'O', 'G', ' '); // name guessed

// GLOBAL: GRACHTEN 0x005232d4
static MEIffID g_idAMBL = mmioFOURCC('A', 'M', 'B', 'L'); // name guessed

// GLOBAL: GRACHTEN 0x005232d0
static MEIffID g_idDIRL = mmioFOURCC('D', 'I', 'R', 'L'); // name guessed

// GLOBAL: GRACHTEN 0x005232cc
static MEIffID g_idLENS = mmioFOURCC('L', 'E', 'N', 'S'); // name guessed

// GLOBAL: GRACHTEN 0x005232c8
static MEIffID g_id3DST = mmioFOURCC('3', 'D', 'S', 'T'); // name guessed

// GLOBAL: GRACHTEN 0x005232c4
static MEIffID g_idAUST = mmioFOURCC('A', 'U', 'S', 'T'); // name guessed

// GLOBAL: GRACHTEN 0x005232c0
static MEIffID g_idAUSS = mmioFOURCC('A', 'U', 'S', 'S'); // name guessed

// GLOBAL: GRACHTEN 0x005232bc
static MEIffID g_idPTCL = mmioFOURCC('P', 'T', 'C', 'L'); // name guessed

// GLOBAL: GRACHTEN 0x005232b8
static MEIffID g_idTDBE = mmioFOURCC('T', 'D', 'B', 'E'); // name guessed

// GLOBAL: GRACHTEN 0x005232b4
static MEIffID g_idNAME = mmioFOURCC('N', 'A', 'M', 'E'); // name guessed

// GLOBAL: GRACHTEN 0x005232b0
static MEIffID g_idLIST = mmioFOURCC('L', 'I', 'S', 'T'); // name guessed

// GLOBAL: GRACHTEN 0x005232ac
static MEIffID g_idITEM = mmioFOURCC('I', 'T', 'E', 'M'); // name guessed

// GLOBAL: GRACHTEN 0x005232a8
static MEIffID g_idPROP = mmioFOURCC('P', 'R', 'O', 'P'); // name guessed

// GLOBAL: GRACHTEN 0x005232a4
static MEIffID g_idACOL = mmioFOURCC('A', 'C', 'O', 'L'); // name guessed

// GLOBAL: GRACHTEN 0x005232a0
static MEIffID g_idDCOL = mmioFOURCC('D', 'C', 'O', 'L'); // name guessed

// GLOBAL: GRACHTEN 0x0052329c
static MEIffID g_idSCOL = mmioFOURCC('S', 'C', 'O', 'L'); // name guessed

// GLOBAL: GRACHTEN 0x00523298
static MEIffID g_idSLVL = mmioFOURCC('S', 'L', 'V', 'L'); // name guessed

// GLOBAL: GRACHTEN 0x00523294
static MEIffID g_idGLOS = mmioFOURCC('G', 'L', 'O', 'S'); // name guessed

// GLOBAL: GRACHTEN 0x00523290
static MEIffID g_idTEX = mmioFOURCC('T', 'E', 'X', ' '); // name guessed

// GLOBAL: GRACHTEN 0x0052328c
static MEIffID g_idTEXA = mmioFOURCC('T', 'E', 'X', 'A'); // name guessed

// GLOBAL: GRACHTEN 0x00523288
static MEIffID g_idTEXE = mmioFOURCC('T', 'E', 'X', 'E'); // name guessed

// GLOBAL: GRACHTEN 0x00523284
static MEIffID g_idALPH = mmioFOURCC('A', 'L', 'P', 'H'); // name guessed

// GLOBAL: GRACHTEN 0x00523280
static MEIffID g_idZRD = mmioFOURCC('Z', 'R', 'D', ' '); // name guessed

// GLOBAL: GRACHTEN 0x0052327c
static MEIffID g_idZWR = mmioFOURCC('Z', 'W', 'R', ' '); // name guessed

// GLOBAL: GRACHTEN 0x00523278
static MEIffID g_idSPHR = mmioFOURCC('S', 'P', 'H', 'R'); // name guessed

// GLOBAL: GRACHTEN 0x00523274
static MEIffID g_idSPHT = mmioFOURCC('S', 'P', 'H', 'T'); // name guessed

// GLOBAL: GRACHTEN 0x00523270
static MEIffID g_idDIM = mmioFOURCC('D', 'I', 'M', ' '); // name guessed

// GLOBAL: GRACHTEN 0x0052326c
static MEIffID g_idMASS = mmioFOURCC('M', 'A', 'S', 'S'); // name guessed

// GLOBAL: GRACHTEN 0x00523268
static MEIffID g_idELAS = mmioFOURCC('E', 'L', 'A', 'S'); // name guessed

// GLOBAL: GRACHTEN 0x00523264
static MEIffID g_idFRIC = mmioFOURCC('F', 'R', 'I', 'C'); // name guessed

// GLOBAL: GRACHTEN 0x00523260
static MEIffID g_idCDMP = mmioFOURCC('C', 'D', 'M', 'P'); // name guessed

// GLOBAL: GRACHTEN 0x0052325c
static MEIffID g_idDMP = mmioFOURCC('D', 'M', 'P', ' '); // name guessed

// GLOBAL: GRACHTEN 0x00523258
static MEIffID g_idFLAR = mmioFOURCC('F', 'L', 'A', 'R'); // name guessed

// GLOBAL: GRACHTEN 0x00523254
static MEIffID g_idSPRG = mmioFOURCC('S', 'P', 'R', 'G'); // name guessed

// GLOBAL: GRACHTEN 0x00523250
static MEIffID g_idDEST = mmioFOURCC('D', 'E', 'S', 'T'); // name guessed

// GLOBAL: GRACHTEN 0x0052324c
static MEIffID g_idEMIS = mmioFOURCC('E', 'M', 'I', 'S'); // name guessed

// GLOBAL: GRACHTEN 0x00523248
static MEIffID g_idLIFE = mmioFOURCC('L', 'I', 'F', 'E'); // name guessed

// GLOBAL: GRACHTEN 0x00523244
static MEIffID g_idSPRD = mmioFOURCC('S', 'P', 'R', 'D'); // name guessed

// GLOBAL: GRACHTEN 0x00523240
static MEIffID g_idSPEE = mmioFOURCC('S', 'P', 'E', 'E'); // name guessed

// GLOBAL: GRACHTEN 0x0052323c
static MEIffID g_idPLAN = mmioFOURCC('P', 'L', 'A', 'N'); // name guessed

// GLOBAL: GRACHTEN 0x00523238
static MEIffID g_idISPD = mmioFOURCC('I', 'S', 'P', 'D'); // name guessed

// GLOBAL: GRACHTEN 0x00523234
static MEIffID g_idACCL = mmioFOURCC('A', 'C', 'C', 'L'); // name guessed

// GLOBAL: GRACHTEN 0x00523230
static MEIffID g_idLINE = mmioFOURCC('L', 'I', 'N', 'E'); // name guessed

// GLOBAL: GRACHTEN 0x0052322c
static MEIffID g_idRSPD = mmioFOURCC('R', 'S', 'P', 'D'); // name guessed

// GLOBAL: GRACHTEN 0x00523228
static MEIffID g_idSSZE = mmioFOURCC('S', 'S', 'Z', 'E'); // name guessed

// GLOBAL: GRACHTEN 0x00523224
static MEIffID g_idMSZE = mmioFOURCC('M', 'S', 'Z', 'E'); // name guessed

// GLOBAL: GRACHTEN 0x00523220
static MEIffID g_idESZE = mmioFOURCC('E', 'S', 'Z', 'E'); // name guessed

// GLOBAL: GRACHTEN 0x0052321c
static MEIffID g_idSCOL2 = mmioFOURCC('S', 'C', 'O', 'L'); // name guessed

// GLOBAL: GRACHTEN 0x00523218
static MEIffID g_idMCOL = mmioFOURCC('M', 'C', 'O', 'L'); // name guessed

// GLOBAL: GRACHTEN 0x00523214
static MEIffID g_idECOL = mmioFOURCC('E', 'C', 'O', 'L'); // name guessed

// GLOBAL: GRACHTEN 0x00523210
static MEIffID g_idANIT = mmioFOURCC('A', 'N', 'I', 'T'); // name guessed

// GLOBAL: GRACHTEN 0x0052320c
static MEIffID g_idANIT2 = mmioFOURCC('A', 'N', 'I', 'T'); // name guessed

// GLOBAL: GRACHTEN 0x00523208
static MEIffID g_idLGT1 = mmioFOURCC('L', 'G', 'T', '1'); // name guessed

// GLOBAL: GRACHTEN 0x00523204
static MEIffID g_idLGTA = mmioFOURCC('L', 'G', 'T', 'A'); // name guessed

// GLOBAL: GRACHTEN 0x00523200
static MEIffID g_idREFL = mmioFOURCC('R', 'E', 'F', 'L'); // name guessed

// GLOBAL: GRACHTEN 0x005231fc
static MEIffID g_idMIPS = mmioFOURCC('M', 'I', 'P', 'S'); // name guessed

// GLOBAL: GRACHTEN 0x005231f8
static MEIffID g_idATES = mmioFOURCC('A', 'T', 'E', 'S'); // name guessed

// GLOBAL: GRACHTEN 0x005231f4
static MEIffID g_idATVL = mmioFOURCC('A', 'T', 'V', 'L'); // name guessed

// GLOBAL: GRACHTEN 0x005231f0
static MEIffID g_idWIND = mmioFOURCC('W', 'I', 'N', 'D'); // name guessed

// GLOBAL: GRACHTEN 0x005231ec
static MEIffID g_idSMOO = mmioFOURCC('S', 'M', 'O', 'O'); // name guessed

// GLOBAL: GRACHTEN 0x005231e8
static MEIffID g_idDFOG = mmioFOURCC('D', 'F', 'O', 'G'); // name guessed

// GLOBAL: GRACHTEN 0x005231e4
static MEIffID g_idTEXF = mmioFOURCC('T', 'E', 'X', 'F'); // name guessed

// The RTTI type descriptors the two dynamic_casts below use.

// GLOBAL: GRACHTEN 0x0050f4f8
// ??_R0?AVMELight@@@8

// GLOBAL: GRACHTEN 0x0050f510
// ??_R0?AVMEDirectionalLight@@@8

// GLOBAL: GRACHTEN 0x0050f538
// ??_R0?AVMEAmbientLight@@@8

// Reads the DIRL group that WriteDirectionalLight writes into the control's
// light. names guessed
// FUNCTION: GRACHTEN 0x00483720
void ReadDirectionalLight(MEIFFReader& p_reader, MEIFFReadChunk& p_chunk, MEDirectionalLightControl* p_control) // name guessed
{
    if (p_chunk.m_isGroup && p_chunk.m_id.m_id == g_idDIRL.m_id) {
        MEDirectionalLight* light = dynamic_cast<MEDirectionalLight*>(p_control->m_light); // name guessed
        if (light) {
            MEColor color;                            // name guessed
            MEVector3 direction(0.0f, 0.0f, 0.0f);    // name guessed
            float intensity;                          // name guessed
            ReadIffByte(p_reader, &color.m_red);
            ReadIffByte(p_reader, &color.m_green);
            ReadIffByte(p_reader, &color.m_blue);
            ReadIffByte(p_reader, &color.m_alpha);
            ReadIffFloat(p_reader, &intensity);
            ReadIffFloat(p_reader, &direction.m_x);
            ReadIffFloat(p_reader, &direction.m_y);
            ReadIffFloat(p_reader, &direction.m_z);
            light->m_color = color;
            light->SetIntensity(intensity);
            p_control->SetDirection(direction);
        }
    }
    p_chunk.Close();
}

// Saves a directional light: a DIRL group with the colour (red, green, blue,
// alpha), the intensity and the direction, the third column of the control's
// matrix. Other lights write nothing here. names guessed
// FUNCTION: GRACHTEN 0x00483840
void WriteDirectionalLight(MEIFFOStream& p_writer, MELightControl* p_control) // name guessed
{
    MEDirectionalLight* light = dynamic_cast<MEDirectionalLight*>(p_control->m_light); // name guessed
    if (light) {
        MEIFFWriteChunk chunk(p_writer, g_idDIRL, true);
        WriteIffByte(p_writer, light->m_color.m_red);
        WriteIffByte(p_writer, light->m_color.m_green);
        WriteIffByte(p_writer, light->m_color.m_blue);
        WriteIffByte(p_writer, light->m_color.m_alpha);
        WriteIffFloat(p_writer, light->GetIntensity());
        MEVector3 direction = light->m_control->m_matrix.GetAxisZ(); // name guessed
        WriteIffFloat(p_writer, direction.m_x);
        WriteIffFloat(p_writer, direction.m_y);
        WriteIffFloat(p_writer, direction.m_z);
        chunk.End();
    }
}

// Reads the AMBL group that WriteAmbientLight writes: the colour and the
// intensity. names guessed
// FUNCTION: GRACHTEN 0x00483910
void ReadAmbientLight(MEIFFReader& p_reader, MEIFFReadChunk& p_chunk, MELightControl* p_control) // name guessed
{
    if (p_chunk.m_isGroup && p_chunk.m_id.m_id == g_idAMBL.m_id) {
        MEAmbientLight* light = dynamic_cast<MEAmbientLight*>(p_control->m_light); // name guessed
        if (light) {
            MEColor color;                            // name guessed
            float intensity;                          // name guessed
            ReadIffByte(p_reader, &color.m_red);
            ReadIffByte(p_reader, &color.m_green);
            ReadIffByte(p_reader, &color.m_blue);
            ReadIffByte(p_reader, &color.m_alpha);
            ReadIffFloat(p_reader, &intensity);
            light->m_color = color;
            light->SetIntensity(intensity);
        }
    }
    p_chunk.Close();
}

// Saves an ambient light: an AMBL group with the colour and the intensity.
// names guessed
// FUNCTION: GRACHTEN 0x004839d0
void WriteAmbientLight(MEIFFOStream& p_writer, MELightControl* p_control) // name guessed
{
    MEAmbientLight* light = dynamic_cast<MEAmbientLight*>(p_control->m_light); // name guessed
    if (light) {
        MEIFFWriteChunk chunk(p_writer, g_idAMBL, true);
        WriteIffByte(p_writer, light->m_color.m_red);
        WriteIffByte(p_writer, light->m_color.m_green);
        WriteIffByte(p_writer, light->m_color.m_blue);
        WriteIffByte(p_writer, light->m_color.m_alpha);
        WriteIffFloat(p_writer, light->GetIntensity());
        chunk.End();
    }
}
