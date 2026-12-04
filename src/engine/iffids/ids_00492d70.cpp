#include "game/gameinfo.h"
#include "engine/menavigator.h"
#include <mmsystem.h> // mmioFOURCC; MEIffID comes from gameinfo.h

// One more copy of the chunk-ID list, for the globals at 0x005238ac down to
// 0x00523798. Each source file that included the ID list got its own copy; the
// initializers here are at 0x00492d70-0x004931c0. It follows the code of our
// med3d.cpp, so it is probably that file's copy. The names are guesses, and
// `static` keeps the copies apart. The physics navigator's save function
// (0x00493540) uses this copy, so it is written at the end.
//
// This copy has two more initializers after the list (0x004931d0 and
// 0x004931e0), which set two floats; they are at the end.

// GLOBAL: GRACHTEN 0x005238ac
static MEIffID g_idMDL = mmioFOURCC('M', 'D', 'L', ' '); // name guessed

// GLOBAL: GRACHTEN 0x005238a8
static MEIffID g_idSMDL = mmioFOURCC('S', 'M', 'D', 'L'); // name guessed

// GLOBAL: GRACHTEN 0x005238a4
static MEIffID g_idMESH = mmioFOURCC('M', 'E', 'S', 'H'); // name guessed

// GLOBAL: GRACHTEN 0x005238a0
static MEIffID g_idMATR = mmioFOURCC('M', 'A', 'T', 'R'); // name guessed

// GLOBAL: GRACHTEN 0x0052389c
static MEIffID g_idVTXB = mmioFOURCC('V', 'T', 'X', 'B'); // name guessed

// GLOBAL: GRACHTEN 0x00523898
static MEIffID g_idVTIB = mmioFOURCC('V', 'T', 'I', 'B'); // name guessed

// GLOBAL: GRACHTEN 0x00523894
static MEIffID g_idSPLN = mmioFOURCC('S', 'P', 'L', 'N'); // name guessed

// GLOBAL: GRACHTEN 0x00523890
static MEIffID g_idPHYS = mmioFOURCC('P', 'H', 'Y', 'S'); // name guessed

// GLOBAL: GRACHTEN 0x0052388c
static MEIffID g_idFOG = mmioFOURCC('F', 'O', 'G', ' '); // name guessed

// GLOBAL: GRACHTEN 0x00523888
static MEIffID g_idAMBL = mmioFOURCC('A', 'M', 'B', 'L'); // name guessed

// GLOBAL: GRACHTEN 0x00523884
static MEIffID g_idDIRL = mmioFOURCC('D', 'I', 'R', 'L'); // name guessed

// GLOBAL: GRACHTEN 0x00523880
static MEIffID g_idLENS = mmioFOURCC('L', 'E', 'N', 'S'); // name guessed

// GLOBAL: GRACHTEN 0x0052387c
static MEIffID g_id3DST = mmioFOURCC('3', 'D', 'S', 'T'); // name guessed

// GLOBAL: GRACHTEN 0x00523878
static MEIffID g_idAUST = mmioFOURCC('A', 'U', 'S', 'T'); // name guessed

// GLOBAL: GRACHTEN 0x00523874
static MEIffID g_idAUSS = mmioFOURCC('A', 'U', 'S', 'S'); // name guessed

// GLOBAL: GRACHTEN 0x00523870
static MEIffID g_idPTCL = mmioFOURCC('P', 'T', 'C', 'L'); // name guessed

// GLOBAL: GRACHTEN 0x0052386c
static MEIffID g_idTDBE = mmioFOURCC('T', 'D', 'B', 'E'); // name guessed

// GLOBAL: GRACHTEN 0x00523868
static MEIffID g_idNAME = mmioFOURCC('N', 'A', 'M', 'E'); // name guessed

// GLOBAL: GRACHTEN 0x00523864
static MEIffID g_idLIST = mmioFOURCC('L', 'I', 'S', 'T'); // name guessed

// GLOBAL: GRACHTEN 0x00523860
static MEIffID g_idITEM = mmioFOURCC('I', 'T', 'E', 'M'); // name guessed

// GLOBAL: GRACHTEN 0x0052385c
static MEIffID g_idPROP = mmioFOURCC('P', 'R', 'O', 'P'); // name guessed

// GLOBAL: GRACHTEN 0x00523858
static MEIffID g_idACOL = mmioFOURCC('A', 'C', 'O', 'L'); // name guessed

