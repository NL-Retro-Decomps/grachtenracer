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
    static CString s_textureFolder; // name guessed, the first folder searched for a texture

    MEMaterial();
    // FUNCTION: GRACHTEN 0x00475730
    // MEMaterial::`scalar deleting destructor'
    virtual ~MEMaterial();

    void Reset();                  // name guessed: back to white and the defaults
    bool IsSame(const MEMaterial& p_other) const; // name guessed
    void SetColor(MEColor p_color); // name guessed: sets 0x08 and 0x0c, white for 0x10
    int GetUnk0x28Kind() const;    // name guessed: 1, 2 or 3 for m_unk0x28 from 2 to 7, else 0
    bool ReadImage(std::vector<MEImage*>& p_images); // 0x00475d40, name guessed
    void FUN_00475fc0();           // 0x00475fc0, loads the texture

    MEColor m_unk0x08;                    // 0x08
    MEColor m_unk0x0c;                    // 0x0c
    MEColor m_unk0x10;                    // 0x10
    float m_unk0x14;                      // 0x14
    float m_unk0x18;                      // 0x18
    bool m_unk0x1c;                       // 0x1c
    bool m_unk0x1d;                       // 0x1d
    bool m_unk0x1e;                       // 0x1e
    CString m_unk0x20;                    // 0x20
    CString m_unk0x24;                    // 0x24
    int m_unk0x28;                        // 0x28
    long m_unk0x2c;                       // 0x2c, saved through WriteParamLong (ALPH)
    bool m_unk0x30;                       // 0x30
    undefined4 m_unk0x34;                 // 0x34
    bool m_unk0x38;                       // 0x38
    bool m_unk0x39;                       // 0x39
    bool m_unk0x3a;                       // 0x3a
    bool m_unk0x3b;                       // 0x3b
    float m_unk0x3c;                      // 0x3c
    bool m_unk0x40;                       // 0x40
    int m_unk0x44;                        // 0x44
    float m_unk0x48;                      // 0x48
    bool m_unk0x4c;                       // 0x4c
    MERefPtr<MEReferencable> m_unk0x50;   // 0x50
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

template <>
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

class CGameInfoParams;
void WriteMaterial(CGameInfoParams& p_params, MERefPtr<MEMaterial>* p_material); // 0x004768f0, name guessed

CString MEFindTexturePath(CString p_name); // 0x00475a80, name guessed
MERefPtr<MEReferencable> MEFindLoadedTexture(const CString& p_name, const CString& p_alpha, int p_format, int p_unk); // 0x00477350, name guessed
MERefPtr<MEReferencable> MELoadTexture(const MEMaterial& p_material); // name guessed: finds or loads the texture the material names
void FUN_00477160(MEMaterial* p_material); // name guessed, loads the material's textures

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
// and fields guessed; MELoadTexture fills them.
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
    CString m_unk0x04;                  // 0x04
    int m_unk0x08;                      // 0x08
    int m_unk0x0c;                      // 0x0c
    MERefPtr<MEReferencable> m_texture; // 0x10
};

// The material and texture lists used by MELoadTexture. Names guessed.
class MEMaterialCache { // name guessed
public:
    static std::vector<MERefPtr<MEMaterial> > s_materials; // name guessed
    static std::vector<METextureCacheEntry> s_textures; // name guessed
};

void FUN_004776c0(); // name guessed: drops the materials and textures only the caches hold
int FUN_00477810(); // name guessed: adds up m_unk0x10 (the memory size?) of every cached texture

#endif // MEMATERIAL_H
