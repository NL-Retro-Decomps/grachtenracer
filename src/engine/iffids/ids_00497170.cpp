#include "game/gameinfo.h"
#include "engine/mevertexbuffer.h"
#include "engine/mevertexindexbuffer.h"
#include <mmsystem.h> // mmioFOURCC; MEIffID comes from gameinfo.h

// One more copy of the chunk-ID list, for the globals at 0x00523adc down to
// 0x005239c8. Each source file that included the ID list got its own copy; the
// initializers here are at 0x00497170-0x004975c0. Which file's copy it is is
// not known; the vertex buffer reader below uses this copy and sits between
// the functions of engine/medefvertexbuffer.cpp, so it is probably that
// file's. The names are guesses, and `static` keeps the copies apart.

// GLOBAL: GRACHTEN 0x00523adc
static MEIffID g_idMDL = mmioFOURCC('M', 'D', 'L', ' '); // name guessed

// GLOBAL: GRACHTEN 0x00523ad8
static MEIffID g_idSMDL = mmioFOURCC('S', 'M', 'D', 'L'); // name guessed

// GLOBAL: GRACHTEN 0x00523ad4
static MEIffID g_idMESH = mmioFOURCC('M', 'E', 'S', 'H'); // name guessed

// GLOBAL: GRACHTEN 0x00523ad0
static MEIffID g_idMATR = mmioFOURCC('M', 'A', 'T', 'R'); // name guessed

// GLOBAL: GRACHTEN 0x00523acc
static MEIffID g_idVTXB = mmioFOURCC('V', 'T', 'X', 'B'); // name guessed

// GLOBAL: GRACHTEN 0x00523ac8
static MEIffID g_idVTIB = mmioFOURCC('V', 'T', 'I', 'B'); // name guessed

// GLOBAL: GRACHTEN 0x00523ac4
static MEIffID g_idSPLN = mmioFOURCC('S', 'P', 'L', 'N'); // name guessed

// GLOBAL: GRACHTEN 0x00523ac0
static MEIffID g_idPHYS = mmioFOURCC('P', 'H', 'Y', 'S'); // name guessed

// GLOBAL: GRACHTEN 0x00523abc
static MEIffID g_idFOG = mmioFOURCC('F', 'O', 'G', ' '); // name guessed

// GLOBAL: GRACHTEN 0x00523ab8
static MEIffID g_idAMBL = mmioFOURCC('A', 'M', 'B', 'L'); // name guessed

// GLOBAL: GRACHTEN 0x00523ab4
static MEIffID g_idDIRL = mmioFOURCC('D', 'I', 'R', 'L'); // name guessed

// GLOBAL: GRACHTEN 0x00523ab0
static MEIffID g_idLENS = mmioFOURCC('L', 'E', 'N', 'S'); // name guessed

// GLOBAL: GRACHTEN 0x00523aac
static MEIffID g_id3DST = mmioFOURCC('3', 'D', 'S', 'T'); // name guessed

// GLOBAL: GRACHTEN 0x00523aa8
static MEIffID g_idAUST = mmioFOURCC('A', 'U', 'S', 'T'); // name guessed

// GLOBAL: GRACHTEN 0x00523aa4
static MEIffID g_idAUSS = mmioFOURCC('A', 'U', 'S', 'S'); // name guessed

// GLOBAL: GRACHTEN 0x00523aa0
static MEIffID g_idPTCL = mmioFOURCC('P', 'T', 'C', 'L'); // name guessed

// GLOBAL: GRACHTEN 0x00523a9c
static MEIffID g_idTDBE = mmioFOURCC('T', 'D', 'B', 'E'); // name guessed

// GLOBAL: GRACHTEN 0x00523a98
static MEIffID g_idNAME = mmioFOURCC('N', 'A', 'M', 'E'); // name guessed

// GLOBAL: GRACHTEN 0x00523a94
static MEIffID g_idLIST = mmioFOURCC('L', 'I', 'S', 'T'); // name guessed

// GLOBAL: GRACHTEN 0x00523a90
static MEIffID g_idITEM = mmioFOURCC('I', 'T', 'E', 'M'); // name guessed

