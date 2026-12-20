#include "engine/mecontrol.h"
#include "engine/mematerial.h"
#include "engine/mescriptreader.h"
#include "engine/mevertexbuffer.h"
#include "engine/meutil.h"

// The texture coordinates use the same eight-byte copy as the map
// corners. The linker folds their vector inserts at 0x00448de0.
namespace std {
template<>
inline void allocator<MEVector2>::construct(MEVector2* p_dest, const MEVector2& p_coord)
{
#pragma inline_depth(0)
    _Construct(p_dest, p_coord);
#pragma inline_depth()
}
}

// The loader of the text models that start with FILE, in a file of its own
// between two guard initializers (0x004ab050, 0x004acbc0). MEModel::Load
// calls it. name guessed

// The vertex and texture-coordinate numbers of the polygon being read; a
// polygon has at most 20 corners. names guessed
// GLOBAL: GRACHTEN 0x0052471c
int g_polygonTexCoords[20];

// GLOBAL: GRACHTEN 0x0052476c
int g_polygonVertices[20];

extern char g_unk0x520028[]; // the empty string, in game/module.cpp

// name guessed
static inline void SetShading(const CString& p_mode, bool& p_smooth, float& p_angle)
{
    if (p_mode == "None") {
        p_smooth = false;
        p_angle = 0.0f;
    }
    else if (p_mode == "Flat") {
        p_smooth = true;
        p_angle = 0.0f;
    }
    else if (p_mode == "Gouraud") {
        p_smooth = true;
        p_angle = 1.5697963f;
    }
}

// name guessed
static inline bool IsTextured(int p_type)
{
    return p_type == 2;
}

