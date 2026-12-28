/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
#include "game/gameinfo.h"
#include "engine/mecontrol.h"
#include "engine/me3dapi.h"
#include <mmsystem.h> // mmioFOURCC; MEIffID comes from gameinfo.h
#pragma hdrstop

// Reads the settings of a particle system from the chunks of p_file, a PTCL
// chunk; defined below. name guessed
void ReadParticleSystem(MEIFFReader& p_reader, MEIFFReadChunk& p_chunk, MEParticleSystem* p_system); // 0x0048a5d0
// The reader of the particle system's ECOL chunks (engine/meparticlesystem.cpp).
void ReadEcolChunk(MEIFFReader& p_reader, MEIFFReadChunk& p_chunk, const MEIffID* p_id, // name guessed
    MEColor* p_color, MEColor* p_color2);

// One more copy of the chunk-ID list, for the globals at 0x0052365c down to
// 0x00523548. Each source file that included the ID list got its own copy; the
// initializers here are at 0x00488990-0x00488de0, right before the particle
// system's code at 0x00488df0, so it is probably that file's copy; the
// particle system's reader below uses it. The names are
// guesses, and `static` keeps the copies apart.

// GLOBAL: GRACHTEN 0x0052365c
static MEIffID g_idMDL = mmioFOURCC('M', 'D', 'L', ' '); // name guessed

// GLOBAL: GRACHTEN 0x00523658
static MEIffID g_idSMDL = mmioFOURCC('S', 'M', 'D', 'L'); // name guessed

// GLOBAL: GRACHTEN 0x00523654
static MEIffID g_idMESH = mmioFOURCC('M', 'E', 'S', 'H'); // name guessed

// GLOBAL: GRACHTEN 0x00523650
static MEIffID g_idMATR = mmioFOURCC('M', 'A', 'T', 'R'); // name guessed

// GLOBAL: GRACHTEN 0x0052364c
static MEIffID g_idVTXB = mmioFOURCC('V', 'T', 'X', 'B'); // name guessed

// GLOBAL: GRACHTEN 0x00523648
static MEIffID g_idVTIB = mmioFOURCC('V', 'T', 'I', 'B'); // name guessed

// GLOBAL: GRACHTEN 0x00523644
static MEIffID g_idSPLN = mmioFOURCC('S', 'P', 'L', 'N'); // name guessed

// GLOBAL: GRACHTEN 0x00523640
static MEIffID g_idPHYS = mmioFOURCC('P', 'H', 'Y', 'S'); // name guessed

// GLOBAL: GRACHTEN 0x0052363c
static MEIffID g_idFOG = mmioFOURCC('F', 'O', 'G', ' '); // name guessed

// GLOBAL: GRACHTEN 0x00523638
static MEIffID g_idAMBL = mmioFOURCC('A', 'M', 'B', 'L'); // name guessed

// GLOBAL: GRACHTEN 0x00523634
static MEIffID g_idDIRL = mmioFOURCC('D', 'I', 'R', 'L'); // name guessed

// GLOBAL: GRACHTEN 0x00523630
static MEIffID g_idLENS = mmioFOURCC('L', 'E', 'N', 'S'); // name guessed

// GLOBAL: GRACHTEN 0x0052362c
static MEIffID g_id3DST = mmioFOURCC('3', 'D', 'S', 'T'); // name guessed

// GLOBAL: GRACHTEN 0x00523628
static MEIffID g_idAUST = mmioFOURCC('A', 'U', 'S', 'T'); // name guessed

// GLOBAL: GRACHTEN 0x00523624
static MEIffID g_idAUSS = mmioFOURCC('A', 'U', 'S', 'S'); // name guessed

// GLOBAL: GRACHTEN 0x00523620
static MEIffID g_idPTCL = mmioFOURCC('P', 'T', 'C', 'L'); // name guessed

// GLOBAL: GRACHTEN 0x0052361c
static MEIffID g_idTDBE = mmioFOURCC('T', 'D', 'B', 'E'); // name guessed

// GLOBAL: GRACHTEN 0x00523618
static MEIffID g_idNAME = mmioFOURCC('N', 'A', 'M', 'E'); // name guessed

// GLOBAL: GRACHTEN 0x00523614
static MEIffID g_idLIST = mmioFOURCC('L', 'I', 'S', 'T'); // name guessed

// GLOBAL: GRACHTEN 0x00523610
static MEIffID g_idITEM = mmioFOURCC('I', 'T', 'E', 'M'); // name guessed

// GLOBAL: GRACHTEN 0x0052360c
static MEIffID g_idPROP = mmioFOURCC('P', 'R', 'O', 'P'); // name guessed

