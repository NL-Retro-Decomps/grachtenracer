// The three light classes share this file: one static initializer
// (0x00483a60) comes before all of them. The file name is a guess.
#include "engine/melight.h"
#include "engine/mecontrol.h"
#include "engine/mevertexbuffer.h"
#include "engine/mematerial.h"
#include "engine/metransform.h"

// FUNCTION: GRACHTEN 0x00483a80
MEDirectionalLight::MEDirectionalLight(MEColor p_color, float p_intensity, MEControl* p_control) : MELight(p_color, p_intensity, p_control)
{
}

// The material's colour times the light's, channel by channel. name guessed
static inline MEColor Modulate(const MEColor& p_a, const MEColor& p_b)
{
    int blue = p_a.m_blue * p_b.m_blue / 255;
    int green = p_a.m_green * p_b.m_green / 255;
    int red = p_a.m_red * p_b.m_red / 255;
    return MEColor(red, green, blue);
}

// MEColor::Scaled as the exe inlines it here. name guessed
static inline MEColor ScaleColor(const MEColor& p_color, float p_scale)
{
    int blue = p_color.m_blue * p_scale;
    int green = p_color.m_green * p_scale;
    int red = p_color.m_red * p_scale;
    return MEColor(red, green, blue);
}

// The direction the light shines in: its control's z axis. name guessed
static inline MEVector3 GetLightDirection(const MEControl* p_control)
{
    return p_control->m_matrix.GetAxisZ();
}

// Scales the vector to length 1. name guessed
static inline void Normalize(MEVector3& p_vector)
{
    p_vector.Scale(1.0f / p_vector.Length());
}

// The box of the model part, over all its frames. name guessed
static inline MEBoundingBox GetPartBox(undefined4 p_part)
{
    return ((MEModelPart*) p_part)->m_unk0x4c;
}

// The API's matrices at 0x330 and 0x360 (the second is the first, inverted),
// read through getters as GetCameraTransform (0x0042c8e0) reads 0x300.
// names guessed
static inline const METransform& GetUnk0x330(const ME3DAPI* p_api)
{
    return p_api->m_unk0x330;
}

static inline const METransform& GetUnk0x360(const ME3DAPI* p_api)
{
    return p_api->m_unk0x360;
}

// The camera's position. The exe calls GetPosition's out-of-line copy
// (METransform::GetTranslation) here, as from an inline whose budget ran out.
// name guessed
static inline MEVector3 GetCameraPosition()
{
    return g_unk0x522e6c->m_unk0x300.GetTranslation();
}

// The index of the face's last vertex, through GetVertexCount (0x00484680).
// name guessed
static inline int GetLastVertex(const MEFace* p_face)
{
    return p_face->m_vertexStart + p_face->GetVertexCount() - 1;
}

// The face's material. MEModelPartUnk0x10 has MEMaterial's layout. name guessed
static inline MEMaterial* GetMaterial(const MEFace* p_face)
{
    return (MEMaterial*) p_face->m_unk0x04.operator->();
}

// Lights the face's vertices from the light's direction: the diffuse colour
// times the cosine, and above the material's threshold the specular colour
// too. p_part is the model part the face belongs to.
// 86.05%: the out-of-line calls (GetAxisZ, LengthSquared, Scale, the box copy,
// MEColor's constructor) come from VC6's inline budget, which the helpers
// above spread as the exe does, except the second Normalize: its Scale gets a
// share of 48 and is inlined, where the exe calls it. The rest is the stack
// layout.
// FUNCTION: GRACHTEN 0x00483ae0
void MEDirectionalLight::VTable0x08(MEFace* p_face, undefined4 p_part)
{
    if (m_control->m_unk0x19 && !GetMaterial(p_face)->m_unk0x1e) {
        METransform view = GetUnk0x330(g_unk0x522e6c); // name guessed
        view.FUN_0046a9b0();
        MEVector3 direction = view.RotateVector(GetLightDirection(m_control)); // name guessed
        Normalize(direction);

        MEBoundingBox box = GetPartBox(p_part);   // name guessed
        MEVector3 center = box.m_sphere.m_center; // name guessed
        center = GetUnk0x330(g_unk0x522e6c).TransformPoint(center);
        MEVector3 toCamera = GetCameraPosition() - center; // name guessed
        toCamera = GetUnk0x360(g_unk0x522e6c).RotateVector(toCamera);
        MEVector3 eye = toCamera; // name guessed: worked out, but not used
        Normalize(eye);

        MEColor diffuse = ScaleColor(Modulate(GetMaterial(p_face)->m_unk0x0c, m_color), m_intensity); // name guessed
        MEMaterial* material = GetMaterial(p_face); // name guessed
        MEColor specular = ScaleColor(ScaleColor(Modulate(material->m_unk0x10, m_color), m_intensity), material->m_unk0x14); // name guessed

        for (int i = p_face->m_vertexStart; i < p_face->GetVertexCount(); i++) {
            MEVertex& vertex = p_face->m_vertices->m_vertices[i];
            float cosine = direction.Dot(vertex.m_normal); // name guessed
            if (cosine > 0.0f) {
                vertex.m_color.Add(ScaleColor(diffuse, cosine));
            }
            if (cosine > GetMaterial(p_face)->m_unk0x18) {
                vertex.m_color.Add(ScaleColor(specular, (cosine - GetMaterial(p_face)->m_unk0x18) / (1.0f - GetMaterial(p_face)->m_unk0x18)));
            }
        }
    }
}

