/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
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

// Keep LengthSquared and Scale as calls in both helpers. The directional
// light passes the reciprocal directly. The point light stores it first.
// names guessed
#pragma inline_depth(0)
static inline void Normalize(MEVector3& p_vector)
{
    float length = (sqrt(p_vector.LengthSquared())); // name guessed
    p_vector.Scale(1.0f / length);
}

static inline void NormalizePoint(MEVector3& p_vector)
{
    float scale = 1.0f / (float) sqrt(p_vector.LengthSquared()); // name guessed
    p_vector.Scale(scale);
}
#pragma inline_depth()

// The box of the model part, over all its frames. name guessed
static inline MEBoundingBox GetPartBox(undefined4 p_part)
{
    return ((MEModelPart*) p_part)->m_box;
}

// The API's matrices at 0x330 and 0x360 (the second is the first, inverted),
// read through getters as GetCameraTransform (0x0042c8e0) reads 0x300.
// names guessed
static inline const METransform& GetModelTransform(const ME3DAPI* p_api)
{
    return p_api->m_modelTransform;
}

static inline const METransform& GetInverseModelTransform(const ME3DAPI* p_api)
{
    return p_api->m_inverseModelTransform;
}

// The camera's position. The exe calls GetPosition's out-of-line copy
// (METransform::GetTranslation) here, as from an inline whose budget ran out.
// name guessed
static inline MEVector3 GetCameraPosition()
{
    return g_3dAPI->m_cameraTransform.GetTranslation();
}

// The index of the face's last vertex, through GetVertexCount (0x00484680).
// name guessed
static inline int GetLastVertex(const MEFace* p_face)
{
    int start = p_face->m_vertexStart; // name guessed
    return start + p_face->GetVertexCount() - 1;
}

// The face's material. MEFaceMaterial has MEMaterial's layout. name guessed
static inline MEMaterial* GetMaterial(const MEFace* p_face)
{
    return (MEMaterial*) p_face->m_material.operator->();
}

// name guessed
static inline const MEColor& DiffuseColor(const MEFace* p_face)
{
    return GetMaterial(p_face)->m_diffuseColour;
}

// Lights the face's vertices from the light's direction: the diffuse colour
// times the cosine, and above the material's threshold the specular colour
// too. p_part is the model part the face belongs to.
// FUNCTION: GRACHTEN 0x00483ae0
void MEDirectionalLight::LightFace(MEFace* p_face, undefined4 p_part)
{
    if (m_control->m_visible && !GetMaterial(p_face)->m_lightOnlyAmbient) {
        METransform view = GetModelTransform(g_3dAPI); // name guessed
        view.Invert();
        MEVector3 direction = view.RotateVector(GetLightDirection(m_control)); // name guessed
        Normalize(direction);

        MEBoundingBox box = GetPartBox(p_part);   // name guessed
        MEVector3 center = box.m_center; // name guessed
        center = GetModelTransform(g_3dAPI).TransformPoint(center);
        MEVector3 toCamera = GetCameraPosition() - center; // name guessed
        toCamera = GetInverseModelTransform(g_3dAPI).RotateVector(toCamera);
        MEVector3 eye = toCamera; // name guessed: worked out, but not used
        Normalize(eye);

        MEColor diffuse = ScaleColor(Modulate(DiffuseColor(p_face), m_color), m_intensity); // name guessed
        MEMaterial* material = GetMaterial(p_face); // name guessed
        MEColor specular = ScaleColor(ScaleColor(Modulate(material->m_specularColour, m_color), m_intensity), material->m_specularLevel); // name guessed

        for (int i = p_face->m_vertexStart; i < p_face->GetVertexCount(); i++) {
            MEVertex& vertex = p_face->m_vertices->m_vertices[i];
            float cosine = vertex.m_normal.Dot(direction); // name guessed
            if (cosine > 0.0f) {
                vertex.m_color.Add(ScaleColor(diffuse, cosine));
            }
            if (cosine > GetMaterial(p_face)->m_glossiness) {
                vertex.m_color.Add(ScaleColor(specular, (cosine - GetMaterial(p_face)->m_glossiness) / (1.0f - GetMaterial(p_face)->m_glossiness)));
            }
        }
    }
}

