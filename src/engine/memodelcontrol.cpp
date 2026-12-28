/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
#include "engine/mecontrol.h"
#include "engine/mevertexbuffer.h"
#include "engine/meutil.h"
#include "engine/mepickray.h"

DECOMP_SIZE_ASSERT(MEPickVector, 0x0c);
DECOMP_SIZE_ASSERT(MEPickRay, 0x24);

// The same code as MEPointLightControl::GetDrawDepth (0x0047f470); the linker
// kept one copy.
float MEModelControl::GetDrawDepth()
{
    MEVector3 position = m_matrix.GetPosition();
    return (position - g_3dAPI->m_cameraTransform.GetPosition()).Length();
}

// FUNCTION: GRACHTEN 0x00410670
int MEModelControl::GetTriangleCount()
{
    return m_model->GetTriangleCount();
}

// FUNCTION: GRACHTEN 0x00410680
CString MEModelControl::GetName()
{
    return "Model \"" + m_model->GetName() + "\"";
}

// FUNCTION: GRACHTEN 0x00410720
CString MEModel::GetName()
{
    return m_name;
}

// FUNCTION: GRACHTEN 0x00433390
MEBoundingBox MEModelControl::GetBounds()
{
    MEVector3 position = m_matrix.GetPosition();
    MEBoundingBox box = m_model->m_box; // name guessed
    return box.Moved(position);
}

// FUNCTION: GRACHTEN 0x0047f0a0
MEModelControl::MEModelControl(METransform p_matrix, const char* p_model) :
    MEControl(p_matrix, MEVector3(0.0f, 0.0f, 0.0f)), m_frame(0)
{
    SetModel(p_model);
}

// FUNCTION: GRACHTEN 0x0047f170
MEModelControl::MEModelControl(METransform p_matrix, const MERefPtr<MEModel>& p_model) :
    MEControl(p_matrix, MEVector3(0.0f, 0.0f, 0.0f)), m_model(p_model)
{
    SetModel(p_model);
}

// The model holds one choice list per point light. Names guessed.
static inline MEModelChoiceList* GetChoiceList(MEModel* p_model, int p_index)
{
    if (p_index >= 0 && p_index < p_model->m_choiceLists.size()) {
        return &p_model->m_choiceLists[p_index];
    }
    return NULL;
}

static inline int GetChoiceListCount(MEModel* p_model)
{
    return p_model->m_choiceLists.size();
}

static inline MEPointLightControl* GetPointLight(MEModelControl* p_control, int p_index)
{
    return (MEPointLightControl*) (MEReferencable*) p_control->m_pointLights[p_index];
}

static inline void SetLightColor(MELightControl* p_control, MEColor p_color)
{
    if (p_control->m_light) {
        p_control->m_light->m_color = p_color;
    }
}

// Makes one point light for each choice list of the model, at the first
// entry's position, colour and strength, and adds it to the world.
// names guessed
// FUNCTION: GRACHTEN 0x0047f230
void MEModelControl::MakeLights()
{
    for (int i = 0; i < GetChoiceListCount(m_model); i++) {
        MEModelChoiceList* list = GetChoiceList(m_model, i); // name guessed
        MEVector3 position = list->m_choices.begin()->m_position; // name guessed
        position = m_matrix.TransformPoint(position);
        MEPointLightControl* light = new MEPointLightControl(
            list->m_choices[0].m_color, list->m_choices[0].m_intensity, position, "Explosions\\Light.bmp"
        ); // name guessed
        m_pointLights.push_back(MERefPtr<MEReferencable>(light));
        g_world->AddChild(light);
    }
}

#pragma auto_inline(off) // Update jumps to the update in the original.
// FUNCTION: GRACHTEN 0x0047f530
void MEModelControl::UpdateLights()
{
    for (int i = 0; i < m_pointLights.size(); i++) {
        MEModelChoice* choice = GetChoiceList(m_model, i)->Pick(); // name guessed
        METransform matrix = GetPointLight(this, i)->m_matrix; // name guessed
        matrix.SetPosition(m_matrix.TransformPoint(choice->m_position));
        GetPointLight(this, i)->m_matrix = matrix;
        SetLightColor(GetPointLight(this, i), choice->m_color);
    }
}
#pragma auto_inline(on)

