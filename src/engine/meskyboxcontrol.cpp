#include "engine/mecontrol.h"
#include "engine/me3dapi.h"
#include "engine/mevertexbuffer.h"
#include "engine/mematerial.h"
#include "game/unknowns.h" // CRefHolder::AddRefHolder (0x00403f20)
#pragma hdrstop

// The names of the six sides; the constructor takes them off the texture's
// name and puts each back on for its side. name guessed
// GLOBAL: GRACHTEN 0x0050f5c0
static const char* g_skyBoxSides[6] = {"FRONT.BMP", "BACK.BMP", "RIGHT.BMP", "LEFT.BMP", "TOP.BMP", "BOTTOM.BMP"};

// Half the box's size. name guessed
// GLOBAL: GRACHTEN 0x004ee81c
static const float g_skyBoxSize = 10.0f;

// The vertex's texture coordinate is a two-float vector the original assigns
// as a whole. name guessed
static inline MEVector2& TexCoordOf(MEVertex& p_vertex)
{
    return *(MEVector2*) p_vertex.m_texCoord;
}

// The texture a loaded material holds (MELoadTexture). name guessed
static inline METexture* TextureOf(MEMaterial* p_material)
{
    const MERefPtr<MEReferencable>& texture = p_material->m_unk0x50; // name guessed
    return (METexture*) (MEReferencable*) texture;
}

// The first and last texel centres across p_texture, as texture
// coordinates. names guessed
static inline float NearU(const METexture& p_texture)
{
    return 0.5f / p_texture.m_unk0x08;
}

static inline float NearV(const METexture& p_texture)
{
    return 0.5f / p_texture.m_unk0x0c;
}

static inline float FarU(const METexture& p_texture)
{
    return (p_texture.m_unk0x08 - 0.5f) / p_texture.m_unk0x08;
}

static inline float FarV(const METexture& p_texture)
{
    return (p_texture.m_unk0x0c - 0.5f) / p_texture.m_unk0x0c;
}

// Puts p_texture on the face: the reference changes through the out-of-line
// MEReferencable::ReleaseCount (0x00404530) and CRefHolder::AddRefHolder
// (0x00403f20). name guessed
static inline void SetTexture(MEFace& p_face, const MERefPtr<MEReferencable>& p_texture)
{
    MERefPtr<MEModelPartUnk0x10>& texture = p_face.m_unk0x04; // name guessed
    if (texture.m_ptr != (MEModelPartUnk0x10*) p_texture.m_ptr) {
        if (texture.m_ptr) {
            texture.m_ptr->ReleaseCount();
            texture.m_ptr = NULL;
        }
        texture.m_ptr = (MEModelPartUnk0x10*) p_texture.m_ptr;
        ((CRefHolder*) &texture)->AddRefHolder();
    }
}

// A box of 20 around the camera with a texture on each side: the texture's
// name with each side's name in turn, FRONT.BMP to BOTTOM.BMP. Without
// p_withBottom the bottom is left out. The texture coordinates stay half a
// texel inside the edges. names guessed
// FUNCTION: GRACHTEN 0x00486370
MESkyBoxControl::MESkyBoxControl(const char* p_texture, bool p_withBottom)
{
    m_unk0x18 = false;
    if (p_texture == NULL || *p_texture == '\0') {
        return;
    }
    m_faceCount = p_withBottom ? 6 : 5;
    CString name(p_texture); // name guessed
    name.MakeUpper();
    for (int i = 0; i < m_faceCount; i++) {
        name.Replace(g_skyBoxSides[i], "");
    }
    MEMaterial material; // name guessed
    material.m_unk0x39 = false;
    material.m_unk0x3a = false;
    material.m_unk0x1c = false;
    material.m_unk0x30 = false;
    material.m_unk0x40 = true;
    MEVertex corners[8]; // name guessed
    corners[0].m_position = MEVector3(-g_skyBoxSize, -g_skyBoxSize, g_skyBoxSize);
    corners[1].m_position = MEVector3(g_skyBoxSize, -g_skyBoxSize, g_skyBoxSize);
    corners[2].m_position = MEVector3(g_skyBoxSize, -g_skyBoxSize, -g_skyBoxSize);
    corners[3].m_position = MEVector3(-g_skyBoxSize, -g_skyBoxSize, -g_skyBoxSize);
    corners[4].m_position = MEVector3(-g_skyBoxSize, g_skyBoxSize, g_skyBoxSize);
    corners[5].m_position = MEVector3(g_skyBoxSize, g_skyBoxSize, g_skyBoxSize);
    corners[6].m_position = MEVector3(g_skyBoxSize, g_skyBoxSize, -g_skyBoxSize);
    corners[7].m_position = MEVector3(-g_skyBoxSize, g_skyBoxSize, -g_skyBoxSize);
    for (int j = 0; j < 8; j++) {
        corners[j].m_color = g_colorWhite;
    }
    int a, b, c, d; // name guessed: the side's corners, counter-clockwise
    for (int side = 0; side < m_faceCount; side++) { // name guessed
        switch (side) {
        case 0:
            a = 0;
            b = 4;
            c = 5;
            d = 1;
            break;
        case 1:
            a = 2;
            b = 6;
            c = 7;
            d = 3;
            break;
        case 2:
            a = 1;
            b = 5;
            c = 6;
            d = 2;
            break;
        case 3:
            a = 3;
            b = 7;
            c = 4;
            d = 0;
            break;
        case 4:
            a = 4;
            b = 7;
            c = 6;
            d = 5;
            break;
        case 5:
            a = 3;
            b = 0;
            c = 1;
            d = 2;
            break;
        }
        material.m_unk0x20 = name + g_skyBoxSides[side];
        SetTexture(m_faces[side], MELoadTexture(material));
        MEMaterial* loaded = (MEMaterial*) (MEReferencable*) m_faces[side].m_unk0x04.m_ptr; // name guessed
        if (loaded->m_unk0x50) {
            TexCoordOf(corners[a]) = MEVector2(NearU(*TextureOf(loaded)), FarV(*TextureOf(loaded)));
            TexCoordOf(corners[b]) = MEVector2(NearU(*TextureOf(loaded)), NearV(*TextureOf(loaded)));
            TexCoordOf(corners[c]) = MEVector2(FarU(*TextureOf(loaded)), NearV(*TextureOf(loaded)));
            TexCoordOf(corners[d]) = MEVector2(FarU(*TextureOf(loaded)), FarV(*TextureOf(loaded)));
        }
        MEFaceBuilder builder(&m_faces[side]); // name guessed
        builder.AddTriangle(corners[a], corners[b], corners[c]);
        builder.AddTriangle(corners[a], corners[c], corners[d]);
        builder.Finish();
    }
    m_unk0x18 = true;
}

// FUNCTION: GRACHTEN 0x00486a00
float MESkyBoxControl::VTable0x1c()
{
    return 10004.0f;
}

// FUNCTION: GRACHTEN 0x00486a10
CString MESkyBoxControl::GetName()
{
    return "SkyBox";
}

// FUNCTION: GRACHTEN 0x00486ac0
void MESkyBoxControl::VTable0x0c()
{
    if (m_unk0x18) {
        METransform matrix = m_matrix;
        matrix.SetPosition(g_unk0x522e6c->m_unk0x300.GetPosition());
        g_unk0x522e6c->FUN_00479850();
        g_unk0x522e6c->VTable0x18(matrix);
        for (int i = 0; i < m_faceCount; i++) {
            g_unk0x522e6c->DrawFace(&m_faces[i]);
        }
        g_unk0x522e6c->FUN_00479870();
    }
}
