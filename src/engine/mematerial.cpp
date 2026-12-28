/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
#include <string.h>

#include "game/gameinfo.h"
#include "engine/mematerial.h"
#include "engine/memath.h"
#include "engine/meutil.h"
#include "engine/meimage.h"
#include "engine/metextureinfo.h" // g_textureCache
#include "game/menu.h" // CMenuControlHolder
#include "game/unknowns.h" // CRefHolder::AddRefHolder (0x00403f20)
#include <mmsystem.h> // mmioFOURCC; MEIffID comes from gameinfo.h
#pragma hdrstop

DECOMP_SIZE_ASSERT(MEMaterial, 0x54)
DECOMP_SIZE_ASSERT(METextureCacheEntry, 0x14)

extern MEColor g_colorKey; // meutil.cpp

// The m_skipLevels of new materials. CGrachtenApp sets it from the texture
// detail; the menus use 0.
// GLOBAL: GRACHTEN 0x00522d4c
undefined4 g_skipTextureLevels;

// The chunk-ID list, for the globals at 0x00522d30 down to 0x00522c1c. Each
// source file that included the ID list got its own copy; this file's
// initializers are at 0x004751f0-0x00475640, right before MEMaterial's
// constructor. The material reader and save function use it. The names are
// guesses, and `static` keeps the copies apart.

// GLOBAL: GRACHTEN 0x00522d30
static MEIffID g_idMDL = mmioFOURCC('M', 'D', 'L', ' ');

// GLOBAL: GRACHTEN 0x00522d2c
static MEIffID g_idSMDL = mmioFOURCC('S', 'M', 'D', 'L');

// GLOBAL: GRACHTEN 0x00522d28
static MEIffID g_idMESH = mmioFOURCC('M', 'E', 'S', 'H');

// GLOBAL: GRACHTEN 0x00522d24
static MEIffID g_idMATR = mmioFOURCC('M', 'A', 'T', 'R');

// GLOBAL: GRACHTEN 0x00522d20
static MEIffID g_idVTXB = mmioFOURCC('V', 'T', 'X', 'B');

// GLOBAL: GRACHTEN 0x00522d1c
static MEIffID g_idVTIB = mmioFOURCC('V', 'T', 'I', 'B');

// GLOBAL: GRACHTEN 0x00522d18
static MEIffID g_idSPLN = mmioFOURCC('S', 'P', 'L', 'N');

// GLOBAL: GRACHTEN 0x00522d14
static MEIffID g_idPHYS = mmioFOURCC('P', 'H', 'Y', 'S');

// GLOBAL: GRACHTEN 0x00522d10
static MEIffID g_idFOG = mmioFOURCC('F', 'O', 'G', ' ');

// GLOBAL: GRACHTEN 0x00522d0c
static MEIffID g_idAMBL = mmioFOURCC('A', 'M', 'B', 'L');

// GLOBAL: GRACHTEN 0x00522d08
static MEIffID g_idDIRL = mmioFOURCC('D', 'I', 'R', 'L');

// GLOBAL: GRACHTEN 0x00522d04
static MEIffID g_idLENS = mmioFOURCC('L', 'E', 'N', 'S');

// GLOBAL: GRACHTEN 0x00522d00
static MEIffID g_id3DST = mmioFOURCC('3', 'D', 'S', 'T');

// GLOBAL: GRACHTEN 0x00522cfc
static MEIffID g_idAUST = mmioFOURCC('A', 'U', 'S', 'T');

// GLOBAL: GRACHTEN 0x00522cf8
static MEIffID g_idAUSS = mmioFOURCC('A', 'U', 'S', 'S');

// GLOBAL: GRACHTEN 0x00522cf4
static MEIffID g_idPTCL = mmioFOURCC('P', 'T', 'C', 'L');

// GLOBAL: GRACHTEN 0x00522cf0
static MEIffID g_idTDBE = mmioFOURCC('T', 'D', 'B', 'E');

// GLOBAL: GRACHTEN 0x00522cec
static MEIffID g_idNAME = mmioFOURCC('N', 'A', 'M', 'E');

// GLOBAL: GRACHTEN 0x00522ce8
static MEIffID g_idLIST = mmioFOURCC('L', 'I', 'S', 'T');

// GLOBAL: GRACHTEN 0x00522ce4
static MEIffID g_idITEM = mmioFOURCC('I', 'T', 'E', 'M');

// GLOBAL: GRACHTEN 0x00522ce0
static MEIffID g_idPROP = mmioFOURCC('P', 'R', 'O', 'P');

// GLOBAL: GRACHTEN 0x00522cdc
static MEIffID g_idACOL = mmioFOURCC('A', 'C', 'O', 'L');

// GLOBAL: GRACHTEN 0x00522cd8
static MEIffID g_idDCOL = mmioFOURCC('D', 'C', 'O', 'L');

// GLOBAL: GRACHTEN 0x00522cd4
static MEIffID g_idSCOL = mmioFOURCC('S', 'C', 'O', 'L');

// GLOBAL: GRACHTEN 0x00522cd0
static MEIffID g_idSLVL = mmioFOURCC('S', 'L', 'V', 'L');

// GLOBAL: GRACHTEN 0x00522ccc
static MEIffID g_idGLOS = mmioFOURCC('G', 'L', 'O', 'S');