// FUNCTION: GRACHTEN 0x0047f610
void MEModelControl::Relight(undefined4 p_unused)
{
    if (m_model) {
        m_model->Relight(p_unused);
    }
}

// Takes the model: the bounding sphere tree starts empty, the point lights
// of the old model leave and new ones are made, and the model's tree and
// draw flag are copied. Without a model the control does not draw. The
// sphere and its children are one MESphereTree here: the
// exe clears it with Clear and assigns the model's tree to it. The release
// of the old model is written out because the exe calls ReleaseCount there.
// names guessed
// FUNCTION: GRACHTEN 0x0047f630
void MEModelControl::SetModel(MERefPtr<MEModel> p_model)
{
    m_sphereTree.Clear();
    MEModel* model = p_model; // name guessed
    if (m_model.m_ptr != model) {
        if (m_model.m_ptr) {
            m_model.m_ptr->ReleaseCount();
            m_model.m_ptr = NULL;
        }
        m_model.m_ptr = model;
        if (model) {
            model->AddRef();
        }
    }
    if (!m_model) {
        m_loaded = FALSE;
        return;
    }
    for (int i = 0; i < m_pointLights.size(); i++) {
        ((MEControl*) GetPointLight(this, i))->Kill();
    }
    std::vector<MERefPtr<MEReferencable> >& lights = m_pointLights;
    std::vector<MERefPtr<MEReferencable> >::iterator last = lights.end(); // name guessed
    std::vector<MERefPtr<MEReferencable> >::iterator first = lights.begin(); // name guessed
#pragma inline_depth(0)
    lights.erase(first, last);
#pragma inline_depth()
    MakeLights();
    m_sphereTree = m_model->m_sphereTree;
    bool draw = m_model->m_loaded;
    m_loaded = draw;
}

// FUNCTION: GRACHTEN 0x0047f760
void MEModelControl::SetModel(const char* p_model)
{
    MERefPtr<MEModel> model; // name guessed
    if (p_model) {
        model = MEFindModel(p_model);
        if (!model) {
            model = new MEModel(p_model);
        }
    }
    SetModel(model);
}

// FUNCTION: GRACHTEN 0x0047f8a0
void MEModelControl::Update()
{
    if (m_loaded) {
        UpdateLights();
    }
}

// FUNCTION: GRACHTEN 0x0047f8b0
void MEModelControl::Draw()
{
    MEControl::Draw();
    if (m_loaded && m_model) {
        g_3dAPI->PushModelTransform();
        g_3dAPI->SetModelTransform(m_matrix);
        MEModel* model = m_model;
        int frame = m_frame;
        if (model->m_frameCount > 0) {
            if (frame == model->m_frameCount) {
                model->m_frame = frame;
            }
            else {
                model->m_frame = frame % model->m_frameCount;
            }
        }
        m_model->Draw();
        g_3dAPI->PopModelTransform();
    }
}

// Tests the line from p_from to p_to in the model's own space. A hit gives
// the point back in world space and this control. Names guessed.
// FUNCTION: GRACHTEN 0x0047f920
bool MEModelControl::Pick(const MEVector3& p_from, const MEVector3& p_to, MEPick& p_pick)
{
    if (m_loaded) {
        METransform matrix = m_matrix;  // name guessed
        METransform inverse = m_matrix; // name guessed
        inverse.Invert();
        MEPickRay ray(inverse.TransformPoint(p_from), inverse.TransformPoint(p_to)); // name guessed
        if (m_model->Pick(ray, p_pick)) {
            MEVector3 hit = p_pick.m_localPosition;
            hit = matrix.TransformPoint(hit);
            p_pick.m_position = hit;
            p_pick.m_control = (undefined4) this;
            return true;
        }
    }
    return false;
}

// FUNCTION: GRACHTEN 0x0047faf0
void MEModelControl::ForEachMaterial(MEControlCallback p_callback)
{
    if (m_model) {
        for (int i = 0; i < m_model->GetPartCount(); i++) {
            p_callback(m_model->GetPart(i)->m_face.m_material);
        }
    }
}