// FUNCTION: GRACHTEN 0x00484000
MEPointLight::MEPointLight(MEColor p_color, float p_intensity, MEControl* p_control) : MELight(p_color, p_intensity, p_control), m_unk0x14(50.0f)
{
}

// Lights the face's vertices from the light's position, when the model part
// is within reach (m_unk0x14): like the directional light, with the colours
// fading out towards the edge of the reach. p_part is the model part the face
// belongs to. names guessed
// 40.76%: the stack frame is larger (exe 0x74), so most offsets differ.
// GetLastVertex keeps GetVertexCount a call, as in the exe. The exe builds the
// specular colour of the loop by hand (red, green, blue, then alpha: no
// constructor), which also raises the inline budget to 1086. Still to do: the
// exe calls Scale in Normalize (share 53 here, needs 41 or less).
// FUNCTION: GRACHTEN 0x00484030
void MEPointLight::VTable0x08(MEFace* p_face, undefined4 p_part)
{
    if (m_control->m_unk0x19 && m_intensity > 0.0f && !GetMaterial(p_face)->m_unk0x1e) {
        MEBoundingBox box = GetPartBox(p_part);   // name guessed
        MEVector3 center = box.m_sphere.m_center; // name guessed
        center = GetUnk0x330(g_unk0x522e6c).TransformPoint(center);
        MEVector3 position = m_control->m_matrix.GetTranslation(); // name guessed
        MEVector3 toLight = position - center; // name guessed
        float distance = toLight.Length(); // name guessed
        if (distance <= m_unk0x14) {
            toLight = GetUnk0x360(g_unk0x522e6c).FUN_0046b030().TransformPoint(toLight);
            Normalize(toLight);

            float falloff = (m_unk0x14 - distance) / m_unk0x14; // name guessed
            MEColor diffuse = ScaleColor(Modulate(GetMaterial(p_face)->m_unk0x0c, ScaleColor(m_color, m_intensity)), falloff); // name guessed
            MEMaterial* material = GetMaterial(p_face); // name guessed
            MEColor specular = ScaleColor(ScaleColor(Modulate(material->m_unk0x10, ScaleColor(m_color, m_intensity)), falloff), material->m_unk0x14); // name guessed

            for (int i = p_face->m_vertexStart; i <= GetLastVertex(p_face); i++) {
                MEVertex& vertex = p_face->m_vertices->m_vertices[i];
                float cosine = toLight.Dot(vertex.m_normal); // name guessed
                if (cosine > 0.0f) {
                    vertex.m_color.Add(ScaleColor(diffuse, cosine));
                }
                if (cosine > GetMaterial(p_face)->m_unk0x18) {
                    float shine = (cosine - GetMaterial(p_face)->m_unk0x18) / (1.0f - GetMaterial(p_face)->m_unk0x18); // name guessed
                    MEColor color; // name guessed
                    color.m_red = specular.m_red * shine;
                    color.m_green = specular.m_green * shine;
                    color.m_blue = specular.m_blue * shine;
                    vertex.m_color.Add(color);
                }
            }
        }
    }
}

// FUNCTION: GRACHTEN 0x004846a0
MEAmbientLight::MEAmbientLight(MEColor p_color, float p_intensity, MEControl* p_control) : MELight(p_color, p_intensity, p_control)
{
}

// FUNCTION: GRACHTEN 0x004846d0
void MEAmbientLight::VTable0x08(MEFace* p_face, undefined4 p_b)
{
    if (m_control->m_unk0x19) {
        float intensity = m_intensity; // name guessed
        MEColor light;                 // name guessed
        light.m_red = m_color.m_red * intensity;
        light.m_green = m_color.m_green * intensity;
        light.m_blue = m_color.m_blue * intensity;
        // The material's colour; MEModelPartUnk0x10 has MEMaterial's layout.
        const MEColor& material = *(const MEColor*) p_face->m_unk0x04->m_unk0x08; // name guessed
        int blue = material.m_blue * light.m_blue / 255;    // name guessed
        int green = material.m_green * light.m_green / 255; // name guessed
        int red = material.m_red * light.m_red / 255;       // name guessed
        MEColor color(red, green, blue);                    // name guessed
        for (int i = p_face->m_vertexStart; i <= LastVertex(*p_face); i++) {
            p_face->m_vertices->m_vertices[i].m_color.Add(color);
        }
    }
}
