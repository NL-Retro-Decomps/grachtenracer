/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
#ifndef MEMATERIAL_H
#define MEMATERIAL_H

#include <vector>

#include "engine/me3dapi.h"
#include "engine/mereferencable.h"

class MEImage;

// The class chain comes from the RTTI. Members are known from the constructor,
// the destructor and Reset; their names are guesses.
// VTABLE: GRACHTEN 0x004ee4c4
// SIZE 0x54
class MEMaterial : public MEReferencable {
public:
    static CString s_textureFolder; // the first folder searched for a texture

    MEMaterial();
    // FUNCTION: GRACHTEN 0x00475730
    // MEMaterial::`scalar deleting destructor'
    virtual ~MEMaterial();

    void Reset(); // back to white and the defaults
    bool IsSame(const MEMaterial& p_other) const;
    void SetColor(MEColor p_color);                  // the ambient and diffuse colour; white highlights
    int GetBlendMode() const;                        // for ME3DAPI::SetBlendMode
    bool ReadImage(std::vector<MEImage*>& p_images); // 0x00475d40
    void LoadTexture();                              // 0x00475fc0, fills m_texture

    MEColor m_ambientColour;            // 0x08
    MEColor m_diffuseColour;            // 0x0c
    MEColor m_specularColour;           // 0x10
    float m_specularLevel;              // 0x14
    float m_glossiness;                 // 0x18
    bool m_lighten;                     // 0x1c, the lights of the world change its colour
    bool m_lightOnce;                   // 0x1d, the light is worked out once and kept
    bool m_lightOnlyAmbient;            // 0x1e
    CString m_textureFilename;          // 0x20
    CString m_alphaFilename;            // 0x24
    int m_textureEffect;                // 0x28, 1 none, 2 additive, 3 subtractive, 4 black is transparent, 5 white is, 6 all by m_alpha, 7 by the alpha file
    long m_alpha;                       // 0x2c
    bool m_mipmaps;                     // 0x30
    undefined4 m_skipLevels;            // 0x34, how many of the largest mipmap levels to leave out
    bool m_reflectionMapping;           // 0x38, MEFace::MapReflection places the texture
    bool m_depthTest;                   // 0x39
    bool m_depthWrite;                  // 0x3a
    bool m_alphaTest;                   // 0x3b
    float m_alphaTestReference;         // 0x3c
    bool m_disableFog;                  // 0x40
    int m_winding;                      // 0x44, for ME3DAPI::SetCullMode
    float m_smoothingAngle;             // 0x48
    bool m_ok;                          // 0x4c, false when the texture could not be loaded
    MERefPtr<MEReferencable> m_texture; // 0x50, a METexture
};

template <>
class MERefPtr<MEMaterial> { // SIZE 0x04
public:
    MERefPtr() : m_ptr(NULL) {}

    MERefPtr(MEMaterial* p_ptr) : m_ptr(p_ptr)
    {
        if (m_ptr) {
            m_ptr->AddRef();
        }
    }

    MERefPtr(const MERefPtr<MEMaterial>& p_other) : m_ptr(p_other.m_ptr)
    {
        if (m_ptr) {
            m_ptr->AddRef();
        }
    }

    ~MERefPtr() { Clear(); }

    MERefPtr<MEMaterial>& operator=(const MERefPtr<MEMaterial>& p_other)
    {
        if (m_ptr != p_other.m_ptr) {
            Clear();
            m_ptr = p_other.m_ptr;
            AddRefHolder(); // name guessed
        }
        return *this;
    }

    MERefPtr<MEMaterial>& operator=(MEMaterial* p_ptr)
    {
        if (m_ptr != p_ptr) {
            Clear();
            m_ptr = p_ptr;
            if (m_ptr) {
                m_ptr->AddRef();
            }
        }
        return *this;
    }

    void AddRefHolder(); // name guessed

    MEMaterial* operator->() const { return m_ptr; }
    operator MEMaterial*() const { return m_ptr; }

    bool operator==(MEMaterial* p_ptr) const { return m_ptr == p_ptr; }

    void Clear()
    {
        if (m_ptr) {
            m_ptr->Release();
            m_ptr = NULL;
        }
    }

    MEMaterial* m_ptr; // 0x00, name guessed
};

inline void MERefPtr<MEMaterial>::AddRefHolder()
{
    if (m_ptr) {
        m_ptr->AddRef();
    }
}


