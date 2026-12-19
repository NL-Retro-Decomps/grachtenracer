#include "engine/mecontrol.h"
#include "engine/mematerial.h"
#include "engine/mescriptreader.h"
#include "engine/mevertexbuffer.h"
#include "engine/meutil.h"

#include <algorithm>
#include <math.h>

// The loader of the text models that start with ME00, in a file of its own
// between the FILE loader and meutil.cpp. MEModel::Load calls it. name guessed

extern char g_unk0x520028[]; // the empty string, in game/module.cpp

// The loader's points and texture coordinates start at zero, which MEVector3's
// and MEVector2's own constructors don't do. names guessed
struct CModelPoint : public MEVector3 {
    CModelPoint() : MEVector3(0.0f, 0.0f, 0.0f) {}
    CModelPoint(float p_x, float p_y, float p_z) : MEVector3(p_x, p_y, p_z) {}
};

struct CModelTexCoord : public MEVector2 {
    CModelTexCoord() : MEVector2(0.0f, 0.0f) {}
    CModelTexCoord(float p_x, float p_y) : MEVector2(p_x, p_y) {}
};

// The exe has the list of choice lists' copy and _Destroy out of line too; this
// unused function keeps them in the build. The derived class is only there so
// the protected member can be named. names guessed
struct CModelChoiceListsHolder : std::vector<MEModelChoiceList> {
    static void Keep(); // name guessed
};

