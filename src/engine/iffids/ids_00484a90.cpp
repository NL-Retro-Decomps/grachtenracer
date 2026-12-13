#include "game/gameinfo.h"
#include "engine/mecontrol.h"
#include "engine/mematerial.h"
#include "engine/me3dapi.h" // ReadMaterial
#include <mmsystem.h> // mmioFOURCC; MEIffID comes from gameinfo.h

// One more copy of the chunk-ID list, for the globals at 0x00523430 down to
// 0x0052331c. Each source file that included the ID list got its own copy; the
// initializers here are at 0x00484a90-0x00484ee0. VC6 puts a global's
// initializer where the global is defined, so this is the copy of the file
// whose code follows: the lens flare control's (0x00485010 on). Its save
// function (0x004854a0) uses it and is written at the end. The names are
// guesses, and `static` keeps the copies apart.

// GLOBAL: GRACHTEN 0x00523430
static MEIffID g_idMDL = mmioFOURCC('M', 'D', 'L', ' '); // name guessed

// GLOBAL: GRACHTEN 0x0052342c
static MEIffID g_idSMDL = mmioFOURCC('S', 'M', 'D', 'L'); // name guessed

// GLOBAL: GRACHTEN 0x00523428
static MEIffID g_idMESH = mmioFOURCC('M', 'E', 'S', 'H'); // name guessed

// GLOBAL: GRACHTEN 0x00523424
static MEIffID g_idMATR = mmioFOURCC('M', 'A', 'T', 'R'); // name guessed

// GLOBAL: GRACHTEN 0x00523420
static MEIffID g_idVTXB = mmioFOURCC('V', 'T', 'X', 'B'); // name guessed

// GLOBAL: GRACHTEN 0x0052341c
static MEIffID g_idVTIB = mmioFOURCC('V', 'T', 'I', 'B'); // name guessed

// GLOBAL: GRACHTEN 0x00523418
static MEIffID g_idSPLN = mmioFOURCC('S', 'P', 'L', 'N'); // name guessed

// GLOBAL: GRACHTEN 0x00523414
static MEIffID g_idPHYS = mmioFOURCC('P', 'H', 'Y', 'S'); // name guessed

// GLOBAL: GRACHTEN 0x00523410
static MEIffID g_idFOG = mmioFOURCC('F', 'O', 'G', ' '); // name guessed

// GLOBAL: GRACHTEN 0x0052340c
static MEIffID g_idAMBL = mmioFOURCC('A', 'M', 'B', 'L'); // name guessed

// GLOBAL: GRACHTEN 0x00523408
static MEIffID g_idDIRL = mmioFOURCC('D', 'I', 'R', 'L'); // name guessed

// GLOBAL: GRACHTEN 0x00523404
static MEIffID g_idLENS = mmioFOURCC('L', 'E', 'N', 'S'); // name guessed

// GLOBAL: GRACHTEN 0x00523400
static MEIffID g_id3DST = mmioFOURCC('3', 'D', 'S', 'T'); // name guessed

// GLOBAL: GRACHTEN 0x005233fc
static MEIffID g_idAUST = mmioFOURCC('A', 'U', 'S', 'T'); // name guessed

// GLOBAL: GRACHTEN 0x005233f8
static MEIffID g_idAUSS = mmioFOURCC('A', 'U', 'S', 'S'); // name guessed

// GLOBAL: GRACHTEN 0x005233f4
static MEIffID g_idPTCL = mmioFOURCC('P', 'T', 'C', 'L'); // name guessed

// GLOBAL: GRACHTEN 0x005233f0
static MEIffID g_idTDBE = mmioFOURCC('T', 'D', 'B', 'E'); // name guessed

// GLOBAL: GRACHTEN 0x005233ec
static MEIffID g_idNAME = mmioFOURCC('N', 'A', 'M', 'E'); // name guessed

// GLOBAL: GRACHTEN 0x005233e8
static MEIffID g_idLIST = mmioFOURCC('L', 'I', 'S', 'T'); // name guessed

// GLOBAL: GRACHTEN 0x005233e4
static MEIffID g_idITEM = mmioFOURCC('I', 'T', 'E', 'M'); // name guessed