// GLOBAL: GRACHTEN 0x00522cc8
static MEIffID g_idTEX = mmioFOURCC('T', 'E', 'X', ' ');

// GLOBAL: GRACHTEN 0x00522cc4
static MEIffID g_idTEXA = mmioFOURCC('T', 'E', 'X', 'A');

// GLOBAL: GRACHTEN 0x00522cc0
static MEIffID g_idTEXE = mmioFOURCC('T', 'E', 'X', 'E');

// GLOBAL: GRACHTEN 0x00522cbc
static MEIffID g_idALPH = mmioFOURCC('A', 'L', 'P', 'H');

// GLOBAL: GRACHTEN 0x00522cb8
static MEIffID g_idZRD = mmioFOURCC('Z', 'R', 'D', ' ');

// GLOBAL: GRACHTEN 0x00522cb4
static MEIffID g_idZWR = mmioFOURCC('Z', 'W', 'R', ' ');

// GLOBAL: GRACHTEN 0x00522cb0
static MEIffID g_idSPHR = mmioFOURCC('S', 'P', 'H', 'R');

// GLOBAL: GRACHTEN 0x00522cac
static MEIffID g_idSPHT = mmioFOURCC('S', 'P', 'H', 'T');

// GLOBAL: GRACHTEN 0x00522ca8
static MEIffID g_idDIM = mmioFOURCC('D', 'I', 'M', ' ');

// GLOBAL: GRACHTEN 0x00522ca4
static MEIffID g_idMASS = mmioFOURCC('M', 'A', 'S', 'S');

// GLOBAL: GRACHTEN 0x00522ca0
static MEIffID g_idELAS = mmioFOURCC('E', 'L', 'A', 'S');

// GLOBAL: GRACHTEN 0x00522c9c
static MEIffID g_idFRIC = mmioFOURCC('F', 'R', 'I', 'C');

// GLOBAL: GRACHTEN 0x00522c98
static MEIffID g_idCDMP = mmioFOURCC('C', 'D', 'M', 'P');

// GLOBAL: GRACHTEN 0x00522c94
static MEIffID g_idDMP = mmioFOURCC('D', 'M', 'P', ' ');

// GLOBAL: GRACHTEN 0x00522c90
static MEIffID g_idFLAR = mmioFOURCC('F', 'L', 'A', 'R');

// GLOBAL: GRACHTEN 0x00522c8c
static MEIffID g_idSPRG = mmioFOURCC('S', 'P', 'R', 'G');

// GLOBAL: GRACHTEN 0x00522c88
static MEIffID g_idDEST = mmioFOURCC('D', 'E', 'S', 'T');

// GLOBAL: GRACHTEN 0x00522c84
static MEIffID g_idEMIS = mmioFOURCC('E', 'M', 'I', 'S');

// GLOBAL: GRACHTEN 0x00522c80
static MEIffID g_idLIFE = mmioFOURCC('L', 'I', 'F', 'E');

// GLOBAL: GRACHTEN 0x00522c7c
static MEIffID g_idSPRD = mmioFOURCC('S', 'P', 'R', 'D');

// GLOBAL: GRACHTEN 0x00522c78
static MEIffID g_idSPEE = mmioFOURCC('S', 'P', 'E', 'E');

// GLOBAL: GRACHTEN 0x00522c74
static MEIffID g_idPLAN = mmioFOURCC('P', 'L', 'A', 'N');

// GLOBAL: GRACHTEN 0x00522c70
static MEIffID g_idISPD = mmioFOURCC('I', 'S', 'P', 'D');

// GLOBAL: GRACHTEN 0x00522c6c
static MEIffID g_idACCL = mmioFOURCC('A', 'C', 'C', 'L');

// GLOBAL: GRACHTEN 0x00522c68
static MEIffID g_idLINE = mmioFOURCC('L', 'I', 'N', 'E');

// GLOBAL: GRACHTEN 0x00522c64
static MEIffID g_idRSPD = mmioFOURCC('R', 'S', 'P', 'D');

// GLOBAL: GRACHTEN 0x00522c60
static MEIffID g_idSSZE = mmioFOURCC('S', 'S', 'Z', 'E');

// GLOBAL: GRACHTEN 0x00522c5c
static MEIffID g_idMSZE = mmioFOURCC('M', 'S', 'Z', 'E');

// GLOBAL: GRACHTEN 0x00522c58
static MEIffID g_idESZE = mmioFOURCC('E', 'S', 'Z', 'E');

// GLOBAL: GRACHTEN 0x00522c54
static MEIffID g_idSCOL2 = mmioFOURCC('S', 'C', 'O', 'L');

// GLOBAL: GRACHTEN 0x00522c50
static MEIffID g_idMCOL = mmioFOURCC('M', 'C', 'O', 'L');

// GLOBAL: GRACHTEN 0x00522c4c
static MEIffID g_idECOL = mmioFOURCC('E', 'C', 'O', 'L');

// GLOBAL: GRACHTEN 0x00522c48
static MEIffID g_idANIT = mmioFOURCC('A', 'N', 'I', 'T');

// GLOBAL: GRACHTEN 0x00522c44
static MEIffID g_idANIT2 = mmioFOURCC('A', 'N', 'I', 'T');