// GLOBAL: GRACHTEN 0x00523a8c
static MEIffID g_idPROP = mmioFOURCC('P', 'R', 'O', 'P'); // name guessed

// GLOBAL: GRACHTEN 0x00523a88
static MEIffID g_idACOL = mmioFOURCC('A', 'C', 'O', 'L'); // name guessed

// GLOBAL: GRACHTEN 0x00523a84
static MEIffID g_idDCOL = mmioFOURCC('D', 'C', 'O', 'L'); // name guessed

// GLOBAL: GRACHTEN 0x00523a80
static MEIffID g_idSCOL = mmioFOURCC('S', 'C', 'O', 'L'); // name guessed

// GLOBAL: GRACHTEN 0x00523a7c
static MEIffID g_idSLVL = mmioFOURCC('S', 'L', 'V', 'L'); // name guessed

// GLOBAL: GRACHTEN 0x00523a78
static MEIffID g_idGLOS = mmioFOURCC('G', 'L', 'O', 'S'); // name guessed

// GLOBAL: GRACHTEN 0x00523a74
static MEIffID g_idTEX = mmioFOURCC('T', 'E', 'X', ' '); // name guessed

// GLOBAL: GRACHTEN 0x00523a70
static MEIffID g_idTEXA = mmioFOURCC('T', 'E', 'X', 'A'); // name guessed

// GLOBAL: GRACHTEN 0x00523a6c
static MEIffID g_idTEXE = mmioFOURCC('T', 'E', 'X', 'E'); // name guessed

// GLOBAL: GRACHTEN 0x00523a68
static MEIffID g_idALPH = mmioFOURCC('A', 'L', 'P', 'H'); // name guessed

// GLOBAL: GRACHTEN 0x00523a64
static MEIffID g_idZRD = mmioFOURCC('Z', 'R', 'D', ' '); // name guessed

// GLOBAL: GRACHTEN 0x00523a60
static MEIffID g_idZWR = mmioFOURCC('Z', 'W', 'R', ' '); // name guessed

// GLOBAL: GRACHTEN 0x00523a5c
static MEIffID g_idSPHR = mmioFOURCC('S', 'P', 'H', 'R'); // name guessed

// GLOBAL: GRACHTEN 0x00523a58
static MEIffID g_idSPHT = mmioFOURCC('S', 'P', 'H', 'T'); // name guessed

// GLOBAL: GRACHTEN 0x00523a54
static MEIffID g_idDIM = mmioFOURCC('D', 'I', 'M', ' '); // name guessed

// GLOBAL: GRACHTEN 0x00523a50
static MEIffID g_idMASS = mmioFOURCC('M', 'A', 'S', 'S'); // name guessed

// GLOBAL: GRACHTEN 0x00523a4c
static MEIffID g_idELAS = mmioFOURCC('E', 'L', 'A', 'S'); // name guessed

// GLOBAL: GRACHTEN 0x00523a48
static MEIffID g_idFRIC = mmioFOURCC('F', 'R', 'I', 'C'); // name guessed

// GLOBAL: GRACHTEN 0x00523a44
static MEIffID g_idCDMP = mmioFOURCC('C', 'D', 'M', 'P'); // name guessed

// GLOBAL: GRACHTEN 0x00523a40
static MEIffID g_idDMP = mmioFOURCC('D', 'M', 'P', ' '); // name guessed

// GLOBAL: GRACHTEN 0x00523a3c
static MEIffID g_idFLAR = mmioFOURCC('F', 'L', 'A', 'R'); // name guessed

// GLOBAL: GRACHTEN 0x00523a38
static MEIffID g_idSPRG = mmioFOURCC('S', 'P', 'R', 'G'); // name guessed

// GLOBAL: GRACHTEN 0x00523a34
static MEIffID g_idDEST = mmioFOURCC('D', 'E', 'S', 'T'); // name guessed

// GLOBAL: GRACHTEN 0x00523a30
static MEIffID g_idEMIS = mmioFOURCC('E', 'M', 'I', 'S'); // name guessed

// GLOBAL: GRACHTEN 0x00523a2c
static MEIffID g_idLIFE = mmioFOURCC('L', 'I', 'F', 'E'); // name guessed