// GLOBAL: GRACHTEN 0x00523608
static MEIffID g_idACOL = mmioFOURCC('A', 'C', 'O', 'L'); // name guessed

// GLOBAL: GRACHTEN 0x00523604
static MEIffID g_idDCOL = mmioFOURCC('D', 'C', 'O', 'L'); // name guessed

// GLOBAL: GRACHTEN 0x00523600
static MEIffID g_idSCOL = mmioFOURCC('S', 'C', 'O', 'L'); // name guessed

// GLOBAL: GRACHTEN 0x005235fc
static MEIffID g_idSLVL = mmioFOURCC('S', 'L', 'V', 'L'); // name guessed

// GLOBAL: GRACHTEN 0x005235f8
static MEIffID g_idGLOS = mmioFOURCC('G', 'L', 'O', 'S'); // name guessed

// GLOBAL: GRACHTEN 0x005235f4
static MEIffID g_idTEX = mmioFOURCC('T', 'E', 'X', ' '); // name guessed

// GLOBAL: GRACHTEN 0x005235f0
static MEIffID g_idTEXA = mmioFOURCC('T', 'E', 'X', 'A'); // name guessed

// GLOBAL: GRACHTEN 0x005235ec
static MEIffID g_idTEXE = mmioFOURCC('T', 'E', 'X', 'E'); // name guessed

// GLOBAL: GRACHTEN 0x005235e8
static MEIffID g_idALPH = mmioFOURCC('A', 'L', 'P', 'H'); // name guessed

// GLOBAL: GRACHTEN 0x005235e4
static MEIffID g_idZRD = mmioFOURCC('Z', 'R', 'D', ' '); // name guessed

// GLOBAL: GRACHTEN 0x005235e0
static MEIffID g_idZWR = mmioFOURCC('Z', 'W', 'R', ' '); // name guessed

// GLOBAL: GRACHTEN 0x005235dc
static MEIffID g_idSPHR = mmioFOURCC('S', 'P', 'H', 'R'); // name guessed

// GLOBAL: GRACHTEN 0x005235d8
static MEIffID g_idSPHT = mmioFOURCC('S', 'P', 'H', 'T'); // name guessed

// GLOBAL: GRACHTEN 0x005235d4
static MEIffID g_idDIM = mmioFOURCC('D', 'I', 'M', ' '); // name guessed

// GLOBAL: GRACHTEN 0x005235d0
static MEIffID g_idMASS = mmioFOURCC('M', 'A', 'S', 'S'); // name guessed

// GLOBAL: GRACHTEN 0x005235cc
static MEIffID g_idELAS = mmioFOURCC('E', 'L', 'A', 'S'); // name guessed

// GLOBAL: GRACHTEN 0x005235c8
static MEIffID g_idFRIC = mmioFOURCC('F', 'R', 'I', 'C'); // name guessed

// GLOBAL: GRACHTEN 0x005235c4
static MEIffID g_idCDMP = mmioFOURCC('C', 'D', 'M', 'P'); // name guessed

// GLOBAL: GRACHTEN 0x005235c0
static MEIffID g_idDMP = mmioFOURCC('D', 'M', 'P', ' '); // name guessed

// GLOBAL: GRACHTEN 0x005235bc
static MEIffID g_idFLAR = mmioFOURCC('F', 'L', 'A', 'R'); // name guessed

// GLOBAL: GRACHTEN 0x005235b8
static MEIffID g_idSPRG = mmioFOURCC('S', 'P', 'R', 'G'); // name guessed

// GLOBAL: GRACHTEN 0x005235b4
static MEIffID g_idDEST = mmioFOURCC('D', 'E', 'S', 'T'); // name guessed

// GLOBAL: GRACHTEN 0x005235b0
static MEIffID g_idEMIS = mmioFOURCC('E', 'M', 'I', 'S'); // name guessed

// GLOBAL: GRACHTEN 0x005235ac
static MEIffID g_idLIFE = mmioFOURCC('L', 'I', 'F', 'E'); // name guessed

// GLOBAL: GRACHTEN 0x005235a8
static MEIffID g_idSPRD = mmioFOURCC('S', 'P', 'R', 'D'); // name guessed

// GLOBAL: GRACHTEN 0x005235a4
static MEIffID g_idSPEE = mmioFOURCC('S', 'P', 'E', 'E'); // name guessed

// GLOBAL: GRACHTEN 0x005235a0
static MEIffID g_idPLAN = mmioFOURCC('P', 'L', 'A', 'N'); // name guessed

// GLOBAL: GRACHTEN 0x0052359c
static MEIffID g_idISPD = mmioFOURCC('I', 'S', 'P', 'D'); // name guessed

