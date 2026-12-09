#include "game/gameinfo.h"
#include "engine/mematerial.h"
#include "engine/meutil.h"
#include "game/menu.h" // CMenuControlHolder
#include <mmsystem.h> // mmioFOURCC; MEIffID comes from gameinfo.h

// One more copy of the chunk-ID list, for the globals at 0x00522d30 down to
// 0x00522c1c. Each source file that included the ID list got its own copy; the
// initializers here are at 0x004751f0-0x00475640, right before MEMaterial's
// code, so it is probably mematerial.cpp's copy; the material save function
// (0x004768f0) uses it and is written at the end. The names are guesses, and `static` keeps the copies apart.

// GLOBAL: GRACHTEN 0x00522d30
static MEIffID g_idMDL = mmioFOURCC('M', 'D', 'L', ' '); // name guessed

// GLOBAL: GRACHTEN 0x00522d2c
static MEIffID g_idSMDL = mmioFOURCC('S', 'M', 'D', 'L'); // name guessed

// GLOBAL: GRACHTEN 0x00522d28
static MEIffID g_idMESH = mmioFOURCC('M', 'E', 'S', 'H'); // name guessed

// GLOBAL: GRACHTEN 0x00522d24
static MEIffID g_idMATR = mmioFOURCC('M', 'A', 'T', 'R'); // name guessed

// GLOBAL: GRACHTEN 0x00522d20
static MEIffID g_idVTXB = mmioFOURCC('V', 'T', 'X', 'B'); // name guessed

// GLOBAL: GRACHTEN 0x00522d1c
static MEIffID g_idVTIB = mmioFOURCC('V', 'T', 'I', 'B'); // name guessed

// GLOBAL: GRACHTEN 0x00522d18
static MEIffID g_idSPLN = mmioFOURCC('S', 'P', 'L', 'N'); // name guessed

// GLOBAL: GRACHTEN 0x00522d14
static MEIffID g_idPHYS = mmioFOURCC('P', 'H', 'Y', 'S'); // name guessed

// GLOBAL: GRACHTEN 0x00522d10
static MEIffID g_idFOG = mmioFOURCC('F', 'O', 'G', ' '); // name guessed

// GLOBAL: GRACHTEN 0x00522d0c
static MEIffID g_idAMBL = mmioFOURCC('A', 'M', 'B', 'L'); // name guessed

// GLOBAL: GRACHTEN 0x00522d08
static MEIffID g_idDIRL = mmioFOURCC('D', 'I', 'R', 'L'); // name guessed

// GLOBAL: GRACHTEN 0x00522d04
static MEIffID g_idLENS = mmioFOURCC('L', 'E', 'N', 'S'); // name guessed

// GLOBAL: GRACHTEN 0x00522d00
static MEIffID g_id3DST = mmioFOURCC('3', 'D', 'S', 'T'); // name guessed

// GLOBAL: GRACHTEN 0x00522cfc
static MEIffID g_idAUST = mmioFOURCC('A', 'U', 'S', 'T'); // name guessed

// GLOBAL: GRACHTEN 0x00522cf8
static MEIffID g_idAUSS = mmioFOURCC('A', 'U', 'S', 'S'); // name guessed

// GLOBAL: GRACHTEN 0x00522cf4
static MEIffID g_idPTCL = mmioFOURCC('P', 'T', 'C', 'L'); // name guessed

// GLOBAL: GRACHTEN 0x00522cf0
static MEIffID g_idTDBE = mmioFOURCC('T', 'D', 'B', 'E'); // name guessed

// GLOBAL: GRACHTEN 0x00522cec
static MEIffID g_idNAME = mmioFOURCC('N', 'A', 'M', 'E'); // name guessed

// GLOBAL: GRACHTEN 0x00522ce8
static MEIffID g_idLIST = mmioFOURCC('L', 'I', 'S', 'T'); // name guessed