// GLOBAL: GRACHTEN 0x00523854
static MEIffID g_idDCOL = mmioFOURCC('D', 'C', 'O', 'L'); // name guessed

// GLOBAL: GRACHTEN 0x00523850
static MEIffID g_idSCOL = mmioFOURCC('S', 'C', 'O', 'L'); // name guessed

// GLOBAL: GRACHTEN 0x0052384c
static MEIffID g_idSLVL = mmioFOURCC('S', 'L', 'V', 'L'); // name guessed

// GLOBAL: GRACHTEN 0x00523848
static MEIffID g_idGLOS = mmioFOURCC('G', 'L', 'O', 'S'); // name guessed

// GLOBAL: GRACHTEN 0x00523844
static MEIffID g_idTEX = mmioFOURCC('T', 'E', 'X', ' '); // name guessed

// GLOBAL: GRACHTEN 0x00523840
static MEIffID g_idTEXA = mmioFOURCC('T', 'E', 'X', 'A'); // name guessed

// GLOBAL: GRACHTEN 0x0052383c
static MEIffID g_idTEXE = mmioFOURCC('T', 'E', 'X', 'E'); // name guessed

// GLOBAL: GRACHTEN 0x00523838
static MEIffID g_idALPH = mmioFOURCC('A', 'L', 'P', 'H'); // name guessed

// GLOBAL: GRACHTEN 0x00523834
static MEIffID g_idZRD = mmioFOURCC('Z', 'R', 'D', ' '); // name guessed

// GLOBAL: GRACHTEN 0x00523830
static MEIffID g_idZWR = mmioFOURCC('Z', 'W', 'R', ' '); // name guessed

// GLOBAL: GRACHTEN 0x0052382c
static MEIffID g_idSPHR = mmioFOURCC('S', 'P', 'H', 'R'); // name guessed

// GLOBAL: GRACHTEN 0x00523828
static MEIffID g_idSPHT = mmioFOURCC('S', 'P', 'H', 'T'); // name guessed

// GLOBAL: GRACHTEN 0x00523824
static MEIffID g_idDIM = mmioFOURCC('D', 'I', 'M', ' '); // name guessed

// GLOBAL: GRACHTEN 0x00523820
static MEIffID g_idMASS = mmioFOURCC('M', 'A', 'S', 'S'); // name guessed

// GLOBAL: GRACHTEN 0x0052381c
static MEIffID g_idELAS = mmioFOURCC('E', 'L', 'A', 'S'); // name guessed

// GLOBAL: GRACHTEN 0x00523818
static MEIffID g_idFRIC = mmioFOURCC('F', 'R', 'I', 'C'); // name guessed

// GLOBAL: GRACHTEN 0x00523814
static MEIffID g_idCDMP = mmioFOURCC('C', 'D', 'M', 'P'); // name guessed

// GLOBAL: GRACHTEN 0x00523810
static MEIffID g_idDMP = mmioFOURCC('D', 'M', 'P', ' '); // name guessed

// GLOBAL: GRACHTEN 0x0052380c
static MEIffID g_idFLAR = mmioFOURCC('F', 'L', 'A', 'R'); // name guessed

// GLOBAL: GRACHTEN 0x00523808
static MEIffID g_idSPRG = mmioFOURCC('S', 'P', 'R', 'G'); // name guessed

// GLOBAL: GRACHTEN 0x00523804
static MEIffID g_idDEST = mmioFOURCC('D', 'E', 'S', 'T'); // name guessed

// GLOBAL: GRACHTEN 0x00523800
static MEIffID g_idEMIS = mmioFOURCC('E', 'M', 'I', 'S'); // name guessed

// GLOBAL: GRACHTEN 0x005237fc
static MEIffID g_idLIFE = mmioFOURCC('L', 'I', 'F', 'E'); // name guessed

// GLOBAL: GRACHTEN 0x005237f8
static MEIffID g_idSPRD = mmioFOURCC('S', 'P', 'R', 'D'); // name guessed

// GLOBAL: GRACHTEN 0x005237f4
static MEIffID g_idSPEE = mmioFOURCC('S', 'P', 'E', 'E'); // name guessed

// GLOBAL: GRACHTEN 0x005237f0
static MEIffID g_idPLAN = mmioFOURCC('P', 'L', 'A', 'N'); // name guessed