// GLOBAL: GRACHTEN 0x00522c40
static MEIffID g_idLGT1 = mmioFOURCC('L', 'G', 'T', '1');

// GLOBAL: GRACHTEN 0x00522c3c
static MEIffID g_idLGTA = mmioFOURCC('L', 'G', 'T', 'A');

// GLOBAL: GRACHTEN 0x00522c38
static MEIffID g_idREFL = mmioFOURCC('R', 'E', 'F', 'L');

// GLOBAL: GRACHTEN 0x00522c34
static MEIffID g_idMIPS = mmioFOURCC('M', 'I', 'P', 'S');

// GLOBAL: GRACHTEN 0x00522c30
static MEIffID g_idATES = mmioFOURCC('A', 'T', 'E', 'S');

// GLOBAL: GRACHTEN 0x00522c2c
static MEIffID g_idATVL = mmioFOURCC('A', 'T', 'V', 'L');

// GLOBAL: GRACHTEN 0x00522c28
static MEIffID g_idWIND = mmioFOURCC('W', 'I', 'N', 'D');

// GLOBAL: GRACHTEN 0x00522c24
static MEIffID g_idSMOO = mmioFOURCC('S', 'M', 'O', 'O');

// GLOBAL: GRACHTEN 0x00522c20
static MEIffID g_idDFOG = mmioFOURCC('D', 'F', 'O', 'G');

// GLOBAL: GRACHTEN 0x00522c1c
static MEIffID g_idTEXF = mmioFOURCC('T', 'E', 'X', 'F');

// The folder MELoadMaterial looks in; CInGameInfoControl::SetUpMap sets it to
// the level's folder.
// GLOBAL: GRACHTEN 0x00522d48
CString MEMaterial::s_textureFolder = "";

// FUNCTION: GRACHTEN 0x00475690
MEMaterial::MEMaterial()
{
    Reset();
}

// FUNCTION: GRACHTEN 0x00475750
MEMaterial::~MEMaterial()
{
}

// FUNCTION: GRACHTEN 0x004757d0
void MEMaterial::Reset()
{
    m_ambientColour = g_colorWhite;
    m_diffuseColour = g_colorWhite;
    m_specularColour = g_colorWhite;
    m_specularLevel = 0.0f;
    m_glossiness = 0.0f;
    m_lighten = true;
    m_lightOnce = false;
    m_lightOnlyAmbient = false;
    m_textureFilename = "";
    m_alphaFilename = "";
    m_textureEffect = 1;
    m_alpha = 0;
    m_reflectionMapping = false;
    m_mipmaps = true;
    m_skipLevels = g_skipTextureLevels;
    m_depthTest = true;
    m_depthWrite = true;
    m_alphaTest = false;
    m_alphaTestReference = 0.5f;
    m_winding = 1;
    m_smoothingAngle = 1.5697963f;
    m_disableFog = false;
    m_ok = true;
    m_texture.Clear();
}

// Whether the two materials look the same; m_alphaTestReference and m_smoothingAngle
// only need to be close.
// FUNCTION: GRACHTEN 0x00475880
bool MEMaterial::IsSame(const MEMaterial& p_other) const
{
    return m_ambientColour == p_other.m_ambientColour && m_diffuseColour == p_other.m_diffuseColour && m_specularColour == p_other.m_specularColour
        && m_specularLevel == p_other.m_specularLevel && m_glossiness == p_other.m_glossiness && m_lighten == p_other.m_lighten
        && m_lightOnce == p_other.m_lightOnce && m_lightOnlyAmbient == p_other.m_lightOnlyAmbient
        && strcmp(m_textureFilename, p_other.m_textureFilename) == 0 && strcmp(m_alphaFilename, p_other.m_alphaFilename) == 0
        && m_textureEffect == p_other.m_textureEffect && m_alpha == p_other.m_alpha && m_reflectionMapping == p_other.m_reflectionMapping
        && m_mipmaps == p_other.m_mipmaps && m_skipLevels == p_other.m_skipLevels && m_depthTest == p_other.m_depthTest
        && m_depthWrite == p_other.m_depthWrite && m_alphaTest == p_other.m_alphaTest
        && MEExponent(m_alphaTestReference - p_other.m_alphaTestReference) <= -15 && m_winding == p_other.m_winding
        && MEExponent(m_smoothingAngle - p_other.m_smoothingAngle) <= -15 && m_disableFog == p_other.m_disableFog;
}

// FUNCTION: GRACHTEN 0x00475a40
void MEMaterial::SetColor(MEColor p_color)
{
    m_glossiness = 0.8f;
    m_ambientColour = p_color;
    m_diffuseColour = p_color;
    m_specularLevel = 1.0f;
    m_specularColour = MEColor(0xff, 0xff, 0xff);
}

// The game's texture folder, where a texture is looked for when the folder
// in MEMaterial::s_textureFolder doesn't have it.
// GLOBAL: GRACHTEN 0x0050f344
const char* g_texturePath = "Media\\Textures\\";

// GLOBAL: GRACHTEN 0x00522d38
std::vector<MERefPtr<MEMaterial> > MEMaterialCache::s_materials;

// GLOBAL: GRACHTEN 0x00522c08
std::vector<METextureCacheEntry> MEMaterialCache::s_textures;