// GLOBAL: GRACHTEN 0x00522ce4
static MEIffID g_idITEM = mmioFOURCC('I', 'T', 'E', 'M'); // name guessed

// GLOBAL: GRACHTEN 0x00522ce0
static MEIffID g_idPROP = mmioFOURCC('P', 'R', 'O', 'P'); // name guessed

// GLOBAL: GRACHTEN 0x00522cdc
static MEIffID g_idACOL = mmioFOURCC('A', 'C', 'O', 'L'); // name guessed

// GLOBAL: GRACHTEN 0x00522cd8
static MEIffID g_idDCOL = mmioFOURCC('D', 'C', 'O', 'L'); // name guessed

// GLOBAL: GRACHTEN 0x00522cd4
static MEIffID g_idSCOL = mmioFOURCC('S', 'C', 'O', 'L'); // name guessed

// GLOBAL: GRACHTEN 0x00522cd0
static MEIffID g_idSLVL = mmioFOURCC('S', 'L', 'V', 'L'); // name guessed

// GLOBAL: GRACHTEN 0x00522ccc
static MEIffID g_idGLOS = mmioFOURCC('G', 'L', 'O', 'S'); // name guessed

// GLOBAL: GRACHTEN 0x00522cc8
static MEIffID g_idTEX = mmioFOURCC('T', 'E', 'X', ' '); // name guessed

// GLOBAL: GRACHTEN 0x00522cc4
static MEIffID g_idTEXA = mmioFOURCC('T', 'E', 'X', 'A'); // name guessed

// GLOBAL: GRACHTEN 0x00522cc0
static MEIffID g_idTEXE = mmioFOURCC('T', 'E', 'X', 'E'); // name guessed

// GLOBAL: GRACHTEN 0x00522cbc
static MEIffID g_idALPH = mmioFOURCC('A', 'L', 'P', 'H'); // name guessed

// GLOBAL: GRACHTEN 0x00522cb8
static MEIffID g_idZRD = mmioFOURCC('Z', 'R', 'D', ' '); // name guessed

// GLOBAL: GRACHTEN 0x00522cb4
static MEIffID g_idZWR = mmioFOURCC('Z', 'W', 'R', ' '); // name guessed

// GLOBAL: GRACHTEN 0x00522cb0
static MEIffID g_idSPHR = mmioFOURCC('S', 'P', 'H', 'R'); // name guessed

// GLOBAL: GRACHTEN 0x00522cac
static MEIffID g_idSPHT = mmioFOURCC('S', 'P', 'H', 'T'); // name guessed

// GLOBAL: GRACHTEN 0x00522ca8
static MEIffID g_idDIM = mmioFOURCC('D', 'I', 'M', ' '); // name guessed

// GLOBAL: GRACHTEN 0x00522ca4
static MEIffID g_idMASS = mmioFOURCC('M', 'A', 'S', 'S'); // name guessed

// GLOBAL: GRACHTEN 0x00522ca0
static MEIffID g_idELAS = mmioFOURCC('E', 'L', 'A', 'S'); // name guessed

// GLOBAL: GRACHTEN 0x00522c9c
static MEIffID g_idFRIC = mmioFOURCC('F', 'R', 'I', 'C'); // name guessed

// GLOBAL: GRACHTEN 0x00522c98
static MEIffID g_idCDMP = mmioFOURCC('C', 'D', 'M', 'P'); // name guessed

// GLOBAL: GRACHTEN 0x00522c94
static MEIffID g_idDMP = mmioFOURCC('D', 'M', 'P', ' '); // name guessed

// GLOBAL: GRACHTEN 0x00522c90
static MEIffID g_idFLAR = mmioFOURCC('F', 'L', 'A', 'R'); // name guessed

// GLOBAL: GRACHTEN 0x00522c8c
static MEIffID g_idSPRG = mmioFOURCC('S', 'P', 'R', 'G'); // name guessed