// std::vector<MEMaterial>'s insert and what it calls, out of line for
// MEModel::LoadFILE (engine/memodelfile.cpp). names guessed
// TEMPLATE: GRACHTEN 0x004ac1e0
// ??1?$vector@VMEMaterial@@V?$allocator@VMEMaterial@@@std@@@std@@QAE@XZ

// TEMPLATE: GRACHTEN 0x004ac230
// ?_Destroy@?$vector@VMEMaterial@@V?$allocator@VMEMaterial@@@std@@@std@@IAEXPAVMEMaterial@@0@Z

// TEMPLATE: GRACHTEN 0x004ac260
// ?insert@?$vector@VMEMaterial@@V?$allocator@VMEMaterial@@@std@@@std@@QAEXPAVMEMaterial@@IABV3@@Z

// TEMPLATE: GRACHTEN 0x004ac9d0
// ?_Construct@std@@YAXPAVMEMaterial@@ABV2@@Z

// TEMPLATE: GRACHTEN 0x004ac560
// ?insert@?$vector@UMEVector3@@V?$allocator@UMEVector3@@@std@@@std@@QAEXPAUMEVector3@@IABU3@@Z

// TEMPLATE: GRACHTEN 0x004ac850
// ?copy@std@@YAPAVMEMaterial@@PAV2@00@Z

// TEMPLATE: GRACHTEN 0x004ac960
// ?copy@std@@YAPAUMEVector3@@PAU2@00@Z

// TEMPLATE: GRACHTEN 0x004ac9a0
// ?copy@std@@YAPAUMEVector2@@PAU2@00@Z

// The compiler's assignment, member by member.
// FUNCTION: GRACHTEN 0x004acae0
// MEMaterial::operator=

class MEIFFOStream;
void WriteMaterial(MEIFFOStream& p_writer, MERefPtr<MEMaterial>* p_material); // 0x004768f0, name guessed

CString MEFindTexturePath(CString p_name); // 0x00475a80
MERefPtr<MEReferencable> MEFindLoadedTexture(const CString& p_name, const CString& p_alpha, int p_textureEffect, int p_skipLevels); // 0x00477350
MERefPtr<MEReferencable> MELoadMaterial(const MEMaterial& p_material); // 0x00476e60, the loaded material that is the same, or a new one
void MECacheTexture(MEMaterial* p_material); // 0x00477160, adds its texture to s_textures

// VC6 guards the destructor of the shared texture folder with bit zero.
// GLOBAL: GRACHTEN 0x00522c19
// $S344

// VC6 shares a second guard between the two static cache vectors.
// GLOBAL: GRACHTEN 0x00522c18
// $S350

// Exit routines for the material and texture caches in mematerial.cpp.
// TEMPLATE: GRACHTEN 0x00476d50
// $E349

// TEMPLATE: GRACHTEN 0x00476e00
// $E355

// One loaded texture. Its assignment and destructor are the compiler's. Name
// and fields guessed; MELoadMaterial fills them.
// SYNTHETIC: GRACHTEN 0x00477e10
// METextureCacheEntry::operator=

// SYNTHETIC: GRACHTEN 0x004772d0
// METextureCacheEntry::~METextureCacheEntry

// TEMPLATE: GRACHTEN 0x004778f0
// std::vector<METextureCacheEntry,std::allocator<METextureCacheEntry> >::_Destroy

// TEMPLATE: GRACHTEN 0x00477920
// ?insert@?$vector@UMETextureCacheEntry@@V?$allocator@UMETextureCacheEntry@@@std@@@std@@QAEXPAUMETextureCacheEntry@@IABU3@@Z

// TEMPLATE: GRACHTEN 0x00477d90
// ?_Construct@std@@YAXPAUMETextureCacheEntry@@ABU2@@Z

struct METextureCacheEntry { // SIZE 0x14
    CString m_name;                     // 0x00
    CString m_alphaName;                // 0x04
    int m_textureEffect;                // 0x08
    int m_skipLevels;                   // 0x0c
    MERefPtr<MEReferencable> m_texture; // 0x10
};

// The material and texture lists used by MELoadMaterial.
class MEMaterialCache {
public:
    static std::vector<MERefPtr<MEMaterial> > s_materials;
    static std::vector<METextureCacheEntry> s_textures;
};

void MEReleaseUnusedMaterials(); // 0x004776c0, those only the lists still hold
int MEGetTextureMemory(); // 0x00477810, in bytes

#endif // MEMATERIAL_H