// The path of the texture p_name: in MEMaterial::s_textureFolder's folder when the file is
// there or the texture cache knows it, else in the game's texture folder on
// the same terms, else p_name itself.
// FUNCTION: GRACHTEN 0x00475a80
CString MEFindTexturePath(CString p_name)
{
    CString path;
    if (strcmp(p_name, "") == 0) {
        path = "";
    }
    else if (MEFileExists(MENormalizeName(MEMaterial::s_textureFolder + p_name))
             || g_textureCache.Find(MENormalizeName(MEMaterial::s_textureFolder + p_name))) {
        path = MENormalizeName(MEMaterial::s_textureFolder + p_name);
    }
    else if (MEFileExists(MENormalizeName(g_texturePath + p_name))
             || g_textureCache.Find(MENormalizeName(g_texturePath + p_name))) {
        path = MENormalizeName(g_texturePath + p_name);
    }
    else {
        path = MENormalizeName(p_name);
    }
    return path;
}

// Loads the material's image (with the alpha file for format 7), sized up to
// powers of two, and adds it to p_images; false when it can't be read.
// push_back's call to vector<MEImage*>::_Destroy (a bare `ret 8`) goes to
// the exe's folded copy 0x0040ca20; 0x004a3790 has the same code.
// FUNCTION: GRACHTEN 0x00475d40
bool MEMaterial::ReadImage(std::vector<MEImage*>& p_images)
{
    MEImage* image;
    if (m_textureEffect == 7) {
        image = new MEImage(m_textureFilename, m_alphaFilename);
    }
    else {
        image = new MEImage(m_textureFilename);
    }
    if (!image || !image->m_ok) {
        delete image;
        return false;
    }
    image->ResizeToPowerOfTwo();
    p_images.push_back(image);
    return true;
}

// Small getters for the texture loader. They count as inline calls, which
// decides what VC6 still expands there.
inline int WidthOf(const MEImage* p_image)
{
    return p_image->m_width;
}

inline int HeightOf(const MEImage* p_image)
{
    return p_image->m_height;
}

inline int MaxTextureWidth()
{
    return g_3dAPI->m_maxTextureWidth;
}

inline int MaxTextureHeight()
{
    return g_3dAPI->m_maxTextureHeight;
}

inline bool NoMipmaps()
{
    return g_3dAPI->m_noMipMapping;
}

inline int EffectOf(const MEMaterial* p_material)
{
    return p_material->m_textureEffect;
}

inline bool HasThreshold(const MEMaterial* p_material)
{
    return p_material->m_alphaTest;
}

inline float ThresholdOf(const MEMaterial* p_material)
{
    return p_material->m_alphaTestReference;
}

// Points a reference to another object.
inline void SetRef(MERefPtr<MEReferencable>& p_ref, MEReferencable* p_ptr)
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

// Loads the material's texture unless one for the same files is loaded
// already: its images come from the texture cache or else from the BMP. Large
// images are dropped (m_skipLevels levels, what the 3D API can't hold, and all
// but one without mipmaps), then the colour key or alpha goes in and the 3D API
// makes the texture.
// Both TRACE lines are guesses. The one at the end leaves traces in a release
// build (docs/COMPILER.md); the first stands for a branch that has no code. Their
// text and arguments are not known, only that the last one uses GetName().
// FUNCTION: GRACHTEN 0x00475fc0
void MEMaterial::LoadTexture()
{
    if (!g_3dAPI) {
        return;
    }
    if (strcmp(m_textureFilename, "") == 0) {
        m_ok = true;
        return;
    }
    m_texture = MEFindLoadedTexture(m_textureFilename, m_alphaFilename, m_textureEffect, m_skipLevels);
    if (m_texture == NULL) {
        std::vector<MEImage*> images;
        METextureInfo* info = g_textureCache.Find(m_textureFilename);
        bool loaded = false;
        if (info) {
            loaded = g_textureCache.Load(info, &images);
        }
        if (loaded) {
            TRACE("Loaded texture %s from the cache\n", m_textureFilename);
        }
        else if (ReadImage(images)) {
            MEDebugPrint("Loaded texture %s as a BMP\n", m_textureFilename);
        }
        else {
            MEDebugPrint("%s could not load %s.\n", g_3dAPI->GetName(), m_textureFilename);
            m_ok = false;
            return;
        }
        for (int i = 0; i < (int) m_skipLevels; i++) {
            if (images.size() <= 1) {
                break;
            }
            MEImage* first = images[0];
            if (WidthOf(first) <= 8 || HeightOf(first) <= 8) {
                break;
            }
            delete first;
            images.erase(images.begin());
        }
        while (images.size() > 1 && (WidthOf(images[0]) > g_3dAPI->m_maxTextureWidth || HeightOf(images[0]) > g_3dAPI->m_maxTextureHeight)) {
            delete images[0];
            images.erase(images.begin());
        }
        if (NoMipmaps() && images.size() > 1) {
            for (unsigned int j = 1; j < images.size(); j++) {
                delete images[j];
            }
            images.erase(images.begin() + 1, images.end());
        }
        if (images.size() == 1 && (WidthOf(images[0]) > g_3dAPI->m_maxTextureWidth || HeightOf(images[0]) > g_3dAPI->m_maxTextureHeight)) {
            images[0]->Resize(MaxTextureWidth(), MaxTextureHeight());
        }
        for (unsigned int n = 0; n < images.size(); n++) {
            switch (EffectOf(this)) {
            case 6:
                images[n]->ToRGBA();
                images[n]->SetAlpha(m_alpha);
                break;
            case 5:
                images[n]->ToRGBA();
                images[n]->SetColorKey(g_colorWhite);
                break;
            case 4:
                images[n]->ToRGBA();
                images[n]->SetColorKey(g_colorBlack);
                break;
            }
        }
        if (HasThreshold(this) && !g_3dAPI->HasAlphaTest()) {
            for (unsigned int m = 0; m < images.size(); m++) {
                images[m]->ApplyAlphaThreshold((int) (ThresholdOf(this) * 255.0f), g_colorKey);
            }
        }
        SetRef(m_texture, g_3dAPI->CreateTexture());
        if (m_texture == NULL) {
            while (!images.empty()) {
                delete images.back();
                images.back() = NULL;
                images.pop_back();
            }
            return;
        }
        // The options are the material itself.
        if (!((METexture*) (MEReferencable*) m_texture)->Create(images, (const METextureOptions&) *this)) {
            delete (MEReferencable*) m_texture;
            if (m_texture.m_ptr) {
                m_texture.m_ptr->ReleaseCount();
                m_texture.m_ptr = NULL;
            }
        }
        while (!images.empty()) {
            delete images.back();
            images.back() = NULL;
            images.pop_back();
        }
        if (m_texture != NULL) {
            TRACE("%s: loaded %s (alpha %s), format %d, maximum %d x %d\n", (const char*) g_3dAPI->GetName(), (const char*) m_textureFilename, (const char*) m_alphaFilename, EffectOf(this), MaxTextureWidth(), MaxTextureHeight());
        }
    }
}