// GLOBAL: GRACHTEN 0x00522c88
static MEIffID g_idDEST = mmioFOURCC('D', 'E', 'S', 'T'); // name guessed

// GLOBAL: GRACHTEN 0x00522c84
static MEIffID g_idEMIS = mmioFOURCC('E', 'M', 'I', 'S'); // name guessed

// GLOBAL: GRACHTEN 0x00522c80
static MEIffID g_idLIFE = mmioFOURCC('L', 'I', 'F', 'E'); // name guessed

// GLOBAL: GRACHTEN 0x00522c7c
static MEIffID g_idSPRD = mmioFOURCC('S', 'P', 'R', 'D'); // name guessed

// GLOBAL: GRACHTEN 0x00522c78
static MEIffID g_idSPEE = mmioFOURCC('S', 'P', 'E', 'E'); // name guessed

// GLOBAL: GRACHTEN 0x00522c74
static MEIffID g_idPLAN = mmioFOURCC('P', 'L', 'A', 'N'); // name guessed

// GLOBAL: GRACHTEN 0x00522c70
static MEIffID g_idISPD = mmioFOURCC('I', 'S', 'P', 'D'); // name guessed

// GLOBAL: GRACHTEN 0x00522c6c
static MEIffID g_idACCL = mmioFOURCC('A', 'C', 'C', 'L'); // name guessed

// GLOBAL: GRACHTEN 0x00522c68
static MEIffID g_idLINE = mmioFOURCC('L', 'I', 'N', 'E'); // name guessed

// GLOBAL: GRACHTEN 0x00522c64
static MEIffID g_idRSPD = mmioFOURCC('R', 'S', 'P', 'D'); // name guessed

// GLOBAL: GRACHTEN 0x00522c60
static MEIffID g_idSSZE = mmioFOURCC('S', 'S', 'Z', 'E'); // name guessed

// GLOBAL: GRACHTEN 0x00522c5c
static MEIffID g_idMSZE = mmioFOURCC('M', 'S', 'Z', 'E'); // name guessed

// GLOBAL: GRACHTEN 0x00522c58
static MEIffID g_idESZE = mmioFOURCC('E', 'S', 'Z', 'E'); // name guessed

// GLOBAL: GRACHTEN 0x00522c54
static MEIffID g_idSCOL2 = mmioFOURCC('S', 'C', 'O', 'L'); // name guessed

// GLOBAL: GRACHTEN 0x00522c50
static MEIffID g_idMCOL = mmioFOURCC('M', 'C', 'O', 'L'); // name guessed

// GLOBAL: GRACHTEN 0x00522c4c
static MEIffID g_idECOL = mmioFOURCC('E', 'C', 'O', 'L'); // name guessed

// GLOBAL: GRACHTEN 0x00522c48
static MEIffID g_idANIT = mmioFOURCC('A', 'N', 'I', 'T'); // name guessed

// GLOBAL: GRACHTEN 0x00522c44
static MEIffID g_idANIT2 = mmioFOURCC('A', 'N', 'I', 'T'); // name guessed

// GLOBAL: GRACHTEN 0x00522c40
static MEIffID g_idLGT1 = mmioFOURCC('L', 'G', 'T', '1'); // name guessed

// GLOBAL: GRACHTEN 0x00522c3c
static MEIffID g_idLGTA = mmioFOURCC('L', 'G', 'T', 'A'); // name guessed

// GLOBAL: GRACHTEN 0x00522c38
static MEIffID g_idREFL = mmioFOURCC('R', 'E', 'F', 'L'); // name guessed

// GLOBAL: GRACHTEN 0x00522c34
static MEIffID g_idMIPS = mmioFOURCC('M', 'I', 'P', 'S'); // name guessed

// GLOBAL: GRACHTEN 0x00522c30
static MEIffID g_idATES = mmioFOURCC('A', 'T', 'E', 'S'); // name guessed

// GLOBAL: GRACHTEN 0x00522c2c
static MEIffID g_idATVL = mmioFOURCC('A', 'T', 'V', 'L'); // name guessed

