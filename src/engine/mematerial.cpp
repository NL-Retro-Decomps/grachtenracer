// Keep mematerial.h's vector declaration out of this file; the wrapper below
// has the same layout, so the other translation units are unaffected.
#define g_materials g_materials_header_declaration
#define g_textures g_textures_header_declaration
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
#undef g_materials
#undef g_textures

DECOMP_SIZE_ASSERT(MEMaterial, 0x54)
DECOMP_SIZE_ASSERT(METextureCacheEntry, 0x14)

extern char g_unk0x520028[];
extern MEColor g_unk0x522d50; // meutil.cpp

// The folder MELoadTexture looks in; CInGameInfoControl::SetUpMap sets it to
// the level's folder. name guessed
// GLOBAL: GRACHTEN 0x00522d48
CString g_unk0x522d48;

// The default for MEMaterial::m_unk0x34. Its type and name are not known.
// GLOBAL: GRACHTEN 0x00522d4c
undefined4 g_unk0x522d4c;

// The chunk-ID list, for the globals at 0x00522d30 down to 0x00522c1c. Each
// source file that included the ID list got its own copy; this file's
// initializers are at 0x004751f0-0x00475640, right before MEMaterial's
// constructor. The material reader and save function use it. The names are
// guesses, and `static` keeps the copies apart.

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

// The guard byte of the folder-textures cleanup below: bit 0 keeps
// g_unk0x522d48's destructor from running twice. The initializer at
// 0x00475650 registers the cleanup with atexit. Its type and name are guesses.
// GLOBAL: GRACHTEN 0x00522c19
char g_unk0x522c19; // name guessed

// Runs at exit: frees the folder-textures CString g_unk0x522d48, unless the
// guard byte's bit 0 already ran it. The initializer at 0x00475650 registers
// this with atexit; the destructor is the tail call the exe keeps. name guessed
// FUNCTION: GRACHTEN 0x00475670
void FUN_00475670() // name guessed
{
    if ((g_unk0x522c19 & 1) != 0) {
        return;
    }
    g_unk0x522c19 |= 1;
    g_unk0x522d48.~CString();
}

// FUNCTION: GRACHTEN 0x00475690
MEMaterial::MEMaterial() : m_unk0x08(0, 0, 0), m_unk0x0c(0, 0, 0), m_unk0x10(0, 0, 0)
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
    m_unk0x08 = g_colorWhite;
    m_unk0x0c = g_colorWhite;
    m_unk0x10 = g_colorWhite;
    m_unk0x14 = 0.0f;
    m_unk0x18 = 0.0f;
    m_unk0x1c = true;
    m_unk0x1d = false;
    m_unk0x1e = false;
    m_unk0x20 = g_unk0x520028;
    m_unk0x24 = g_unk0x520028;
    m_unk0x28 = 1;
    m_unk0x2c = 0;
    m_unk0x38 = false;
    m_unk0x30 = true;
    m_unk0x34 = g_unk0x522d4c;
    m_unk0x39 = true;
    m_unk0x3a = true;
    m_unk0x3b = false;
    m_unk0x3c = 0.5f;
    m_unk0x44 = 1;
    m_unk0x48 = 1.5697963f;
    m_unk0x40 = false;
    m_unk0x4c = true;
    m_unk0x50.Clear();
}

// Whether the two materials look the same; the two floats near 0x3c and 0x48
// only need to be close. name guessed
// FUNCTION: GRACHTEN 0x00475880
bool MEMaterial::IsSame(const MEMaterial& p_other) const
{
    return m_unk0x08 == p_other.m_unk0x08 && m_unk0x0c == p_other.m_unk0x0c && m_unk0x10 == p_other.m_unk0x10
        && m_unk0x14 == p_other.m_unk0x14 && m_unk0x18 == p_other.m_unk0x18 && m_unk0x1c == p_other.m_unk0x1c
        && m_unk0x1d == p_other.m_unk0x1d && m_unk0x1e == p_other.m_unk0x1e
        && strcmp(m_unk0x20, p_other.m_unk0x20) == 0 && strcmp(m_unk0x24, p_other.m_unk0x24) == 0
        && m_unk0x28 == p_other.m_unk0x28 && m_unk0x2c == p_other.m_unk0x2c && m_unk0x38 == p_other.m_unk0x38
        && m_unk0x30 == p_other.m_unk0x30 && m_unk0x34 == p_other.m_unk0x34 && m_unk0x39 == p_other.m_unk0x39
        && m_unk0x3a == p_other.m_unk0x3a && m_unk0x3b == p_other.m_unk0x3b
        && MEExponent(m_unk0x3c - p_other.m_unk0x3c) <= -15 && m_unk0x44 == p_other.m_unk0x44
        && MEExponent(m_unk0x48 - p_other.m_unk0x48) <= -15 && m_unk0x40 == p_other.m_unk0x40;
}