// GLOBAL: GRACHTEN 0x00523598
static MEIffID g_idACCL = mmioFOURCC('A', 'C', 'C', 'L'); // name guessed

// GLOBAL: GRACHTEN 0x00523594
static MEIffID g_idLINE = mmioFOURCC('L', 'I', 'N', 'E'); // name guessed

// GLOBAL: GRACHTEN 0x00523590
static MEIffID g_idRSPD = mmioFOURCC('R', 'S', 'P', 'D'); // name guessed

// GLOBAL: GRACHTEN 0x0052358c
static MEIffID g_idSSZE = mmioFOURCC('S', 'S', 'Z', 'E'); // name guessed

// GLOBAL: GRACHTEN 0x00523588
static MEIffID g_idMSZE = mmioFOURCC('M', 'S', 'Z', 'E'); // name guessed

// GLOBAL: GRACHTEN 0x00523584
static MEIffID g_idESZE = mmioFOURCC('E', 'S', 'Z', 'E'); // name guessed

// GLOBAL: GRACHTEN 0x00523580
static MEIffID g_idSCOL2 = mmioFOURCC('S', 'C', 'O', 'L'); // name guessed

// GLOBAL: GRACHTEN 0x0052357c
static MEIffID g_idMCOL = mmioFOURCC('M', 'C', 'O', 'L'); // name guessed

// GLOBAL: GRACHTEN 0x00523578
static MEIffID g_idECOL = mmioFOURCC('E', 'C', 'O', 'L'); // name guessed

// GLOBAL: GRACHTEN 0x00523574
static MEIffID g_idANIT = mmioFOURCC('A', 'N', 'I', 'T'); // name guessed

// GLOBAL: GRACHTEN 0x00523570
static MEIffID g_idANIT2 = mmioFOURCC('A', 'N', 'I', 'T'); // name guessed

// GLOBAL: GRACHTEN 0x0052356c
static MEIffID g_idLGT1 = mmioFOURCC('L', 'G', 'T', '1'); // name guessed

// GLOBAL: GRACHTEN 0x00523568
static MEIffID g_idLGTA = mmioFOURCC('L', 'G', 'T', 'A'); // name guessed

// GLOBAL: GRACHTEN 0x00523564
static MEIffID g_idREFL = mmioFOURCC('R', 'E', 'F', 'L'); // name guessed

// GLOBAL: GRACHTEN 0x00523560
static MEIffID g_idMIPS = mmioFOURCC('M', 'I', 'P', 'S'); // name guessed

// GLOBAL: GRACHTEN 0x0052355c
static MEIffID g_idATES = mmioFOURCC('A', 'T', 'E', 'S'); // name guessed

// GLOBAL: GRACHTEN 0x00523558
static MEIffID g_idATVL = mmioFOURCC('A', 'T', 'V', 'L'); // name guessed

// GLOBAL: GRACHTEN 0x00523554
static MEIffID g_idWIND = mmioFOURCC('W', 'I', 'N', 'D'); // name guessed

// GLOBAL: GRACHTEN 0x00523550
static MEIffID g_idSMOO = mmioFOURCC('S', 'M', 'O', 'O'); // name guessed

// GLOBAL: GRACHTEN 0x0052354c
static MEIffID g_idDFOG = mmioFOURCC('D', 'F', 'O', 'G'); // name guessed

// GLOBAL: GRACHTEN 0x00523548
static MEIffID g_idTEXF = mmioFOURCC('T', 'E', 'X', 'F'); // name guessed

// Makes a particle system at p_matrix and reads its settings from p_file, a PTCL
// chunk; the explosions and splashes come from here. names guessed
// FUNCTION: GRACHTEN 0x0048a500
MEParticleSystem* MECreateEffect(const METransform& p_matrix, CThreeDwords p_offset, const char* p_file)
{
    MEParticleSystem* p_system = new MEParticleSystem(p_matrix, (const MEVector3&) p_offset);
    MEIFFReader reader(p_file);
    if (reader.m_ok) {
        MEIFFReadChunk root(reader);
        if (root.m_isGroup && root.m_id.m_id == g_idPTCL.m_id) {
            ReadParticleSystem(reader, root, p_system);
        }
    }
    return p_system;
}

// Reads a vector from the chunk with the requested ID. name guessed
static inline void ReadVectorChunk(MEIFFReader& p_reader, MEIFFReadChunk& p_chunk,
                                   const MEIffID* p_id, MEVector3* p_vector)
{
    if (p_chunk.m_id.m_id == p_id->m_id) {
        ReadIffFloat(p_reader, &p_vector->m_x);
        ReadIffFloat(p_reader, &p_vector->m_y);
        ReadIffFloat(p_reader, &p_vector->m_z);
    }
}