// GLOBAL: GRACHTEN 0x00522c28
static MEIffID g_idWIND = mmioFOURCC('W', 'I', 'N', 'D'); // name guessed

// GLOBAL: GRACHTEN 0x00522c24
static MEIffID g_idSMOO = mmioFOURCC('S', 'M', 'O', 'O'); // name guessed

// GLOBAL: GRACHTEN 0x00522c20
static MEIffID g_idDFOG = mmioFOURCC('D', 'F', 'O', 'G'); // name guessed

// GLOBAL: GRACHTEN 0x00522c1c
static MEIffID g_idTEXF = mmioFOURCC('T', 'E', 'X', 'F'); // name guessed

void WriteParamColor(CGameInfoParams& p_params, const MEColor& p_color);
inline void WriteChunk(CGameInfoParams& p_params, const MEIffID& p_id, const bool& p_value);

// One chunk with one value. The material save function writes every chunk
// through these; VC6 inlines all of them there but the last, whose
// out-of-line copy is 0x00477d50. The values come by reference: the field's
// address is worked out before the chunk is opened, its value read after.
// names guessed
inline void WriteChunk(CGameInfoParams& p_params, const MEIffID& p_id, const MEColor& p_value)
{
    CGameInfoChunk chunk(p_params, p_id, false); // name guessed
    WriteParamColor(p_params, p_value);
    chunk.End();
}

inline void WriteChunk(CGameInfoParams& p_params, const MEIffID& p_id, const float& p_value)
{
    CGameInfoChunk chunk(p_params, p_id, false);
    WriteParamValue(p_params, p_value);
    chunk.End();
}

inline void WriteChunk(CGameInfoParams& p_params, const MEIffID& p_id, const int& p_value)
{
    CGameInfoChunk chunk(p_params, p_id, false);
    WriteParamInt(p_params, p_value);
    chunk.End();
}

inline void WriteChunk(CGameInfoParams& p_params, const MEIffID& p_id, const long& p_value)
{
    CGameInfoChunk chunk(p_params, p_id, false);
    WriteParamLong(p_params, p_value);
    chunk.End();
}

inline void WriteChunk(CGameInfoParams& p_params, const MEIffID& p_id, const CString& p_value)
{
    CGameInfoChunk chunk(p_params, p_id, false);
    WriteParamString(p_params, p_value);
    chunk.End();
}

// Saves a material: a MATR group with its colours, the shine, the flags, the
// file names of its two textures and the rest of its settings. The texture
// names reach the material through the exe's one copy of a one-instruction
// pointer getter (0x0042bc20), shared with CMenuControlHolder::Get and
// CString's conversion; our linker keeps such copies apart, so the cast to
// that holder is ours, as in MEDebugPrint. Every chunk goes through an inline
// WriteChunk; VC6 stops inlining at the last one (DFOG). names guessed
// FUNCTION: GRACHTEN 0x004768f0
void WriteMaterial(CGameInfoParams& p_params, MERefPtr<MEMaterial>* p_material) // name guessed
{
    if (p_material->m_ptr) {
        CGameInfoChunk group(p_params, g_idMATR, true); // name guessed
        WriteChunk(p_params, g_idACOL, (*p_material)->m_unk0x08);
        WriteChunk(p_params, g_idDCOL, (*p_material)->m_unk0x0c);
        WriteChunk(p_params, g_idSCOL, (*p_material)->m_unk0x10);
        WriteChunk(p_params, g_idSLVL, (*p_material)->m_unk0x14);
        WriteChunk(p_params, g_idGLOS, (*p_material)->m_unk0x18);
        WriteChunk(p_params, g_idANIT2, (*p_material)->m_unk0x1c);
        WriteChunk(p_params, g_idLGT1, (*p_material)->m_unk0x1d);
        WriteChunk(p_params, g_idLGTA, (*p_material)->m_unk0x1e);
        WriteChunk(p_params, g_idTEX, MEGetFileName(((MEMaterial*) ((CMenuControlHolder*) p_material)->Get())->m_unk0x20));
        WriteChunk(p_params, g_idTEXA, MEGetFileName(((MEMaterial*) ((CMenuControlHolder*) p_material)->Get())->m_unk0x24));
        WriteChunk(p_params, g_idTEXE, (*p_material)->m_unk0x28);
        WriteChunk(p_params, g_idALPH, (*p_material)->m_unk0x2c);
        WriteChunk(p_params, g_idREFL, (*p_material)->m_unk0x38);
        WriteChunk(p_params, g_idMIPS, (*p_material)->m_unk0x30);
        WriteChunk(p_params, g_idZRD, (*p_material)->m_unk0x39);
        WriteChunk(p_params, g_idZWR, (*p_material)->m_unk0x3a);
        WriteChunk(p_params, g_idATES, (*p_material)->m_unk0x3b);
        WriteChunk(p_params, g_idATVL, (*p_material)->m_unk0x3c);
        WriteChunk(p_params, g_idWIND, (*p_material)->m_unk0x44);
        WriteChunk(p_params, g_idSMOO, (*p_material)->m_unk0x48);
        WriteChunk(p_params, g_idDFOG, (*p_material)->m_unk0x40);
        group.End();
    }
}