// GLOBAL: GRACHTEN 0x005233e0
static MEIffID g_idPROP = mmioFOURCC('P', 'R', 'O', 'P'); // name guessed

// GLOBAL: GRACHTEN 0x005233dc
static MEIffID g_idACOL = mmioFOURCC('A', 'C', 'O', 'L'); // name guessed

// GLOBAL: GRACHTEN 0x005233d8
static MEIffID g_idDCOL = mmioFOURCC('D', 'C', 'O', 'L'); // name guessed

// GLOBAL: GRACHTEN 0x005233d4
static MEIffID g_idSCOL = mmioFOURCC('S', 'C', 'O', 'L'); // name guessed

// GLOBAL: GRACHTEN 0x005233d0
static MEIffID g_idSLVL = mmioFOURCC('S', 'L', 'V', 'L'); // name guessed

// GLOBAL: GRACHTEN 0x005233cc
static MEIffID g_idGLOS = mmioFOURCC('G', 'L', 'O', 'S'); // name guessed

// GLOBAL: GRACHTEN 0x005233c8
static MEIffID g_idTEX = mmioFOURCC('T', 'E', 'X', ' '); // name guessed

// GLOBAL: GRACHTEN 0x005233c4
static MEIffID g_idTEXA = mmioFOURCC('T', 'E', 'X', 'A'); // name guessed

// GLOBAL: GRACHTEN 0x005233c0
static MEIffID g_idTEXE = mmioFOURCC('T', 'E', 'X', 'E'); // name guessed

// GLOBAL: GRACHTEN 0x005233bc
static MEIffID g_idALPH = mmioFOURCC('A', 'L', 'P', 'H'); // name guessed

// GLOBAL: GRACHTEN 0x005233b8
static MEIffID g_idZRD = mmioFOURCC('Z', 'R', 'D', ' '); // name guessed

// GLOBAL: GRACHTEN 0x005233b4
static MEIffID g_idZWR = mmioFOURCC('Z', 'W', 'R', ' '); // name guessed

// GLOBAL: GRACHTEN 0x005233b0
static MEIffID g_idSPHR = mmioFOURCC('S', 'P', 'H', 'R'); // name guessed

// GLOBAL: GRACHTEN 0x005233ac
static MEIffID g_idSPHT = mmioFOURCC('S', 'P', 'H', 'T'); // name guessed

// GLOBAL: GRACHTEN 0x005233a8
static MEIffID g_idDIM = mmioFOURCC('D', 'I', 'M', ' '); // name guessed

// GLOBAL: GRACHTEN 0x005233a4
static MEIffID g_idMASS = mmioFOURCC('M', 'A', 'S', 'S'); // name guessed

// GLOBAL: GRACHTEN 0x005233a0
static MEIffID g_idELAS = mmioFOURCC('E', 'L', 'A', 'S'); // name guessed

// GLOBAL: GRACHTEN 0x0052339c
static MEIffID g_idFRIC = mmioFOURCC('F', 'R', 'I', 'C'); // name guessed

// GLOBAL: GRACHTEN 0x00523398
static MEIffID g_idCDMP = mmioFOURCC('C', 'D', 'M', 'P'); // name guessed

// GLOBAL: GRACHTEN 0x00523394
static MEIffID g_idDMP = mmioFOURCC('D', 'M', 'P', ' '); // name guessed

// GLOBAL: GRACHTEN 0x00523390
static MEIffID g_idFLAR = mmioFOURCC('F', 'L', 'A', 'R'); // name guessed

// GLOBAL: GRACHTEN 0x0052338c
static MEIffID g_idSPRG = mmioFOURCC('S', 'P', 'R', 'G'); // name guessed

// GLOBAL: GRACHTEN 0x00523388
static MEIffID g_idDEST = mmioFOURCC('D', 'E', 'S', 'T'); // name guessed

// GLOBAL: GRACHTEN 0x00523384
static MEIffID g_idEMIS = mmioFOURCC('E', 'M', 'I', 'S'); // name guessed

// GLOBAL: GRACHTEN 0x00523380
static MEIffID g_idLIFE = mmioFOURCC('L', 'I', 'F', 'E'); // name guessed