// FUNCTION: GRACHTEN 0x0048a5d0
void ReadParticleSystem(MEIFFReader& p_reader, MEIFFReadChunk& p_chunk, MEParticleSystem* p_system) // name guessed
{
    if (p_chunk.m_isGroup && p_chunk.m_id.m_id == g_idPTCL.m_id && p_chunk.NextChunk()) {
        do {
            MEIFFReadChunk chunk(p_reader);
            if (chunk.m_id.m_id == g_idMATR.m_id) {
                ReadMaterial(p_reader, chunk, &p_system->m_face.m_material);
            }
            if (chunk.m_id.m_id == g_idTEXF.m_id) {
                ReadIffInt(p_reader, &p_system->m_columns);
                ReadIffInt(p_reader, &p_system->m_rows);
            }
            if (chunk.m_id.m_id == g_idDEST.m_id) {
                ReadIffBool(p_reader, &p_system->m_dies);
                ReadIffFloat(p_reader, &p_system->m_timeLeft);
            }
            if (chunk.m_id.m_id == g_idEMIS.m_id) {
                ReadIffFloat(p_reader, &p_system->m_rate);
            }
            if (chunk.m_id.m_id == g_idLIFE.m_id) {
                ReadIffFloat(p_reader, &p_system->m_minLife);
                ReadIffFloat(p_reader, &p_system->m_maxLife);
            }
            if (chunk.m_id.m_id == g_idSPRD.m_id) {
                ReadIffFloat(p_reader, &p_system->m_minSpread);
                ReadIffFloat(p_reader, &p_system->m_maxSpread);
            }
            if (chunk.m_id.m_id == g_idSPEE.m_id) {
                ReadIffFloat(p_reader, &p_system->m_minSpeed);
                ReadIffFloat(p_reader, &p_system->m_maxSpeed);
            }
            if (chunk.m_id.m_id == g_idPLAN.m_id) {
                ReadIffFloat(p_reader, &p_system->m_planeWidth);
                ReadIffFloat(p_reader, &p_system->m_planeDepth);
            }
            ReadVectorChunk(p_reader, chunk, &g_idISPD, &p_system->m_startVelocity);
            ReadVectorChunk(p_reader, chunk, &g_idACCL, &p_system->m_gravity);
            if (chunk.m_id.m_id == g_idLINE.m_id) {
                ReadIffBool(p_reader, &p_system->m_streaks);
                ReadIffFloat(p_reader, &p_system->m_streakTime);
            }
            if (chunk.m_id.m_id == g_idRSPD.m_id) {
                ReadIffBool(p_reader, &p_system->m_rotates);
                ReadIffFloat(p_reader, &p_system->m_minSpin);
                ReadIffFloat(p_reader, &p_system->m_maxSpin);
            }
            if (chunk.m_id.m_id == g_idANIT.m_id) {
                ReadIffBool(p_reader, &p_system->m_animated);
                ReadIffBool(p_reader, &p_system->m_hasFrameSpeed);
                ReadIffFloat(p_reader, &p_system->m_minFrameSpeed);
                ReadIffFloat(p_reader, &p_system->m_maxFrameSpeed);
            }
            if (chunk.m_id.m_id == g_idSSZE.m_id) {
                ReadIffFloat(p_reader, &p_system->m_minStartSize);
                ReadIffFloat(p_reader, &p_system->m_maxStartSize);
            }
            if (chunk.m_id.m_id == g_idMSZE.m_id) {
                ReadIffBool(p_reader, &p_system->m_hasMidSize);
                ReadIffFloat(p_reader, &p_system->m_minMidSize);
                ReadIffFloat(p_reader, &p_system->m_maxMidSize);
                ReadIffFloat(p_reader, &p_system->m_minMidSizeTime);
                ReadIffFloat(p_reader, &p_system->m_maxMidSizeTime);
            }
            if (chunk.m_id.m_id == g_idESZE.m_id) {
                ReadIffFloat(p_reader, &p_system->m_minEndSize);
                ReadIffFloat(p_reader, &p_system->m_maxEndSize);
            }
            if (chunk.m_id.m_id == g_idSCOL2.m_id) {
                ReadIffColor(p_reader, &p_system->m_startColor);
                ReadIffColor(p_reader, &p_system->m_startColor2);
            }
            ReadMcolChunk(p_reader, chunk, &g_idMCOL, &p_system->m_hasMidColor, &p_system->m_midColor,
                &p_system->m_midColor2, &p_system->m_minMidColorTime, &p_system->m_maxMidColorTime);
            ReadEcolChunk(p_reader, chunk, &g_idECOL, &p_system->m_endColor, &p_system->m_endColor2);
            chunk.Close();
        } while (p_chunk.NextChunk());
    }
}