// GLOBAL: GRACHTEN 0x005237ec
static MEIffID g_idISPD = mmioFOURCC('I', 'S', 'P', 'D'); // name guessed

// GLOBAL: GRACHTEN 0x005237e8
static MEIffID g_idACCL = mmioFOURCC('A', 'C', 'C', 'L'); // name guessed

// GLOBAL: GRACHTEN 0x005237e4
static MEIffID g_idLINE = mmioFOURCC('L', 'I', 'N', 'E'); // name guessed

// GLOBAL: GRACHTEN 0x005237e0
static MEIffID g_idRSPD = mmioFOURCC('R', 'S', 'P', 'D'); // name guessed

// GLOBAL: GRACHTEN 0x005237dc
static MEIffID g_idSSZE = mmioFOURCC('S', 'S', 'Z', 'E'); // name guessed

// GLOBAL: GRACHTEN 0x005237d8
static MEIffID g_idMSZE = mmioFOURCC('M', 'S', 'Z', 'E'); // name guessed

// GLOBAL: GRACHTEN 0x005237d4
static MEIffID g_idESZE = mmioFOURCC('E', 'S', 'Z', 'E'); // name guessed

// GLOBAL: GRACHTEN 0x005237d0
static MEIffID g_idSCOL2 = mmioFOURCC('S', 'C', 'O', 'L'); // name guessed

// GLOBAL: GRACHTEN 0x005237cc
static MEIffID g_idMCOL = mmioFOURCC('M', 'C', 'O', 'L'); // name guessed

// GLOBAL: GRACHTEN 0x005237c8
static MEIffID g_idECOL = mmioFOURCC('E', 'C', 'O', 'L'); // name guessed

// GLOBAL: GRACHTEN 0x005237c4
static MEIffID g_idANIT = mmioFOURCC('A', 'N', 'I', 'T'); // name guessed

// GLOBAL: GRACHTEN 0x005237c0
static MEIffID g_idANIT2 = mmioFOURCC('A', 'N', 'I', 'T'); // name guessed

// GLOBAL: GRACHTEN 0x005237bc
static MEIffID g_idLGT1 = mmioFOURCC('L', 'G', 'T', '1'); // name guessed

// GLOBAL: GRACHTEN 0x005237b8
static MEIffID g_idLGTA = mmioFOURCC('L', 'G', 'T', 'A'); // name guessed

// GLOBAL: GRACHTEN 0x005237b4
static MEIffID g_idREFL = mmioFOURCC('R', 'E', 'F', 'L'); // name guessed

// GLOBAL: GRACHTEN 0x005237b0
static MEIffID g_idMIPS = mmioFOURCC('M', 'I', 'P', 'S'); // name guessed

// GLOBAL: GRACHTEN 0x005237ac
static MEIffID g_idATES = mmioFOURCC('A', 'T', 'E', 'S'); // name guessed

// GLOBAL: GRACHTEN 0x005237a8
static MEIffID g_idATVL = mmioFOURCC('A', 'T', 'V', 'L'); // name guessed

// GLOBAL: GRACHTEN 0x005237a4
static MEIffID g_idWIND = mmioFOURCC('W', 'I', 'N', 'D'); // name guessed

// GLOBAL: GRACHTEN 0x005237a0
static MEIffID g_idSMOO = mmioFOURCC('S', 'M', 'O', 'O'); // name guessed

// GLOBAL: GRACHTEN 0x0052379c
static MEIffID g_idDFOG = mmioFOURCC('D', 'F', 'O', 'G'); // name guessed

// GLOBAL: GRACHTEN 0x00523798
static MEIffID g_idTEXF = mmioFOURCC('T', 'E', 'X', 'F'); // name guessed

inline double Square(double p_value) // name guessed
{
    return p_value * p_value;
}

// GLOBAL: GRACHTEN 0x00523794
static float g_unk0x523794 = Square(0.5f); // name guessed

// Ten degrees in radians, squared. The constant in the exe is only right to
// the last bit when this is worked out in double, so not with MEDegToRad.
// GLOBAL: GRACHTEN 0x00523790
static float g_unk0x523790 = Square(10.0 * 3.14159265358979 / 180.0); // name guessed

