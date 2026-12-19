#include "game/gameinfo.h"
#include "engine/mecontrol.h"
#include "engine/me3dapi.h"
#include <mmsystem.h> // mmioFOURCC; MEIffID comes from gameinfo.h

// Reads the settings of a particle system from the chunks of p_file, a PTCL
// chunk; defined below. name guessed
void ReadParticleSystem(CGameInfoParams& p_params, CGameInfoFile& p_file, MEParticleSystem* p_system); // 0x0048a5d0
// The reader of the particle system's ECOL chunks (engine/meparticlesystem.cpp).
void FUN_0048aa10(CGameInfoParams& p_params, CGameInfoFile& p_file, const MEIffID* p_id, // name guessed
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
    CGameInfoParams params(p_file);
    if (params.m_unk0x00) {
        CGameInfoFile file(params);
        if (file.m_unk0x10 && file.m_unk0x04.m_id == g_idPTCL.m_id) {
            ReadParticleSystem(params, file, p_system);
        }
    }
    return p_system;
}

// Reads the three floats of a vector. name guessed
inline void ReadVector3(CGameInfoParams& p_params, MEVector3& p_vector)
{
    ReadParamValue(p_params, &p_vector.m_x);
    ReadParamValue(p_params, &p_vector.m_y);
    ReadParamValue(p_params, &p_vector.m_z);
}

// 91.83%. The start speed goes through ReadVector3, which keeps the vector's
// address in a register; written out (60.33%) the registers of every later
// chunk differ, and both vectors through it gives 59.02%. The original has
// the three addresses in eax, ecx, edx with no base register.
// FUNCTION: GRACHTEN 0x0048a5d0
void ReadParticleSystem(CGameInfoParams& p_params, CGameInfoFile& p_file, MEParticleSystem* p_system) // name guessed
{
    if (p_file.m_unk0x10 && p_file.m_unk0x04.m_id == g_idPTCL.m_id && p_file.NextChunk()) {
        do {
            CGameInfoFile chunk(p_params); // name guessed
            if (chunk.m_unk0x04.m_id == g_idMATR.m_id) {
                ReadMaterial(p_params, chunk, &p_system->m_face.m_unk0x04);
            }
            if (chunk.m_unk0x04.m_id == g_idTEXF.m_id) {
                ReadParamLong(p_params, &p_system->m_unk0xdc);
                ReadParamLong(p_params, &p_system->m_unk0xe0);
            }
            if (chunk.m_unk0x04.m_id == g_idDEST.m_id) {
                ReadParamBool(p_params, &p_system->m_unk0xe4);
                ReadParamValue(p_params, &p_system->m_unk0xe8);
            }
            if (chunk.m_unk0x04.m_id == g_idEMIS.m_id) {
                ReadParamValue(p_params, &p_system->m_unk0xf0);
            }
            if (chunk.m_unk0x04.m_id == g_idLIFE.m_id) {
                ReadParamValue(p_params, &p_system->m_unk0x104);
                ReadParamValue(p_params, &p_system->m_unk0x108);
            }
            if (chunk.m_unk0x04.m_id == g_idSPRD.m_id) {
                ReadParamValue(p_params, &p_system->m_unk0xf4);
                ReadParamValue(p_params, &p_system->m_unk0xf8);
            }
            if (chunk.m_unk0x04.m_id == g_idSPEE.m_id) {
                ReadParamValue(p_params, &p_system->m_unk0x10c);
                ReadParamValue(p_params, &p_system->m_unk0x110);
            }
            if (chunk.m_unk0x04.m_id == g_idPLAN.m_id) {
                ReadParamValue(p_params, &p_system->m_unk0xfc);
                ReadParamValue(p_params, &p_system->m_unk0x100);
            }
            if (chunk.m_unk0x04.m_id == g_idISPD.m_id) {
                ReadVector3(p_params, p_system->m_unk0x114);
            }
            if (chunk.m_unk0x04.m_id == g_idACCL.m_id) {
                ReadParamValue(p_params, &p_system->m_gravity.m_x);
                ReadParamValue(p_params, &p_system->m_gravity.m_y);
                ReadParamValue(p_params, &p_system->m_gravity.m_z);
            }
            if (chunk.m_unk0x04.m_id == g_idLINE.m_id) {
                ReadParamBool(p_params, &p_system->m_unk0x12c);
                ReadParamValue(p_params, &p_system->m_unk0x130);
            }
            if (chunk.m_unk0x04.m_id == g_idRSPD.m_id) {
                ReadParamBool(p_params, &p_system->m_unk0x134);
                ReadParamValue(p_params, &p_system->m_unk0x138);
                ReadParamValue(p_params, &p_system->m_unk0x13c);
            }
            if (chunk.m_unk0x04.m_id == g_idANIT.m_id) {
                ReadParamBool(p_params, &p_system->m_unk0x140);
                ReadParamBool(p_params, &p_system->m_unk0x141);
                ReadParamValue(p_params, &p_system->m_unk0x144);
                ReadParamValue(p_params, &p_system->m_unk0x148);
            }
            if (chunk.m_unk0x04.m_id == g_idSSZE.m_id) {
                ReadParamValue(p_params, &p_system->m_unk0x14c);
                ReadParamValue(p_params, &p_system->m_unk0x150);
            }
            if (chunk.m_unk0x04.m_id == g_idMSZE.m_id) {
                ReadParamBool(p_params, &p_system->m_unk0x164);
                ReadParamValue(p_params, &p_system->m_unk0x154);
                ReadParamValue(p_params, &p_system->m_unk0x158);
                ReadParamValue(p_params, &p_system->m_unk0x168);
                ReadParamValue(p_params, &p_system->m_unk0x16c);
            }
            if (chunk.m_unk0x04.m_id == g_idESZE.m_id) {
                ReadParamValue(p_params, &p_system->m_unk0x15c);
                ReadParamValue(p_params, &p_system->m_unk0x160);
            }
            if (chunk.m_unk0x04.m_id == g_idSCOL2.m_id) {
                ReadParamColor(p_params, &p_system->m_unk0x170);
                ReadParamColor(p_params, &p_system->m_unk0x174);
            }
            FUN_0048aa80(p_params, chunk, &g_idMCOL, &p_system->m_unk0x188, &p_system->m_unk0x178,
                &p_system->m_unk0x17c, &p_system->m_unk0x18c, &p_system->m_unk0x190);
            FUN_0048aa10(p_params, chunk, &g_idECOL, &p_system->m_unk0x180, &p_system->m_unk0x184);
            chunk.Close();
        } while (p_file.NextChunk());
    }
}