// FUNCTION: GRACHTEN 0x00484000
MEPointLight::MEPointLight(MEColor p_color, float p_intensity, MEControl* p_control) : MELight(p_color, p_intensity, p_control), m_range(50.0f)
{
}

// name guessed
static inline MEVector3 LightPosition(const MEControl* p_control)
{
    return p_control->m_matrix.GetTranslation();
}

// Lights the face's vertices from the light's position, when the model part
// is within reach (m_range): like the directional light, with the colours
// fading out towards the edge of the reach. p_part is the model part the face
// belongs to. names guessed
// FUNCTION: GRACHTEN 0x00484030
void MEPointLight::LightFace(MEFace* p_face, undefined4 p_part)
{
    if (m_control->m_visible && m_intensity > 0.0f && !GetMaterial(p_face)->m_lightOnlyAmbient) {
        MEVector3 center = GetPartBox(p_part).m_center; // name guessed
        center = GetModelTransform(g_3dAPI).TransformPoint(center);
        MEVector3 toLight = LightPosition(m_control) - center; // name guessed

        float distance = toLight.Length(); // name guessed
        if (!(distance <= m_range)) {
            return;
        }

        toLight = GetInverseModelTransform(g_3dAPI).GetNormalTransform().TransformPoint(toLight);
        NormalizePoint(toLight);

        float falloff = ((m_range - distance) / m_range); // name guessed
        MEMaterial* material = GetMaterial(p_face); // name guessed
        MEColor diffuse = ScaleColor(Modulate(material->m_diffuseColour, ScaleColor(m_color, m_intensity)), falloff); // name guessed

        material = GetMaterial(p_face);
        const MEColor& highlight = material->m_specularColour; // name guessed
        MEColor specular = ScaleColor(ScaleColor(Modulate(highlight, ScaleColor(m_color, m_intensity)), falloff), material->m_specularLevel); // name guessed

        for (int i = p_face->m_vertexStart; i <= GetLastVertex(p_face); i++) {
            MEVertex& vertex = p_face->m_vertices->m_vertices[i];
            float cosine = vertex.m_normal.Dot(toLight); // name guessed
            if (cosine > 0.0f) {
                vertex.m_color.Add(ScaleColor(diffuse, cosine));
            }
            if (cosine > GetMaterial(p_face)->m_glossiness) {
                float factor = (cosine - GetMaterial(p_face)->m_glossiness) / (1.0f - GetMaterial(p_face)->m_glossiness); // name guessed
                // Only this last colour has its constructor inlined, red first.
                int red = specular.m_red * factor; // name guessed
                int green = specular.m_green * factor; // name guessed
                int blue = specular.m_blue * factor; // name guessed
                vertex.m_color.Add(MEColor(red, green, blue));
            }
        }
    }
}

// FUNCTION: GRACHTEN 0x004846a0
MEAmbientLight::MEAmbientLight(MEColor p_color, float p_intensity, MEControl* p_control) : MELight(p_color, p_intensity, p_control)
{
}

// FUNCTION: GRACHTEN 0x004846d0
void MEAmbientLight::LightFace(MEFace* p_face, undefined4 p_b)
{
    if (m_control->m_visible) {
        float intensity = m_intensity; // name guessed
        MEColor light;                 // name guessed
        light.m_red = m_color.m_red * intensity;
        light.m_green = m_color.m_green * intensity;
        light.m_blue = m_color.m_blue * intensity;
        // The material's colour; MEFaceMaterial has MEMaterial's layout.
        const MEColor& material = *(const MEColor*) p_face->m_material->m_unk0x08; // name guessed
        int blue = material.m_blue * light.m_blue / 255;    // name guessed
        int green = material.m_green * light.m_green / 255; // name guessed
        int red = material.m_red * light.m_red / 255;       // name guessed
        MEColor color(red, green, blue);                    // name guessed
        for (int i = p_face->m_vertexStart; i <= LastVertex(*p_face); i++) {
            p_face->m_vertices->m_vertices[i].m_color.Add(color);
        }
    }
}