// FUNCTION: GRACHTEN 0x00476530
int MEMaterial::GetBlendMode() const
{
    switch (m_textureEffect) {
    case 2:
        return 1;
    case 3:
        return 2;
    case 4:
    case 5:
    case 6:
    case 7:
        return 3;
    default:
        return 0;
    }
}

void WriteIffColor(MEIFFOStream& p_writer, const MEColor& p_color);
inline void WriteChunk(MEIFFOStream& p_writer, const MEIffID& p_id, const bool& p_value);

// One chunk with one value. The material save function writes every chunk
// through these; VC6 inlines all of them there but the last, whose
// out-of-line copy is 0x00477d50. The values come by reference: the field's
// address is worked out before the chunk is opened, its value read after.
inline void WriteChunk(MEIFFOStream& p_writer, const MEIffID& p_id, const MEColor& p_value)
{
    MEIFFWriteChunk chunk(p_writer, p_id, false);
    WriteIffColor(p_writer, p_value);
    chunk.End();
}

inline void WriteChunk(MEIFFOStream& p_writer, const MEIffID& p_id, const float& p_value)
{
    MEIFFWriteChunk chunk(p_writer, p_id, false);
    WriteIffFloat(p_writer, p_value);
    chunk.End();
}

inline void WriteChunk(MEIFFOStream& p_writer, const MEIffID& p_id, const int& p_value)
{
    MEIFFWriteChunk chunk(p_writer, p_id, false);
    WriteIffULong(p_writer, p_value);
    chunk.End();
}

inline void WriteChunk(MEIFFOStream& p_writer, const MEIffID& p_id, const long& p_value)
{
    MEIFFWriteChunk chunk(p_writer, p_id, false);
    WriteIffInt(p_writer, p_value);
    chunk.End();
}

inline void WriteChunk(MEIFFOStream& p_writer, const MEIffID& p_id, const CString& p_value)
{
    MEIFFWriteChunk chunk(p_writer, p_id, false);
    WriteIffString(p_writer, p_value);
    chunk.End();
}

// The readers below that ReadMaterial calls out of line.
void ReadIffFloatIf(MEIFFReader& p_reader, MEIFFReadChunk& p_chunk,
                      const MEIffID& p_id, float* p_out); // 0x00477cc0
void ReadIffBoolIf(MEIFFReader& p_reader, MEIFFReadChunk& p_chunk,
                     const MEIffID& p_id, bool* p_out); // 0x00477cf0
void ReadIffULongIf(MEIFFReader& p_reader, MEIFFReadChunk& p_chunk,
                      const MEIffID& p_id, unsigned long* p_out); // 0x00477d20
void ReadIffColor(MEIFFReader& p_reader, MEColor* p_color); // 0x00477e90

// Conditional readers for colour and texture chunks.
static inline void ReadIffColorIf(MEIFFReader& p_reader, MEIFFReadChunk& p_chunk,
                                    const MEIffID& p_id, MEColor* p_out)
{
    if (p_chunk.m_id.m_id == p_id.m_id) {
        ReadIffColor(p_reader, p_out);
    }
}

static inline void ReadIffStringIf(MEIFFReader& p_reader, MEIFFReadChunk& p_chunk,
                                    const MEIffID& p_id, CString& p_out)
{
    if (p_chunk.m_id.m_id == p_id.m_id) {
        ReadIffString(p_reader, p_out);
    }
}