// GLOBAL: GRACHTEN 0x00523a28
static MEIffID g_idSPRD = mmioFOURCC('S', 'P', 'R', 'D'); // name guessed

// GLOBAL: GRACHTEN 0x00523a24
static MEIffID g_idSPEE = mmioFOURCC('S', 'P', 'E', 'E'); // name guessed

// GLOBAL: GRACHTEN 0x00523a20
static MEIffID g_idPLAN = mmioFOURCC('P', 'L', 'A', 'N'); // name guessed

// GLOBAL: GRACHTEN 0x00523a1c
static MEIffID g_idISPD = mmioFOURCC('I', 'S', 'P', 'D'); // name guessed

// GLOBAL: GRACHTEN 0x00523a18
static MEIffID g_idACCL = mmioFOURCC('A', 'C', 'C', 'L'); // name guessed

// GLOBAL: GRACHTEN 0x00523a14
static MEIffID g_idLINE = mmioFOURCC('L', 'I', 'N', 'E'); // name guessed

// GLOBAL: GRACHTEN 0x00523a10
static MEIffID g_idRSPD = mmioFOURCC('R', 'S', 'P', 'D'); // name guessed

// GLOBAL: GRACHTEN 0x00523a0c
static MEIffID g_idSSZE = mmioFOURCC('S', 'S', 'Z', 'E'); // name guessed

// GLOBAL: GRACHTEN 0x00523a08
static MEIffID g_idMSZE = mmioFOURCC('M', 'S', 'Z', 'E'); // name guessed

// GLOBAL: GRACHTEN 0x00523a04
static MEIffID g_idESZE = mmioFOURCC('E', 'S', 'Z', 'E'); // name guessed

// GLOBAL: GRACHTEN 0x00523a00
static MEIffID g_idSCOL2 = mmioFOURCC('S', 'C', 'O', 'L'); // name guessed

// GLOBAL: GRACHTEN 0x005239fc
static MEIffID g_idMCOL = mmioFOURCC('M', 'C', 'O', 'L'); // name guessed

// GLOBAL: GRACHTEN 0x005239f8
static MEIffID g_idECOL = mmioFOURCC('E', 'C', 'O', 'L'); // name guessed

// GLOBAL: GRACHTEN 0x005239f4
static MEIffID g_idANIT = mmioFOURCC('A', 'N', 'I', 'T'); // name guessed

// GLOBAL: GRACHTEN 0x005239f0
static MEIffID g_idANIT2 = mmioFOURCC('A', 'N', 'I', 'T'); // name guessed

// GLOBAL: GRACHTEN 0x005239ec
static MEIffID g_idLGT1 = mmioFOURCC('L', 'G', 'T', '1'); // name guessed

// GLOBAL: GRACHTEN 0x005239e8
static MEIffID g_idLGTA = mmioFOURCC('L', 'G', 'T', 'A'); // name guessed

// GLOBAL: GRACHTEN 0x005239e4
static MEIffID g_idREFL = mmioFOURCC('R', 'E', 'F', 'L'); // name guessed

// GLOBAL: GRACHTEN 0x005239e0
static MEIffID g_idMIPS = mmioFOURCC('M', 'I', 'P', 'S'); // name guessed

// GLOBAL: GRACHTEN 0x005239dc
static MEIffID g_idATES = mmioFOURCC('A', 'T', 'E', 'S'); // name guessed

// GLOBAL: GRACHTEN 0x005239d8
static MEIffID g_idATVL = mmioFOURCC('A', 'T', 'V', 'L'); // name guessed

// GLOBAL: GRACHTEN 0x005239d4
static MEIffID g_idWIND = mmioFOURCC('W', 'I', 'N', 'D'); // name guessed

// GLOBAL: GRACHTEN 0x005239d0
static MEIffID g_idSMOO = mmioFOURCC('S', 'M', 'O', 'O'); // name guessed

// GLOBAL: GRACHTEN 0x005239cc
static MEIffID g_idDFOG = mmioFOURCC('D', 'F', 'O', 'G'); // name guessed