// Effective match. The texture index and coordinate base use ecx and ebx
// in the opposite order at 0x004abd20.
// FUNCTION: GRACHTEN 0x004ab070
bool MEModel::LoadFILE(const CString& p_file)
{
    std::vector<MEMaterial> textures;  // name guessed
    std::vector<MEColor> colours;      // name guessed
    std::vector<MEVector3> vertices;   // name guessed
    std::vector<MEVector2> texCoords;  // name guessed
    float scale = 1.0f;                // name guessed
    float smoothAngle = 1.5697963f;    // name guessed: just under a right angle
    bool smooth = true;                // name guessed
    int blend;                         // name guessed

    MEScriptReader reader(p_file, 0, 1); // name guessed
    if (!reader.m_unk0x00) {
        return false;
    }

    g_unk0x522d48 = (const char*) MEGetFolder(p_file);
    MEModelPart* part = NULL; // name guessed

    while (reader.NextLine()) {
        CString word = reader.GetWord(0); // name guessed
        if (word == g_unk0x520028) {
        }
        else if (word == "Filetype") {
            if (reader.GetWord(1) != "MEObject") {
                return false;
            }
        }
        else if (word == "Name") {
            if (part == NULL) {
                m_name = reader.GetWord(1);
            }
            else {
                part->m_unk0x08 = (const char*) reader.GetWord(1);
            }
        }
        else if (word == "Scale") {
            scale = reader.GetFloat(1);
        }
        else if (word == "Colours") {
            colours.clear();
            int count = reader.GetInt(1); // name guessed
            for (int i = 0; i < count; i++) {
                reader.NextLine();
                int blue = reader.GetInt(2);  // name guessed
                int green = reader.GetInt(1); // name guessed
                int red = reader.GetInt(0);   // name guessed
                colours.push_back(MEColor(red, green, blue));
            }
        }
        else if (word == "Textures") {
            int count = reader.GetInt(1); // name guessed
            textures.clear();
            for (int i = 0; i < count; i++) {
                reader.NextLine();
                CString name = reader.GetWord(0); // name guessed
                CString mode = reader.GetWord(1); // name guessed
                if (mode == "None" || mode == g_unk0x520028) {
                    blend = 1;
                }
                else if (mode == "Additive") {
                    blend = 2;
                }
                else if (mode == "Subtractive") {
                    blend = 3;
                }
                else if (mode == "TransparentBlack") {
                    blend = 4;
                }
                else if (mode == "TransparentAlpha") {
                    blend = 7;
                }
                MEMaterial material; // name guessed
                material.m_unk0x20 = name;
                material.m_unk0x28 = blend;
                textures.push_back(material);
            }
        }
        else if (word == "SubObjects") {
            reader.GetInt(1);
        }
        else if (word == "SubObject") {
            part = AddPart();
        }
        else if (word == "Vertices") {
            int count = reader.GetInt(1); // name guessed
            if (count > 0) {
                vertices.clear();
                for (int i = 0; i < count; i++) {
                    reader.NextLine();
                    vertices.push_back(MEVector3(reader.GetFloat(0), reader.GetFloat(1), reader.GetFloat(2)));
                }
            }
        }
        else if (word == "TextureVertices") {
            int count = reader.GetInt(1); // name guessed
            if (count > 0) {
                texCoords.clear();
                for (int i = 0; i < count; i++) {
                    reader.NextLine();
                    texCoords.push_back(MEVector2(reader.GetFloat(0), reader.GetFloat(1)));
                }
            }
        }
        else if (word == "Polygons") {
            int count = reader.GetInt(1); // name guessed
            if (count > 0) {
                MEFaceBuilder builder(&part->m_face); // name guessed
                for (int i = 0; i < count; i++) {
                    reader.NextLine();
                    int type = reader.GetInt(0);     // name guessed
                    int corners = reader.GetInt(1);  // name guessed
                    int j;
                    for (j = 0; j < corners; j++) {
                        g_polygonVertices[j] = reader.GetInt(j + 2);
                    }
                    int colour = reader.GetInt(corners + 2); // name guessed
                    if (IsTextured(type)) {
                        for (j = 0; j < corners; j++) {
                            g_polygonTexCoords[j] = reader.GetInt(corners + 3 + j);
                        }
                    }
                    int texture = -1; // name guessed
                    if (IsTextured(type)) {
                        texture = reader.GetInt(corners * 2 + 3);
                    }
                    if (i == 0) {
                        MEMaterial material; // name guessed
                        material.SetColor(colours[colour]);
                        if (texture != -1) {
                            material.m_unk0x20 = textures[texture].m_unk0x20;
                            material.m_unk0x28 = textures[texture].m_unk0x28;
                        }
                        material.m_unk0x48 = smoothAngle;
                        material.m_unk0x1c = smooth;
                        MERefPtr<MEReferencable> loaded = MELoadTexture(material); // name guessed
                        part->m_face.m_unk0x04 = (MEModelPartUnk0x10*) (MEReferencable*) loaded;
                    }
                    MEVertex vertex[20]; // name guessed
                    for (j = 0; j < corners; j++) {
                        vertex[j].m_position = vertices[g_polygonVertices[j]];
                        vertex[j].m_color = colours[colour];
                        if (texture >= 0) {
                            int index = g_polygonTexCoords[j]; // name guessed
                            const MEVector2& uv = texCoords[index]; // name guessed
                            vertex[j].m_texCoord[0] = uv.m_x;
                            vertex[j].m_texCoord[1] = uv.m_y;
                        }
                    }
                    for (j = 0; j < corners - 2; j++) {
                        builder.AddTriangle(vertex[0], vertex[j + 1], vertex[j + 2]);
                    }
                }
                builder.Finish();
                part->UpdateBounds();
            }
        }
        else if (word == "Matrices") {
            int count = reader.GetInt(1); // name guessed
            if (count > 0) {
                METransform matrix; // name guessed
                for (int i = 0; i < count; i++) {
                    reader.NextLine();
                    float time = reader.GetFloat(0); // name guessed
                    int k = 1;
                    for (int row = 0; row < 3; row++) {
                        for (int column = 0; column < 4; column++) {
                            matrix.m_unk0x00[row * 4 + column] = reader.GetFloat(k);
                            k++;
                        }
                    }
                    part->m_unk0x3c.push_back(MEModelPartUnk0x3c((int) (time * 1000.0f), matrix));
                }
            }
        }
        else if (word == "Shading") {
            if (part != NULL && part->m_face.m_unk0x04 != NULL) {
                CString mode = reader.GetWord(1); // name guessed
                SetShading(mode, smooth, smoothAngle);
            }
        }
    }

    if (scale != 1.0f) {
        Transform(METransform(scale));
    }

    FUN_00482300();
    return true;
}