// Reads a MATR chunk: each of its chunks sets one setting of a material, and
// the reader then looks up the texture for it (MELoadMaterial) and puts that
// in p_material. ReadFace (0x004969a0) calls it for the face's material.
// The exe keeps the three readers defined below and the assignment as
// calls; the pragmas keep them out of line here too.
// Keep ALPH as an explicit comparison. This lets VC6 inline the ATVL
// reader while keeping the three MEColor constructors as calls.
// FUNCTION: GRACHTEN 0x00476570
void ReadMaterial(MEIFFReader& p_reader, MEIFFReadChunk& p_chunk, MERefPtr<MEFaceMaterial>* p_material)
{
    if (p_chunk.IsGroup() && p_chunk.m_id.m_id == g_idMATR.m_id) {
        MEMaterial material;
        if (p_chunk.NextChunk()) {
            do {
                MEIFFReadChunk chunk(p_reader);
                ReadIffColorIf(p_reader, chunk, g_idACOL, &material.m_ambientColour);
                ReadIffColorIf(p_reader, chunk, g_idDCOL, &material.m_diffuseColour);
                ReadIffColorIf(p_reader, chunk, g_idSCOL, &material.m_specularColour);
                ReadIffFloatIf(p_reader, chunk, g_idSLVL, &material.m_specularLevel);
                ReadIffFloatIf(p_reader, chunk, g_idGLOS, &material.m_glossiness);
                ReadIffBoolIf(p_reader, chunk, g_idANIT2, &material.m_lighten);
                ReadIffBoolIf(p_reader, chunk, g_idLGT1, &material.m_lightOnce);
                ReadIffBoolIf(p_reader, chunk, g_idLGTA, &material.m_lightOnlyAmbient);
                ReadIffStringIf(p_reader, chunk, g_idTEX, material.m_textureFilename);
                ReadIffStringIf(p_reader, chunk, g_idTEXA, material.m_alphaFilename);
                ReadIffULongIf(p_reader, chunk, g_idTEXE, (unsigned long*) &material.m_textureEffect);
                if (chunk.m_id.m_id == g_idALPH.m_id) {
                    ReadIffInt(p_reader, &material.m_alpha);
                }
                ReadIffBoolIf(p_reader, chunk, g_idREFL, &material.m_reflectionMapping);
                ReadIffBoolIf(p_reader, chunk, g_idMIPS, &material.m_mipmaps);
                ReadIffBoolIf(p_reader, chunk, g_idZRD, &material.m_depthTest);
                ReadIffBoolIf(p_reader, chunk, g_idZWR, &material.m_depthWrite);
                ReadIffBoolIf(p_reader, chunk, g_idATES, &material.m_alphaTest);
                ReadIffFloatIf(p_reader, chunk, g_idATVL, &material.m_alphaTestReference);
#pragma inline_depth(0)
                ReadIffULongIf(p_reader, chunk, g_idWIND, (unsigned long*) &material.m_winding);
                ReadIffFloatIf(p_reader, chunk, g_idSMOO, &material.m_smoothingAngle);
                ReadIffBoolIf(p_reader, chunk, g_idDFOG, &material.m_disableFog);
#pragma inline_depth()
                chunk.Close();
            } while (p_chunk.NextChunk());
        }
        if (material.m_textureEffect == 7) {
            material.m_alphaTest = true;
            material.m_depthTest = true;
            material.m_depthWrite = true;
        }
#pragma inline_depth(0)
        *p_material = (MERefPtr<MEFaceMaterial>&) (const MERefPtr<MEReferencable>&) MELoadMaterial(material);
#pragma inline_depth()
    }
    p_chunk.Close();
}

// Saves a material: a MATR group with its colours, the shine, the flags, the
// file names of its two textures and the rest of its settings. The texture
// names reach the material through the exe's one copy of a one-instruction
// pointer getter (0x0042bc20), shared with CMenuControlHolder::Get and
// CString's conversion; our linker keeps such copies apart, so the cast to
// that holder is ours, as in MEDebugPrint. Every chunk goes through an inline
// WriteChunk; VC6 stops inlining at the last one (DFOG).
// FUNCTION: GRACHTEN 0x004768f0
void WriteMaterial(MEIFFOStream& p_writer, MERefPtr<MEMaterial>* p_material)
{
    if (p_material->m_ptr) {
        MEIFFWriteChunk group(p_writer, g_idMATR, true);
        WriteChunk(p_writer, g_idACOL, (*p_material)->m_ambientColour);
        WriteChunk(p_writer, g_idDCOL, (*p_material)->m_diffuseColour);
        WriteChunk(p_writer, g_idSCOL, (*p_material)->m_specularColour);
        WriteChunk(p_writer, g_idSLVL, (*p_material)->m_specularLevel);
        WriteChunk(p_writer, g_idGLOS, (*p_material)->m_glossiness);
        WriteChunk(p_writer, g_idANIT2, (*p_material)->m_lighten);
        WriteChunk(p_writer, g_idLGT1, (*p_material)->m_lightOnce);
        WriteChunk(p_writer, g_idLGTA, (*p_material)->m_lightOnlyAmbient);
        WriteChunk(p_writer, g_idTEX, MEGetFileName(((MEMaterial*) ((CMenuControlHolder*) p_material)->Get())->m_textureFilename));
        WriteChunk(p_writer, g_idTEXA, MEGetFileName(((MEMaterial*) ((CMenuControlHolder*) p_material)->Get())->m_alphaFilename));
        WriteChunk(p_writer, g_idTEXE, (*p_material)->m_textureEffect);
        WriteChunk(p_writer, g_idALPH, (*p_material)->m_alpha);
        WriteChunk(p_writer, g_idREFL, (*p_material)->m_reflectionMapping);
        WriteChunk(p_writer, g_idMIPS, (*p_material)->m_mipmaps);
        WriteChunk(p_writer, g_idZRD, (*p_material)->m_depthTest);
        WriteChunk(p_writer, g_idZWR, (*p_material)->m_depthWrite);
        WriteChunk(p_writer, g_idATES, (*p_material)->m_alphaTest);
        WriteChunk(p_writer, g_idATVL, (*p_material)->m_alphaTestReference);
        WriteChunk(p_writer, g_idWIND, (*p_material)->m_winding);
        WriteChunk(p_writer, g_idSMOO, (*p_material)->m_smoothingAngle);
        WriteChunk(p_writer, g_idDFOG, (*p_material)->m_disableFog);
        group.End();
    }
}