// GLOBAL: GRACHTEN 0x005239c8
static MEIffID g_idTEXF = mmioFOURCC('T', 'E', 'X', 'F'); // name guessed

// The reader inlines these two. names guessed
inline void ReadParamValue(CGameInfoParams& p_params, MEVector3& p_vector)
{
    ReadParamValue(p_params, &p_vector.m_x);
    ReadParamValue(p_params, &p_vector.m_y);
    ReadParamValue(p_params, &p_vector.m_z);
}

inline void ReadParamValue(CGameInfoParams& p_params, MEColor& p_color)
{
    ReadParamByte(p_params, &p_color.m_red);
    ReadParamByte(p_params, &p_color.m_green);
    ReadParamByte(p_params, &p_color.m_blue);
    ReadParamByte(p_params, &p_color.m_alpha);
}

// Reads a VTXB chunk into p_buffer: the vertex count, then each vertex as
// text, or all of them as raw bytes from a binary file. names guessed
// FUNCTION: GRACHTEN 0x00497710
void ReadVertexBuffer(CGameInfoParams& p_params, CGameInfoFile& p_file, MERefPtr<MEVertexBuffer>* p_buffer) // name guessed
{
    if (!p_file.m_unk0x10 && p_file.m_unk0x04.m_id == g_idVTXB.m_id) {
        long count; // name guessed
        ReadParamLong(p_params, &count);
        MEVertexBuffer* buffer = MECreateVertexBuffer(count, true); // name guessed
        if (p_buffer->m_ptr != buffer) {
            if (p_buffer->m_ptr) {
                p_buffer->m_ptr->ReleaseCount();
                p_buffer->m_ptr = NULL;
            }
            p_buffer->m_ptr = buffer;
            if (buffer) {
                buffer->AddRef();
            }
        }
        if (count > 0) {
            (*p_buffer)->VTable0x0c(6);
            if (!p_params.m_unk0x0c) {
                for (int i = 0; i < count; i++) {
                    MEVertex& vertex = (*p_buffer)->m_vertices[i]; // name guessed
                    ReadParamValue(p_params, vertex.m_position);
                    ReadParamValue(p_params, vertex.m_normal);
                    ReadParamValue(p_params, vertex.m_color);
                    float* texCoord = vertex.m_texCoord; // name guessed
                    ReadParamValue(p_params, &texCoord[0]);
                    ReadParamValue(p_params, &texCoord[1]);
                }
            }
            else {
                ReadParamBytes(p_params, (*p_buffer)->m_vertices, count * sizeof(MEVertex));
            }
            (*p_buffer)->VTable0x10();
        }
    }
    p_file.Close();
}

// Reads a VTIB chunk into p_buffer: the index count, then the indices as
// text, or all of them as raw bytes from a binary file. names guessed
// 30.77%: the original inlines the constructor but calls SetCount
// (0x00497a70); ours inlines both, also with inline_depth(1).
// FUNCTION: GRACHTEN 0x00497af0
void ReadIndexBuffer(CGameInfoParams& p_params, CGameInfoFile& p_file, MERefPtr<MEVertexIndexBuffer>* p_buffer) // name guessed
{
    if (!p_file.m_unk0x10 && p_file.m_unk0x04.m_id == g_idVTIB.m_id) {
        long count; // name guessed
        ReadParamLong(p_params, &count);
        MEVertexIndexBuffer* buffer = new MEVertexIndexBuffer(count); // name guessed
        if (p_buffer->m_ptr != buffer) {
            if (p_buffer->m_ptr) {
                p_buffer->m_ptr->ReleaseCount();
                p_buffer->m_ptr = NULL;
            }
            p_buffer->m_ptr = buffer;
            if (buffer) {
                buffer->AddRef();
            }
        }
        if (count > 0) {
            if (!p_params.m_unk0x0c) {
                for (int i = 0; i < count; i++) {
                    ReadParamShort(p_params, &(*p_buffer)->m_indices[i]);
                }
            }
            else {
                ReadParamBytes(p_params, (*p_buffer)->m_indices, count * sizeof(WORD));
            }
        }
    }
    p_file.Close();
}