// FUNCTION: GRACHTEN 0x00475a40
void MEMaterial::SetColor(MEColor p_color)
{
    m_unk0x18 = 0.8f;
    m_unk0x08 = p_color;
    m_unk0x0c = p_color;
    m_unk0x14 = 1.0f;
    m_unk0x10 = MEColor(0xff, 0xff, 0xff);
}

// The game's texture folder, where a texture is looked for when the folder
// in g_unk0x522d48 doesn't have it. name guessed
// GLOBAL: GRACHTEN 0x0050f344
const char* g_texturePath = "Media\\Textures\\";

// The path of the texture p_name: in g_unk0x522d48's folder when the file is
// there or the texture cache knows it, else in the game's texture folder on
// the same terms, else p_name itself. names guessed
// FUNCTION: GRACHTEN 0x00475a80
CString MEFindTexturePath(CString p_name)
{
    CString path; // name guessed
    if (strcmp(p_name, g_unk0x520028) == 0) {
        path = g_unk0x520028;
    }
    else if (MEFileExists(MENormalizeName(g_unk0x522d48 + p_name))
             || g_textureCache.Find(MENormalizeName(g_unk0x522d48 + p_name))) {
        path = MENormalizeName(g_unk0x522d48 + p_name);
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
// name guessed
// 99.55%: push_back's call to vector<MEImage*>::_Destroy (a bare `ret 8`)
// goes to the exe's folded copy 0x0040ca20, but two matched functions have
// that code (0x0040ca20 and 0x004a3790), so reccmp can't pair our copy.
// FUNCTION: GRACHTEN 0x00475d40
bool MEMaterial::ReadImage(std::vector<MEImage*>& p_images)
{
    MEImage* image; // name guessed
    if (m_unk0x28 == 7) {
        image = new MEImage(m_unk0x20, m_unk0x24);
    }
    else {
        image = new MEImage(m_unk0x20);
    }
    if (!image || !image->m_ok) {
        delete image;
        return false;
    }
    image->ResizeToPowerOfTwo();
    p_images.push_back(image);
    return true;
}

// Deletes the last image of the list and takes it out. name guessed
inline void DeleteLastImage(std::vector<MEImage*>& p_images)
{
    delete p_images.back();
    p_images.back() = NULL;
    p_images.pop_back();
}

// Takes the first image out of the list. name guessed
inline void RemoveFirstImage(std::vector<MEImage*>& p_images)
{
    p_images.erase(p_images.begin());
}

// Takes all but the first image out of the list. name guessed
inline void RemoveMipmaps(std::vector<MEImage*>& p_images)
{
    p_images.erase(p_images.begin() + 1, p_images.end());
}

// Points a reference to another object. The lines written out in the loader below
// give other registers. name guessed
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
// images are dropped (m_unk0x34 levels, what the 3D API can't hold, and all
// but one without mipmaps), then the colour key or alpha goes in and the 3D API
// makes the texture. names guessed
// The erases go through helpers to spend the inline budget the way the exe
// does: there the first two erases expand but call std::copy (0x0047bd20) and
// the third inlines it. Ours still calls the first erase and the third copy,
// and inlines MERefPtr's Clear, which the exe calls for the loaded texture.
// The exe also sets a stack slot to 0 at the start and to the texture at the
// end and never reads it; that moves `this' to another register.
// FUNCTION: GRACHTEN 0x00475fc0
void MEMaterial::FUN_00475fc0()
{
    if (!g_unk0x522e6c) {
        return;
    }
    if (strcmp(m_unk0x20, g_unk0x520028) == 0) {
        m_unk0x4c = true;
        return;
    }
    MERefPtr<MEReferencable>& texture = m_unk0x50; // name guessed
    {
        const MERefPtr<MEReferencable>& found = MEFindLoadedTexture(m_unk0x20, m_unk0x24, m_unk0x28, m_unk0x34); // name guessed
        if (texture.m_ptr != found.m_ptr) {
            texture.Clear();
            texture.m_ptr = found.m_ptr;
            ((CRefHolder*) &texture)->AddRefHolder();
        }
    }
    if (texture.m_ptr == NULL) {
        std::vector<MEImage*> images;                             // name guessed
        METextureInfo* info = g_textureCache.Find(m_unk0x20);     // name guessed
        bool loaded = info && g_textureCache.Load(info, &images); // name guessed
        if (!loaded) {
            loaded = ReadImage(images);
            if (loaded) {
                MEDebugPrint("Loaded texture %s as a BMP\n", (const char*) m_unk0x20);
            }
        }
        if (loaded) {
            for (int i = 0; i < (int) m_unk0x34; i++) {
                if (images.size() <= 1) {
                    break;
                }
                MEImage* first = images[0]; // name guessed
                if (first->m_width <= 8 || first->m_height <= 8) {
                    break;
                }
                delete first;
                RemoveFirstImage(images);
            }
            while (images.size() > 1 && (images[0]->m_width > g_unk0x522e6c->m_unk0x390 || images[0]->m_height > g_unk0x522e6c->m_unk0x394)) {
                delete images[0];
                RemoveFirstImage(images);
            }
            if (g_unk0x522e6c->m_unk0x3b8 && images.size() > 1) {
                for (unsigned int j = 1; j < images.size(); j++) {
                    delete images[j];
                }
                RemoveMipmaps(images);
            }
            if (images.size() == 1 && (images[0]->m_width > g_unk0x522e6c->m_unk0x390 || images[0]->m_height > g_unk0x522e6c->m_unk0x394)) {
                images[0]->Resize(g_unk0x522e6c->m_unk0x390, g_unk0x522e6c->m_unk0x394);
            }
            for (unsigned int n = 0; n < images.size(); n++) {
                switch (m_unk0x28) {
                case 6:
                    images[n]->ToRGBA();
                    images[n]->SetAlpha((BYTE) m_unk0x2c);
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
            if (m_unk0x3b && !g_unk0x522e6c->VTable0x60()) {
                for (unsigned int m = 0; m < images.size(); m++) {
                    images[m]->ApplyAlphaThreshold((int) (m_unk0x3c * 255.0f), g_unk0x522d50);
                }
            }
            SetRef(texture, g_unk0x522e6c->CreateTexture());
            if (texture.m_ptr == NULL) {
                while (!images.empty()) {
                    DeleteLastImage(images);
                }
                return;
            }
            // The options are the material itself.
            if (!((METexture*) texture.m_ptr)->VTable0x04(images, (const METextureOptions&) *this)) {
                delete texture.m_ptr;
                if (texture.m_ptr) {
                    texture.m_ptr->ReleaseCount();
                    texture.m_ptr = NULL;
                }
            }
            while (!images.empty()) {
                DeleteLastImage(images);
            }
        }
        else {
            MEDebugPrint("%s could not load %s.\n", (const char*) g_unk0x522e6c->GetName(), (const char*) m_unk0x20);
            m_unk0x4c = false;
        }
    }
}

// FUNCTION: GRACHTEN 0x00476530
int MEMaterial::GetUnk0x28Kind() const
{
    switch (m_unk0x28) {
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

// The readers below that ReadMaterial calls out of line.
void ReadParamValueIf(CGameInfoParams& p_params, CGameInfoFile& p_file,
                      const MEIffID& p_id, float* p_out); // 0x00477cc0
void ReadParamBoolIf(CGameInfoParams& p_params, CGameInfoFile& p_file,
                     const MEIffID& p_id, bool* p_out); // 0x00477cf0
void ReadParamULongIf(CGameInfoParams& p_params, CGameInfoFile& p_file,
                      const MEIffID& p_id, unsigned long* p_out); // 0x00477d20
void ReadParamColor(CGameInfoParams& p_params, MEColor* p_color); // 0x00477e90

// Reads a MATR chunk: each of its chunks sets one setting of a material, and
// the reader then looks up the texture for it (MELoadTexture) and puts that
// in p_material. ReadFace (0x004969a0) calls it for the face's material.
// The exe keeps the three readers defined below and the assignment as
// calls; the pragmas keep them out of line here too.
// The exe inlines the material's constructor (0x00475690) here, with three
// out-of-line calls of MEColor() (0x0043ad70). Ours calls the constructor;
// with the colours default-constructed VC6 inlines it, but the three
// MEColor() calls too, which scores lower (79.6% against 81.5%). names guessed
// FUNCTION: GRACHTEN 0x00476570
void ReadMaterial(CGameInfoParams& p_params, CGameInfoFile& p_file, MERefPtr<MEModelPartUnk0x10>* p_material)
{
    if (p_file.m_unk0x10 && p_file.m_unk0x04.m_id == g_idMATR.m_id) {
        MEMaterial material; // name guessed
        if (p_file.NextChunk()) {
            do {
                CGameInfoFile chunk(p_params); // name guessed
                if (chunk.m_unk0x04.m_id == g_idACOL.m_id) {
                    ReadParamColor(p_params, &material.m_unk0x08);
                }
                if (chunk.m_unk0x04.m_id == g_idDCOL.m_id) {
                    ReadParamColor(p_params, &material.m_unk0x0c);
                }
                if (chunk.m_unk0x04.m_id == g_idSCOL.m_id) {
                    ReadParamColor(p_params, &material.m_unk0x10);
                }
                if (chunk.m_unk0x04.m_id == g_idSLVL.m_id) {
                    ReadParamValue(p_params, &material.m_unk0x14);
                }
                if (chunk.m_unk0x04.m_id == g_idGLOS.m_id) {
                    ReadParamValue(p_params, &material.m_unk0x18);
                }
                if (chunk.m_unk0x04.m_id == g_idANIT2.m_id) {
                    ReadParamBool(p_params, &material.m_unk0x1c);
                }
                if (chunk.m_unk0x04.m_id == g_idLGT1.m_id) {
                    ReadParamBool(p_params, &material.m_unk0x1d);
                }
                if (chunk.m_unk0x04.m_id == g_idLGTA.m_id) {
                    ReadParamBool(p_params, &material.m_unk0x1e);
                }
                if (chunk.m_unk0x04.m_id == g_idTEX.m_id) {
                    ReadParamToken(p_params, material.m_unk0x20);
                }
                if (chunk.m_unk0x04.m_id == g_idTEXA.m_id) {
                    ReadParamToken(p_params, material.m_unk0x24);
                }
                if (chunk.m_unk0x04.m_id == g_idTEXE.m_id) {
                    ReadParamULong(p_params, (unsigned long*) &material.m_unk0x28);
                }
                if (chunk.m_unk0x04.m_id == g_idALPH.m_id) {
                    ReadParamLong(p_params, &material.m_unk0x2c);
                }
                if (chunk.m_unk0x04.m_id == g_idREFL.m_id) {
                    ReadParamBool(p_params, &material.m_unk0x38);
                }
                if (chunk.m_unk0x04.m_id == g_idMIPS.m_id) {
                    ReadParamBool(p_params, &material.m_unk0x30);
                }
                if (chunk.m_unk0x04.m_id == g_idZRD.m_id) {
                    ReadParamBool(p_params, &material.m_unk0x39);
                }
                if (chunk.m_unk0x04.m_id == g_idZWR.m_id) {
                    ReadParamBool(p_params, &material.m_unk0x3a);
                }
                if (chunk.m_unk0x04.m_id == g_idATES.m_id) {
                    ReadParamBool(p_params, &material.m_unk0x3b);
                }
                if (chunk.m_unk0x04.m_id == g_idATVL.m_id) {
                    ReadParamValue(p_params, &material.m_unk0x3c);
                }
#pragma inline_depth(0)
                ReadParamULongIf(p_params, chunk, g_idWIND, (unsigned long*) &material.m_unk0x44);
                ReadParamValueIf(p_params, chunk, g_idSMOO, &material.m_unk0x48);
                ReadParamBoolIf(p_params, chunk, g_idDFOG, &material.m_unk0x40);
#pragma inline_depth()
                chunk.Close();
            } while (p_file.NextChunk());
        }
        if (material.m_unk0x28 == 7) {
            material.m_unk0x3b = true;
            material.m_unk0x39 = true;
            material.m_unk0x3a = true;
        }
#pragma inline_depth(0)
        *p_material = (MERefPtr<MEModelPartUnk0x10>&) MELoadTexture(material);
#pragma inline_depth()
    }
    p_file.Close();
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

// The material list. Same layout as the vector, with the hand-written
// destructor the original registers at exit. name guessed
class CMaterialList { // SIZE 0x10, name guessed
public:
    std::allocator<MERefPtr<MEMaterial> > m_allocator; // 0x00, name guessed
    MERefPtr<MEMaterial>* m_first; // 0x04, name guessed
    MERefPtr<MEMaterial>* m_last;  // 0x08, name guessed
    MERefPtr<MEMaterial>* m_end;   // 0x0c, name guessed
    CMaterialList(const std::allocator<MERefPtr<MEMaterial> >& p_allocator = std::allocator<MERefPtr<MEMaterial> >())
        : m_allocator(p_allocator), m_first(NULL), m_last(NULL), m_end(NULL) {}
    ~CMaterialList(); // name guessed
};

// GLOBAL: GRACHTEN 0x00522d38
CMaterialList g_materials;

// The texture list. Same layout as the vector, with the hand-written
// destructor the original registers at exit. name guessed
class CTextureList { // SIZE 0x10, name guessed
public:
    std::allocator<METextureCacheEntry> m_allocator; // 0x00, name guessed
    METextureCacheEntry* m_first; // 0x04, name guessed
    METextureCacheEntry* m_last;  // 0x08, name guessed
    METextureCacheEntry* m_end;   // 0x0c, name guessed
    CTextureList(const std::allocator<METextureCacheEntry>& p_allocator = std::allocator<METextureCacheEntry>())
        : m_allocator(p_allocator), m_first(NULL), m_last(NULL), m_end(NULL) {}
    ~CTextureList(); // name guessed
};

// GLOBAL: GRACHTEN 0x00522c08
CTextureList g_textures;

// The state byte of the two caches, next to the texture list: bit 0 goes with
// the material cleanup below, bit 1 with the texture one.
// Its type and both names are guesses.
// GLOBAL: GRACHTEN 0x00522c18
char g_unk0x522c18; // name guessed

// Drops every cached material and frees the list's buffer; bit 0 of the
// state byte keeps it from running twice. The original manually
// iterates and inlines Release() on each element's pointer, including
// the scalar deleting destructor's inlined null check. Registers:
// esi = iterator (first), edi = last, cl = flag byte. name guessed
// TEMPLATE: GRACHTEN 0x00476d50
// $E346
CMaterialList::~CMaterialList() // name guessed
{
    char al = g_unk0x522c18;
    if ((al & 1) != 0) {
        return;
    }
    MERefPtr<MEMaterial>* first = *(MERefPtr<MEMaterial>**) ((char*) &g_materials + 4); // _First
    MERefPtr<MEMaterial>* last  = *(MERefPtr<MEMaterial>**) ((char*) &g_materials + 8); // _Last
    MERefPtr<MEMaterial>* end   = *(MERefPtr<MEMaterial>**) ((char*) &g_materials + 12); // _End
    char cl = g_unk0x522c18;
    cl |= 1;
    g_unk0x522c18 = cl;
    if (first == last) {
        goto cleanup;
    }
    do {
        MERelease(first->m_ptr);
        ++first;
    } while (first != last);
cleanup:
    operator delete(*(void**) ((char*) &g_materials + 4));
    *(void**) ((char*) &g_materials + 4) = 0;
    *(void**) ((char*) &g_materials + 8) = 0;
    *(void**) ((char*) &g_materials + 12) = 0;
}



// Drops every cached texture and frees the list's buffer; the _atexit thunk
// at 0x00476dd0 registers it, and the state byte keeps it from running twice.
// name guessed
// TEMPLATE: GRACHTEN 0x00476e00
// $E351
CTextureList::~CTextureList() // name guessed
{
    if ((g_unk0x522c18 & 2) != 0) {
        return;
    }
    g_unk0x522c18 |= 2;
    ((std::vector<METextureCacheEntry>&) g_textures).~vector();
}

// A MERefPtr whose parts the loader below calls out of line: the AddRef of its
// constructor (CRefHolder::AddRefHolder, 0x00403f20). Its operator-> is the
// folded 0x0042bc20, which CMenuControlHolder::Get has. name guessed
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

    MEMaterial* m_ptr; // 0x00, name guessed
};

// Small helpers of the loader; the exe has them inlined. names guessed
inline MEMaterial* GetLoadedMaterial(int p_index)
{
    return ((std::vector<MERefPtr<MEMaterial> >&) g_materials)[p_index];
}

inline void AddLoadedMaterial(const MERefPtr<MEMaterial>& p_material)
{
    ((std::vector<MERefPtr<MEMaterial> >&) g_materials).push_back(p_material);
}

// Finds the material in the list of loaded ones, or adds a copy of it with the
// full paths of its two files and loads its texture. names guessed
// 99.11%: the linker folded the vector's insert with the one for MEControl,
// and one return drops the copy through MEReferencable::ReleaseCount
// (0x00404530) where ours calls an out-of-line copy of Release.
// FUNCTION: GRACHTEN 0x00476e60
MERefPtr<MEReferencable> MELoadTexture(const MEMaterial& p_material)
{
    CMaterialHolder copy(new MEMaterial(p_material)); // name guessed
    copy.m_ptr->m_unk0x20 = MEFindTexturePath(MEGetFileName(((MEMaterial*) ((CMenuControlHolder&) copy).Get())->m_unk0x20));
    copy.m_ptr->m_unk0x24 = MEFindTexturePath(MEGetFileName(((MEMaterial*) ((CMenuControlHolder&) copy).Get())->m_unk0x24));
#pragma inline_depth(0) // the exe calls size()
    for (int i = 0; i < (int) ((std::vector<MERefPtr<MEMaterial> >&) g_materials).size(); i++) {
#pragma inline_depth()
        if (GetLoadedMaterial(i) != NULL && GetLoadedMaterial(i)->IsSame(*copy.GetMaterial())) {
            return (MEReferencable*) GetLoadedMaterial(i);
        }
    }
    copy.GetMaterial()->FUN_00475fc0();
    AddLoadedMaterial((MERefPtr<MEMaterial>&) copy);
    FUN_00477160(copy.GetMaterial());
    return (MEReferencable*) copy.GetMaterial();
}

// Adds the material's texture to g_textures unless an entry for the same
// files, format and m_unk0x34 is there already. name guessed
// FUNCTION: GRACHTEN 0x00477160
void FUN_00477160(MEMaterial* p_material)
{
    if (p_material && !p_material->m_unk0x20.IsEmpty() && p_material->m_unk0x50.m_ptr) {
        MEReferencable* texture = MEFindLoadedTexture(p_material->m_unk0x20, p_material->m_unk0x24, p_material->m_unk0x28, p_material->m_unk0x34); // name guessed
        if (texture == NULL) {
            ((std::vector<METextureCacheEntry>&) g_textures).push_back(METextureCacheEntry());
            ((std::vector<METextureCacheEntry>&) g_textures).back().m_name = p_material->m_unk0x20;
            ((std::vector<METextureCacheEntry>&) g_textures).back().m_unk0x04 = p_material->m_unk0x24;
            ((std::vector<METextureCacheEntry>&) g_textures).back().m_unk0x08 = p_material->m_unk0x28;
            ((std::vector<METextureCacheEntry>&) g_textures).back().m_unk0x0c = p_material->m_unk0x34;
            ((std::vector<METextureCacheEntry>&) g_textures).back().m_texture = p_material->m_unk0x50;
        }
    }
}

// The texture already loaded from the files p_name and p_alpha (looked for
// as MEFindTexturePath does) for the format p_format and p_unk, or NULL. The
// alpha file counts only for the formats 4 to 6. names guessed
// FUNCTION: GRACHTEN 0x00477350
MERefPtr<MEReferencable> MEFindLoadedTexture(const CString& p_name, const CString& p_alpha, int p_format, int p_unk)
{
    if (p_name.IsEmpty()) {
        return NULL;
    }
    CString name = MEFindTexturePath(MEGetFileName(p_name));    // name guessed
    CString alpha = MEFindTexturePath(MEGetFileName(p_alpha)); // name guessed
    for (METextureCacheEntry* entry = ((std::vector<METextureCacheEntry>&) g_textures).begin(); entry != ((std::vector<METextureCacheEntry>&) g_textures).end(); entry++) { // name guessed
        bool formatCounts = p_format == 4 || p_format == 5 || p_format == 6; // name guessed
        if (p_unk == entry->m_unk0x0c && (!formatCounts || p_format == entry->m_unk0x08)
            && strcmp(name, entry->m_name) == 0 && strcmp(alpha, entry->m_unk0x04) == 0) {
            return entry->m_texture;
        }
    }
    return NULL;
}

// FUNCTION: GRACHTEN 0x00477510
void FUN_00477510()
{
    for (int i = 0; i < (int) ((std::vector<MERefPtr<MEMaterial> >&) g_materials).size(); i++) {
        ((std::vector<MERefPtr<MEMaterial> >&) g_materials)[i]->FUN_00475fc0();
        FUN_00477160(((std::vector<MERefPtr<MEMaterial> >&) g_materials)[i]);
    }
}

// FUNCTION: GRACHTEN 0x00477550
void FUN_00477550()
{
    ((std::vector<METextureCacheEntry>&) g_textures).clear();
    for (int i = 0; i < (int) ((std::vector<MERefPtr<MEMaterial> >&) g_materials).size(); i++) {
        if (((std::vector<MERefPtr<MEMaterial> >&) g_materials)[i]) {
            ((std::vector<MERefPtr<MEMaterial> >&) g_materials)[i]->m_unk0x50.Clear();
        }
    }
}

// Empties the material and texture lists: each erase copies the empty tail
// over the head (dead), destroys the elements and moves _Last to _First.
// name guessed
// FUNCTION: GRACHTEN 0x004775e0
void FUN_004775e0()
{
    ((std::vector<MERefPtr<MEMaterial> >&) g_materials).clear();
    ((std::vector<METextureCacheEntry>&) g_textures).clear();
}

// Drops the materials and textures nothing but the caches holds any more.
// name guessed
// 50.60%: the original calls the material list's _Destroy (0x004778b0) and
// the texture entry's assignment (0x00477e10) out of line where ours inlines
// them; the rest follows from that.
// FUNCTION: GRACHTEN 0x004776c0
void FUN_004776c0()
{
    for (int i = 0; i < (int) ((std::vector<MERefPtr<MEMaterial> >&) g_materials).size(); i++) {
        if (((std::vector<MERefPtr<MEMaterial> >&) g_materials)[i]->m_refCount == 1) {
            ((std::vector<MERefPtr<MEMaterial> >&) g_materials).erase(((std::vector<MERefPtr<MEMaterial> >&) g_materials).begin() + i);
            i--;
        }
    }
    for (int j = 0; j < (int) ((std::vector<METextureCacheEntry>&) g_textures).size(); j++) {
        if (((std::vector<METextureCacheEntry>&) g_textures)[j].m_texture->m_refCount == 1) {
            ((std::vector<METextureCacheEntry>&) g_textures).erase(((std::vector<METextureCacheEntry>&) g_textures).begin() + j);
            j--;
        }
    }
}

// FUNCTION: GRACHTEN 0x00477810
int FUN_00477810()
{
    int total = 0; // name guessed
    for (int i = 0; i < (int) ((std::vector<METextureCacheEntry>&) g_textures).size(); i++) {
        METexture* texture = (METexture*) (MEReferencable*) ((std::vector<METextureCacheEntry>&) g_textures)[i].m_texture; // name guessed
        if (texture) {
            total += texture->m_unk0x10;
        }
    }
    return total;
}

// The material reader (ReadMaterial, 0x00476570) reads a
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

// MELoadTexture (0x004775e0, not decompiled yet) adds its entries to
// g_textures; the exe keeps that list's insert (0x00477920) and the entry's
// copy (0x00477d90) out of line. name guessed
#pragma inline_depth(0)
void FUN_texture_vector_holder(const METextureCacheEntry& p_entry) // name guessed
{
    ((std::vector<METextureCacheEntry>&) g_textures).insert(((std::vector<METextureCacheEntry>&) g_textures).end(), 2, p_entry);
}
#pragma inline_depth()