// A MERefPtr whose parts the loader below calls out of line: the AddRef of its
// constructor (CRefHolder::AddRefHolder, 0x00403f20). Its operator-> is the
// folded 0x0042bc20, which CMenuControlHolder::Get has.
class CMaterialHolder { // SIZE 0x04
public:
    CMaterialHolder(MEMaterial* p_material) : m_ptr(p_material) { ((CRefHolder*) this)->AddRefHolder(); }
    ~CMaterialHolder() { Clear(); }

    void Clear()
    {
        if (m_ptr) {
            m_ptr->Release();
            m_ptr = NULL;
        }
    }

    MEMaterial* GetMaterial() const { return m_ptr; }

    MEMaterial* m_ptr; // 0x00
};

// Small helpers of the loader; the exe has them inlined.
inline MEMaterial* GetLoadedMaterial(int p_index)
{
    return MEMaterialCache::s_materials[p_index];
}

inline void AddLoadedMaterial(const MERefPtr<MEMaterial>& p_material)
{
    MEMaterialCache::s_materials.push_back(p_material);
}

// Finds the material in the list of loaded ones, or adds a copy of it with the
// full paths of its two files and loads its texture.
// The linker folded the vector's insert with the one for MEControl, and one
// return drops the copy through MEReferencable::ReleaseCount (0x00404530).
// FUNCTION: GRACHTEN 0x00476e60
MERefPtr<MEReferencable> MELoadMaterial(const MEMaterial& p_material)
{
    CMaterialHolder copy(new MEMaterial(p_material));
    copy.m_ptr->m_textureFilename = MEFindTexturePath(MEGetFileName(((MEMaterial*) ((CMenuControlHolder&) copy).Get())->m_textureFilename));
    copy.m_ptr->m_alphaFilename = MEFindTexturePath(MEGetFileName(((MEMaterial*) ((CMenuControlHolder&) copy).Get())->m_alphaFilename));
#pragma inline_depth(0) // the exe calls size()
    for (int i = 0; i < (int) MEMaterialCache::s_materials.size(); i++) {
#pragma inline_depth()
        if (GetLoadedMaterial(i) != NULL && GetLoadedMaterial(i)->IsSame(*copy.GetMaterial())) {
            return (MEReferencable*) GetLoadedMaterial(i);
        }
    }
    copy.GetMaterial()->LoadTexture();
    AddLoadedMaterial((MERefPtr<MEMaterial>&) copy);
    MECacheTexture(copy.GetMaterial());
    return (MEReferencable*) copy.GetMaterial();
}

// Adds the material's texture to MEMaterialCache::s_textures unless an entry for the same
// files, effect and m_skipLevels is there already.
// FUNCTION: GRACHTEN 0x00477160
void MECacheTexture(MEMaterial* p_material)
{
    if (p_material && !p_material->m_textureFilename.IsEmpty() && p_material->m_texture.m_ptr) {
        MEReferencable* texture = MEFindLoadedTexture(p_material->m_textureFilename, p_material->m_alphaFilename, p_material->m_textureEffect, p_material->m_skipLevels);
        if (texture == NULL) {
            MEMaterialCache::s_textures.push_back(METextureCacheEntry());
            MEMaterialCache::s_textures.back().m_name = p_material->m_textureFilename;
            MEMaterialCache::s_textures.back().m_alphaName = p_material->m_alphaFilename;
            MEMaterialCache::s_textures.back().m_textureEffect = p_material->m_textureEffect;
            MEMaterialCache::s_textures.back().m_skipLevels = p_material->m_skipLevels;
            MEMaterialCache::s_textures.back().m_texture = p_material->m_texture;
        }
    }
}

// The texture already loaded from the files p_name and p_alpha (looked for
// as MEFindTexturePath does) for p_textureEffect and p_skipLevels, or NULL. The
// alpha file counts only for the effects 4 to 6.
// FUNCTION: GRACHTEN 0x00477350
MERefPtr<MEReferencable> MEFindLoadedTexture(const CString& p_name, const CString& p_alpha, int p_textureEffect, int p_skipLevels)
{
    if (p_name.IsEmpty()) {
        return NULL;
    }
    CString name = MEFindTexturePath(MEGetFileName(p_name));
    CString alpha = MEFindTexturePath(MEGetFileName(p_alpha));
    for (METextureCacheEntry* entry = MEMaterialCache::s_textures.begin(); entry != MEMaterialCache::s_textures.end(); entry++) {
        bool effectCounts = p_textureEffect == 4 || p_textureEffect == 5 || p_textureEffect == 6;
        if (p_skipLevels == entry->m_skipLevels && (!effectCounts || p_textureEffect == entry->m_textureEffect)
            && strcmp(name, entry->m_name) == 0 && strcmp(alpha, entry->m_alphaName) == 0) {
            return entry->m_texture;
        }
    }
    return NULL;
}