// 94.05%. What still differs is VC6's inline budget: the original calls
// ReleaseCount when it replaces the texture of "Material n", and calls _Ufill,
// size and _Destroy in the inlined push_backs of the matrices and the point
// lights, where this build still has budget left to inline them.
// FUNCTION: GRACHTEN 0x004ad040
bool MEModel::LoadME00(const CString& p_file)
{
    CModelPoint* vertices = NULL;      // name guessed
    CModelTexCoord* texCoords = NULL;  // name guessed
    std::vector<MEMaterial> materials; // name guessed

    MEScriptReader reader(p_file, 0, 1); // name guessed
    if (!reader.m_unk0x00) {
        return false;
    }

    g_unk0x522d48 = (const char*) MEGetFolder(p_file);
    MEModelPart* part = NULL; // name guessed

    while (reader.NextLine()) {
        CString word = reader.GetWord(0); // name guessed
        int words = reader.m_line.m_wordCount; // name guessed
        if (word == g_unk0x520028) {
        }
        else if (word == "ME00") {
        }
        else if (word == "Name") {
            if (part != NULL) {
                part->m_unk0x08 = (const char*) reader.GetWord(1);
            }
            else {
                m_name = (const char*) reader.GetWord(1);
            }
        }
        else if (word == "Model") {
        }
        else if (word == "SubModel") {
            part = AddPart();
        }
        else if (word == "Material" && words == 1) {
            MEMaterial material; // name guessed
            material.m_unk0x39 = true;
            material.m_unk0x3a = true;
            reader.NextLine();
            while (reader.m_line.m_wordCount > 0) {
                CString key = reader.GetWord(0); // name guessed
                if (key == "AmbientColour") {
                    int blue = reader.GetInt(3);  // name guessed
                    int green = reader.GetInt(2); // name guessed
                    int red = reader.GetInt(1);   // name guessed
                    material.m_unk0x08 = MEColor(red, green, blue);
                }
                else if (key == "DiffuseColour") {
                    int blue = reader.GetInt(3);  // name guessed
                    int green = reader.GetInt(2); // name guessed
                    int red = reader.GetInt(1);   // name guessed
                    material.m_unk0x0c = MEColor(red, green, blue);
                }
                else if (key == "SpecularColour") {
                    int blue = reader.GetInt(3);  // name guessed
                    int green = reader.GetInt(2); // name guessed
                    int red = reader.GetInt(1);   // name guessed
                    material.m_unk0x10 = MEColor(red, green, blue);
                }
                else if (key == "SpecularLevel") {
                    material.m_unk0x14 = reader.GetFloat(1);
                }
                else if (key == "Glossiness") {
                    material.m_unk0x18 = reader.GetFloat(1);
                }
                else if (key == "TextureFilename") {
                    material.m_unk0x20 = reader.GetWord(1);
                }
                else if (key == "AlphaFilename") {
                    material.m_unk0x24 = reader.GetWord(1);
                }
                else if (key == "Alpha") {
                    material.m_unk0x2c = reader.GetInt(1);
                }
                else if (key == "EnableAlphaTest") {
                    material.m_unk0x3b = reader.IsOn(1);
                    if (material.m_unk0x3b) {
                        material.m_unk0x39 = true;
                        material.m_unk0x3a = true;
                    }
                }
                else if (key == "AlphaTestReferenceValue") {
                    material.m_unk0x3c = reader.GetFloat(1);
                }
                else if (key == "Lighten") {
                    material.m_unk0x1c = reader.IsOn(1);
                }
                else if (key == "LightOnce") {
                    material.m_unk0x1d = reader.IsOn(1);
                }
                else if (key == "LightOnlyAmbient") {
                    material.m_unk0x1e = reader.IsOn(1);
                }
                else if (key == "TextureEffect") {
                    CString effect = reader.GetWord(1); // name guessed
                    if (effect == "None") {
                        material.m_unk0x28 = 1;
                    }
                    else if (effect == "Additive") {
                        material.m_unk0x28 = 2;
                    }
                    else if (effect == "Subtractive") {
                        material.m_unk0x28 = 3;
                    }
                    else if (effect == "TransparentBlack") {
                        material.m_unk0x28 = 4;
                    }
                    else if (effect == "TransparentWhite") {
                        material.m_unk0x28 = 5;
                    }
                    else if (effect == "Transparent") {
                        material.m_unk0x28 = 6;
                    }
                    else if (effect == "Alpha") {
                        material.m_unk0x28 = 7;
                    }
                    if (effect != "None" && !material.m_unk0x3b) {
                        material.m_unk0x39 = true;
                        material.m_unk0x3a = false;
                    }
                }
                else if (key == "ReflectionMapping") {
                    material.m_unk0x38 = true;
                }
                else if (key == "SmoothingAngle") {
                    material.m_unk0x48 = reader.GetFloat(1);
                }
                reader.NextLine();
            }
            if (material.m_unk0x28 == 7) {
                material.m_unk0x3b = true;
                material.m_unk0x39 = true;
                material.m_unk0x3a = true;
            }
            materials.push_back(material);
        }
        else if (word == "Material" && words == 2 && part != NULL) {
            int index = reader.GetInt(1); // name guessed
            part->m_face.m_unk0x04 = (MERefPtr<MEModelPartUnk0x10>&) MELoadTexture(materials[index]);
        }
        else if (word == "Vertices") {
            int count = reader.GetInt(1); // name guessed
            if (count > 0) {
                delete[] vertices;
                vertices = new CModelPoint[count];
                for (int i = 0; i < count; i++) {
                    reader.NextLine();
                    vertices[i] = CModelPoint(reader.GetFloat(0), reader.GetFloat(1), reader.GetFloat(2));
                }
            }
        }
        else if (word == "UVs") {
            int count = reader.GetInt(1); // name guessed
            if (count > 0) {
                delete[] texCoords;
                texCoords = new CModelTexCoord[count];
                for (int i = 0; i < count; i++) {
                    reader.NextLine();
                    texCoords[i] = CModelTexCoord(reader.GetFloat(0), reader.GetFloat(1));
                }
            }
        }
        else if (word == "Polygons") {
            int count = reader.GetInt(1); // name guessed
            if (count > 0) {
                MEFaceBuilder builder(&part->m_face); // name guessed
                builder.m_unk0x0c = cos(((MEMaterial*) (MEReferencable*) part->m_face.m_unk0x04)->m_unk0x48);
                for (int i = 0; i < count; i++) {
                    reader.NextLine();
                    int corners = reader.GetInt(0); // name guessed
                    if (corners > 0 && corners < 20) {
                        bool textured = reader.m_line.m_wordCount == corners * 2 + 1; // name guessed
                        int indices[20];   // name guessed
                        int uvIndices[20]; // name guessed
                        int j;
                        for (j = 0; j < corners; j++) {
                            indices[j] = reader.GetInt(j + 1);
                        }
                        if (textured) {
                            for (j = 0; j < corners; j++) {
                                uvIndices[j] = reader.GetInt(corners + 1 + j);
                            }
                        }
                        MEVertex vertex[20]; // name guessed
                        for (j = 0; j < corners; j++) {
                            vertex[j].m_position = vertices[indices[j]];
                            vertex[j].m_normal = MEVector3(0.0f, 0.0f, 0.0f);
                            vertex[j].m_color = MEColor(0xff, 0xff, 0xff, 0xff);
                            if (textured) {
                                vertex[j].m_texCoord[0] = texCoords[uvIndices[j]].m_x;
                                vertex[j].m_texCoord[1] = texCoords[uvIndices[j]].m_y;
                            }
                        }
                        for (j = 0; j < corners - 2; j++) {
                            builder.AddTriangle(vertex[0], vertex[j + 1], vertex[j + 2]);
                        }
                    }
                    else {
                        CString message; // name guessed
                        message.Format("Polygon is invalid because it has %i vertices", corners);
                        MessageBox(NULL, message, "ME", MB_OK);
                    }
                }
                builder.Finish();
                part->UpdateBounds();
            }
        }
        else if (word == "Matrices") {
            int count = reader.GetInt(1); // name guessed
            METransform matrix;           // name guessed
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
        else if (word == "PointLight") {
            int count = reader.GetInt(1); // name guessed
            MEModelChoiceList list;       // name guessed
            for (int i = 0; i < count; i++) {
                reader.NextLine();
                MEModelChoice choice; // name guessed
                choice.m_weight = reader.GetFloat(0) * 1000.0f;
                choice.m_position.m_x = reader.GetFloat(1);
                choice.m_position.m_y = reader.GetFloat(2);
                choice.m_position.m_z = reader.GetFloat(3);
                choice.m_color.m_red = reader.GetInt(4);
                choice.m_color.m_green = reader.GetInt(5);
                choice.m_color.m_blue = reader.GetInt(6);
                choice.m_intensity = reader.GetFloat(7);
                list.m_choices.push_back(choice);
            }
            m_choiceLists.push_back(list);
        }
    }

    delete[] vertices;
    delete[] texCoords;
    FUN_00482300();
    return true;
}

#pragma inline_depth(0)
void CModelChoiceListsHolder::Keep() // name guessed
{
    CModelChoiceListsHolder v;
    std::copy(v.begin(), v.end(), v.begin());
    v._Destroy(v.begin(), v.end());
}
#pragma inline_depth()