// GLOBAL: GRACHTEN 0x0052337c
static MEIffID g_idSPRD = mmioFOURCC('S', 'P', 'R', 'D'); // name guessed

// GLOBAL: GRACHTEN 0x00523378
static MEIffID g_idSPEE = mmioFOURCC('S', 'P', 'E', 'E'); // name guessed

// GLOBAL: GRACHTEN 0x00523374
static MEIffID g_idPLAN = mmioFOURCC('P', 'L', 'A', 'N'); // name guessed

// GLOBAL: GRACHTEN 0x00523370
static MEIffID g_idISPD = mmioFOURCC('I', 'S', 'P', 'D'); // name guessed

// GLOBAL: GRACHTEN 0x0052336c
static MEIffID g_idACCL = mmioFOURCC('A', 'C', 'C', 'L'); // name guessed

// GLOBAL: GRACHTEN 0x00523368
static MEIffID g_idLINE = mmioFOURCC('L', 'I', 'N', 'E'); // name guessed

// GLOBAL: GRACHTEN 0x00523364
static MEIffID g_idRSPD = mmioFOURCC('R', 'S', 'P', 'D'); // name guessed

// GLOBAL: GRACHTEN 0x00523360
static MEIffID g_idSSZE = mmioFOURCC('S', 'S', 'Z', 'E'); // name guessed

// GLOBAL: GRACHTEN 0x0052335c
static MEIffID g_idMSZE = mmioFOURCC('M', 'S', 'Z', 'E'); // name guessed

// GLOBAL: GRACHTEN 0x00523358
static MEIffID g_idESZE = mmioFOURCC('E', 'S', 'Z', 'E'); // name guessed

// GLOBAL: GRACHTEN 0x00523354
static MEIffID g_idSCOL2 = mmioFOURCC('S', 'C', 'O', 'L'); // name guessed

// GLOBAL: GRACHTEN 0x00523350
static MEIffID g_idMCOL = mmioFOURCC('M', 'C', 'O', 'L'); // name guessed

// GLOBAL: GRACHTEN 0x0052334c
static MEIffID g_idECOL = mmioFOURCC('E', 'C', 'O', 'L'); // name guessed

// GLOBAL: GRACHTEN 0x00523348
static MEIffID g_idANIT = mmioFOURCC('A', 'N', 'I', 'T'); // name guessed

// GLOBAL: GRACHTEN 0x00523344
static MEIffID g_idANIT2 = mmioFOURCC('A', 'N', 'I', 'T'); // name guessed

// GLOBAL: GRACHTEN 0x00523340
static MEIffID g_idLGT1 = mmioFOURCC('L', 'G', 'T', '1'); // name guessed

// GLOBAL: GRACHTEN 0x0052333c
static MEIffID g_idLGTA = mmioFOURCC('L', 'G', 'T', 'A'); // name guessed

// GLOBAL: GRACHTEN 0x00523338
static MEIffID g_idREFL = mmioFOURCC('R', 'E', 'F', 'L'); // name guessed

// GLOBAL: GRACHTEN 0x00523334
static MEIffID g_idMIPS = mmioFOURCC('M', 'I', 'P', 'S'); // name guessed

// GLOBAL: GRACHTEN 0x00523330
static MEIffID g_idATES = mmioFOURCC('A', 'T', 'E', 'S'); // name guessed

// GLOBAL: GRACHTEN 0x0052332c
static MEIffID g_idATVL = mmioFOURCC('A', 'T', 'V', 'L'); // name guessed

// GLOBAL: GRACHTEN 0x00523328
static MEIffID g_idWIND = mmioFOURCC('W', 'I', 'N', 'D'); // name guessed

// GLOBAL: GRACHTEN 0x00523324
static MEIffID g_idSMOO = mmioFOURCC('S', 'M', 'O', 'O'); // name guessed

// GLOBAL: GRACHTEN 0x00523320
static MEIffID g_idDFOG = mmioFOURCC('D', 'F', 'O', 'G'); // name guessed

// GLOBAL: GRACHTEN 0x0052331c
static MEIffID g_idTEXF = mmioFOURCC('T', 'E', 'X', 'F'); // name guessed