// Reads a PHYS group into p_navigator: starts from the body it has, takes
// what the DIM, MASS, ELAS and FRIC chunks give and sets the body with it;
// CDMP goes straight to 0x38 and 0x3c. names guessed
// FUNCTION: GRACHTEN 0x00493370
void ReadPhysics(CGameInfoParams& p_params, CGameInfoFile& p_file, MEPhysicsNavigator* p_navigator) // name guessed
{
    if (p_file.m_unk0x10 && p_file.m_unk0x04.m_id == g_idPHYS.m_id) {
        MEVector3 size = p_navigator->m_size; // name guessed
        MEVector3 friction = p_navigator->m_unk0x20; // name guessed
        float mass = p_navigator->GetMass(); // name guessed
        MEVector3 friction2; // name guessed
        friction2 = p_navigator->m_unk0x2c;
        float elasticity = p_navigator->GetUnk0x1c(); // name guessed
        if (p_file.NextChunk()) {
            do {
                CGameInfoFile chunk(p_params);
                if (chunk.m_unk0x04.m_id == g_idDIM.m_id) {
                    ReadParamValue(p_params, &size.m_x);
                    ReadParamValue(p_params, &size.m_y);
                    ReadParamValue(p_params, &size.m_z);
                }
                else if (chunk.m_unk0x04.m_id == g_idMASS.m_id) {
                    ReadParamValue(p_params, &mass);
                }
                else if (chunk.m_unk0x04.m_id == g_idELAS.m_id) {
                    ReadParamValue(p_params, &elasticity);
                }
                else if (chunk.m_unk0x04.m_id == g_idFRIC.m_id) {
                    ReadParamValue(p_params, &friction.m_x);
                    ReadParamValue(p_params, &friction.m_y);
                    ReadParamValue(p_params, &friction.m_z);
                    ReadParamValue(p_params, &friction2.m_x);
                    ReadParamValue(p_params, &friction2.m_y);
                    ReadParamValue(p_params, &friction2.m_z);
                }
                else if (chunk.m_unk0x04.m_id == g_idCDMP.m_id) {
                    float damping; // name guessed
                    float damping2; // name guessed
                    ReadParamValue(p_params, &damping);
                    ReadParamValue(p_params, &damping2);
                    p_navigator->SetDamping(damping, damping2);
                }
                chunk.Close();
            } while (p_file.NextChunk());
        }
        p_navigator->SetBody(size, mass, elasticity, friction, friction2);
    }
    p_file.Close();
}

// Saves a physics navigator's body: a PHYS group with the box size (DIM), the
// mass (MASS), 0x1c (ELAS), the two vectors 0x20 and 0x2c (FRIC) and 0x38 and
// 0x3c (CDMP). names guessed
// FUNCTION: GRACHTEN 0x00493540
void WritePhysics(CGameInfoParams& p_params, MEPhysicsNavigator* p_navigator) // name guessed
{
    CGameInfoChunk physics(p_params, g_idPHYS, true); // name guessed
    CGameInfoChunk dim(p_params, g_idDIM, false); // name guessed
    WriteParamValue(p_params, p_navigator->m_size.m_x);
    WriteParamValue(p_params, p_navigator->m_size.m_y);
    WriteParamValue(p_params, p_navigator->m_size.m_z);
    dim.End();
    CGameInfoChunk mass(p_params, g_idMASS, false); // name guessed
    WriteParamValue(p_params, p_navigator->GetMass());
    mass.End();
    CGameInfoChunk elasticity(p_params, g_idELAS, false); // name guessed
    WriteParamValue(p_params, p_navigator->GetUnk0x1c());
    elasticity.End();
    CGameInfoChunk friction(p_params, g_idFRIC, false); // name guessed
    WriteParamValue(p_params, p_navigator->m_unk0x20.m_x);
    WriteParamValue(p_params, p_navigator->m_unk0x20.m_y);
    WriteParamValue(p_params, p_navigator->m_unk0x20.m_z);
    WriteParamValue(p_params, p_navigator->m_unk0x2c.m_x);
    WriteParamValue(p_params, p_navigator->m_unk0x2c.m_y);
    WriteParamValue(p_params, p_navigator->m_unk0x2c.m_z);
    friction.End();
    CGameInfoChunk damping(p_params, g_idCDMP, false); // name guessed
    WriteParamValue(p_params, p_navigator->m_unk0x38);
    WriteParamValue(p_params, p_navigator->m_unk0x3c);
    damping.End();
    physics.End();
}