// FUNCTION: GRACHTEN 0x00477510
void MELoadAllTextures()
{
    for (int i = 0; i < (int) MEMaterialCache::s_materials.size(); i++) {
        MEMaterialCache::s_materials[i]->LoadTexture();
        MECacheTexture(MEMaterialCache::s_materials[i]);
    }
}

// FUNCTION: GRACHTEN 0x00477550
void MEReleaseAllTextures()
{
    MEMaterialCache::s_textures.clear();
    for (int i = 0; i < (int) MEMaterialCache::s_materials.size(); i++) {
        if (MEMaterialCache::s_materials[i]) {
            MEMaterialCache::s_materials[i]->m_texture.Clear();
        }
    }
}

// Empties the material and texture lists: each erase copies the empty tail
// over the head (dead), destroys the elements and moves _Last to _First.
// FUNCTION: GRACHTEN 0x004775e0
void MEClearMaterials()
{
    MEMaterialCache::s_materials.clear();
    MEMaterialCache::s_textures.clear();
}

// The cache cleanup inlines both erase loops. VC6 leaves the final _Destroy
// out of line for materials and each entry assignment out of line for textures.
// Names guessed.
namespace std {
template<>
inline vector<MERefPtr<MEMaterial> >::iterator vector<MERefPtr<MEMaterial> >::erase(iterator p_pos)
{
    copy(p_pos + 1, end(), p_pos);
#pragma inline_depth(0)
    _Destroy(_Last - 1, _Last);
#pragma inline_depth()
    --_Last;
    return p_pos;
}

template<>
inline vector<METextureCacheEntry>::iterator vector<METextureCacheEntry>::erase(iterator p_pos)
{
    iterator last = end();
    iterator to = p_pos;
    for (iterator from = p_pos + 1; from != last; ++from, ++to) {
#pragma inline_depth(0)
        *to = *from;
#pragma inline_depth()
    }
    _Destroy(_Last - 1, _Last);
    --_Last;
    return p_pos;
}
}

// Drop the materials and textures whose only reference belongs to the cache.
// FUNCTION: GRACHTEN 0x004776c0
void MEReleaseUnusedMaterials()
{
    for (int i = 0; i < (int) MEMaterialCache::s_materials.size(); i++) {
        if (MEMaterialCache::s_materials[i]->m_refCount == 1) {
            MEMaterialCache::s_materials.erase(MEMaterialCache::s_materials.begin() + i);
            i--;
        }
    }
    for (int j = 0; j < (int) MEMaterialCache::s_textures.size(); j++) {
        if (MEMaterialCache::s_textures[j].m_texture->m_refCount == 1) {
            MEMaterialCache::s_textures.erase(MEMaterialCache::s_textures.begin() + j);
            j--;
        }
    }
}

// FUNCTION: GRACHTEN 0x00477810
int MEGetTextureMemory()
{
    int total = 0;
    for (int i = 0; i < (int) MEMaterialCache::s_textures.size(); i++) {
        METexture* texture = (METexture*) (MEReferencable*) MEMaterialCache::s_textures[i].m_texture;
        if (texture) {
            total += texture->m_memorySize;
        }
    }
    return total;
}

// The material reader (ReadMaterial, 0x00476570) reads a
// few chunks through these: they read the value only when the file is on the
// chunk p_id names. The reader calls the three out of line.
// FUNCTION: GRACHTEN 0x00477cc0
void ReadIffFloatIf(MEIFFReader& p_reader, MEIFFReadChunk& p_chunk,
                      const MEIffID& p_id, float* p_out)
{
    if (p_chunk.m_id.m_id == p_id.m_id) {
        ReadIffFloat(p_reader, p_out);
    }
}

// FUNCTION: GRACHTEN 0x00477cf0
void ReadIffBoolIf(MEIFFReader& p_reader, MEIFFReadChunk& p_chunk,
                     const MEIffID& p_id, bool* p_out)
{
    if (p_chunk.m_id.m_id == p_id.m_id) {
        ReadIffBool(p_reader, p_out);
    }
}

// FUNCTION: GRACHTEN 0x00477d20
void ReadIffULongIf(MEIFFReader& p_reader, MEIFFReadChunk& p_chunk,
                      const MEIffID& p_id, unsigned long* p_out)
{
    if (p_chunk.m_id.m_id == p_id.m_id) {
        ReadIffULong(p_reader, p_out);
    }
}

// FUNCTION: GRACHTEN 0x00477d50
inline void WriteChunk(MEIFFOStream& p_writer, const MEIffID& p_id, const bool& p_value)
{
    MEIFFWriteChunk chunk(p_writer, p_id, false);
    WriteIffBool(p_writer, p_value);
    chunk.End();
}