// Reads a LENS group: its materials replace the flare's textures and each of
// its FLAR chunks adds a part, in the order WriteLensFlare saves them.
// names guessed
// 83.2%: the exe sets up each part inline (0, 0, white, 0) where ours calls
// the part's constructor; an inline default constructor gives 90.2%, but any
// new member of MELensFlarePart moves the registers of two menu functions
// (0x00415b70, 0x0041e3a0). The rest are folded names and the parts'
// push_back, which inlines the first size() the exe calls.
// FUNCTION: GRACHTEN 0x00485100
void ReadLensFlare(CGameInfoParams& p_params, CGameInfoFile& p_file, MELensFlareControl* p_flare) // name guessed
{
    if (p_file.m_unk0x10 && p_file.m_unk0x04.m_id == g_idLENS.m_id) {
        std::vector<MERefPtr<MEReferencable> >& textures = p_flare->m_textures; // name guessed
        MERefPtr<MEReferencable>* lastTexture = textures.end(); // name guessed
        MERefPtr<MEReferencable>* firstTexture = textures.begin(); // name guessed
#pragma inline_depth(0)
        textures.erase(firstTexture, lastTexture);
#pragma inline_depth()
        MELensFlarePart* lastPart = p_flare->m_parts.end(); // name guessed
        MELensFlarePart* firstPart = p_flare->m_parts.begin(); // name guessed
        std::vector<MELensFlarePart>& parts = p_flare->m_parts; // name guessed
#pragma inline_depth(0)
        parts.erase(firstPart, lastPart);
#pragma inline_depth()
        while (p_file.NextChunk()) {
            CGameInfoFile chunk(p_params); // name guessed
            if (chunk.m_unk0x04.m_id == g_idMATR.m_id) {
                MERefPtr<MEReferencable> material = new MEMaterial(); // name guessed
                ReadMaterial(p_params, chunk, (MERefPtr<MEModelPartUnk0x10>*) &material);
                ((MEMaterial*) material.m_ptr)->m_unk0x40 = true;
                textures.push_back(material);
            }
            else if (chunk.m_unk0x04.m_id == g_idFLAR.m_id) {
                MELensFlarePart part(0.0f, 0.0f, g_colorWhite, 0); // name guessed
                ReadParamValue(p_params, &part.m_position);
                ReadParamValue(p_params, &part.m_size);
                ReadParamByte(p_params, &part.m_color.m_red);
                ReadParamByte(p_params, &part.m_color.m_green);
                ReadParamByte(p_params, &part.m_color.m_blue);
                ReadParamByte(p_params, &part.m_color.m_alpha);
                ReadParamLong(p_params, &part.m_unk0x0c);
                parts.push_back(part);
            }
            chunk.Close();
        }
    }
    p_file.Close();
}

// Saves a lens flare: a LENS group with its materials and one FLAR chunk per
// part (the position, the size, the colour as red, green, blue and alpha, and
// 0x0c). names guessed
// FUNCTION: GRACHTEN 0x004854a0
void WriteLensFlare(CGameInfoParams& p_params, MELensFlareControl* p_flare) // name guessed
{
    CGameInfoChunk group(p_params, g_idLENS, true); // name guessed
    for (std::vector<MERefPtr<MEReferencable> >::iterator it = p_flare->m_textures.begin(); it != p_flare->m_textures.end(); it++) {
        WriteMaterial(p_params, (MERefPtr<MEMaterial>*) it);
    }
    for (std::vector<MELensFlarePart>::iterator part = p_flare->m_parts.begin(); part != p_flare->m_parts.end(); part++) {
        CGameInfoChunk chunk(p_params, g_idFLAR, false); // name guessed
        WriteParamValue(p_params, part->m_position);
        WriteParamValue(p_params, part->m_size);
        const MEColor& color = part->m_color; // name guessed
        WriteParamUByte(p_params, color.m_red);
        WriteParamUByte(p_params, color.m_green);
        WriteParamUByte(p_params, color.m_blue);
        WriteParamUByte(p_params, color.m_alpha);
        WriteParamLong(p_params, part->m_unk0x0c);
        chunk.End();
    }
    group.End();
}