// The material reader (ReadMaterial, 0x00476570, not decompiled yet) reads a
// few chunks through these: they read the value only when the file is on the
// chunk p_id names. The reader calls the three out of line. names guessed
// FUNCTION: GRACHTEN 0x00477cc0
void ReadParamValueIf(CGameInfoParams& p_params, CGameInfoFile& p_file,
                      const MEIffID& p_id, float* p_out) // name guessed
{
    if (p_file.m_unk0x04.m_id == p_id.m_id) {
        ReadParamValue(p_params, p_out);
    }
}

// FUNCTION: GRACHTEN 0x00477cf0
void ReadParamBoolIf(CGameInfoParams& p_params, CGameInfoFile& p_file,
                     const MEIffID& p_id, bool* p_out) // name guessed
{
    if (p_file.m_unk0x04.m_id == p_id.m_id) {
        ReadParamBool(p_params, p_out);
    }
}

// FUNCTION: GRACHTEN 0x00477d20
void ReadParamULongIf(CGameInfoParams& p_params, CGameInfoFile& p_file,
                      const MEIffID& p_id, unsigned long* p_out) // name guessed
{
    if (p_file.m_unk0x04.m_id == p_id.m_id) {
        ReadParamULong(p_params, p_out);
    }
}

// FUNCTION: GRACHTEN 0x00477d50
inline void WriteChunk(CGameInfoParams& p_params, const MEIffID& p_id, const bool& p_value)
{
    CGameInfoChunk chunk(p_params, p_id, false);
    WriteParamByte(p_params, p_value);
    chunk.End();
}

// A colour as four numbers, the reader that goes with WriteParamColor below:
// red, green, blue and alpha, in that order. name guessed
// FUNCTION: GRACHTEN 0x00477e90
void ReadParamColor(CGameInfoParams& p_params, MEColor* p_color) // name guessed
{
    ReadParamByte(p_params, &p_color->m_red);
    ReadParamByte(p_params, &p_color->m_green);
    ReadParamByte(p_params, &p_color->m_blue);
    ReadParamByte(p_params, &p_color->m_alpha);
}

// A colour as four numbers: red, green, blue and alpha. name guessed
// FUNCTION: GRACHTEN 0x00477ed0
void WriteParamColor(CGameInfoParams& p_params, const MEColor& p_color) // name guessed
{
    WriteParamUByte(p_params, p_color.m_red);
    WriteParamUByte(p_params, p_color.m_green);
    WriteParamUByte(p_params, p_color.m_blue);
    WriteParamUByte(p_params, p_color.m_alpha);
}
