#include "engine/mecontrol.h"
#include "engine/mevertexbuffer.h"
#include "engine/meutil.h"
#include "engine/mepickray.h"

DECOMP_SIZE_ASSERT(MEPickVector, 0x0c);
DECOMP_SIZE_ASSERT(MEPickRay, 0x24);

// The same code as MEPointLightControl::VTable0x1c (0x0047f470); the linker
// kept one copy.
float MEModelControl::VTable0x1c()
{
    MEVector3 position = m_matrix.GetPosition();
    return (position - g_3dAPI->m_cameraTransform.GetPosition()).Length();
}

// FUNCTION: GRACHTEN 0x00410670
int MEModelControl::VTable0x18()
{
    return m_model->FUN_00482630();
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
MEBoundingBox MEModelControl::VTable0x14()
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
    return (MEPointLightControl*) (MEReferencable*) p_control->m_unk0xa4[p_index];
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
void MEModelControl::FUN_0047f230()
{
    for (int i = 0; i < GetChoiceListCount(m_model); i++) {
        MEModelChoiceList* list = GetChoiceList(m_model, i); // name guessed
        MEVector3 position = list->m_choices.begin()->m_position; // name guessed
        position = m_matrix.TransformPoint(position);
        MEPointLightControl* light = new MEPointLightControl(
            list->m_choices[0].m_color, list->m_choices[0].m_intensity, position, "Explosions\\Light.bmp"
        ); // name guessed
        m_unk0xa4.push_back(MERefPtr<MEReferencable>(light));
        g_world->AddChild(light);
    }
}

#pragma auto_inline(off) // VTable0x08 jumps to the update in the original.
// FUNCTION: GRACHTEN 0x0047f530
void MEModelControl::FUN_0047f530()
{
    for (int i = 0; i < m_unk0xa4.size(); i++) {
        MEModelChoice* choice = GetChoiceList(m_model, i)->Pick(); // name guessed
        METransform matrix = GetPointLight(this, i)->m_matrix; // name guessed
        matrix.SetPosition(m_matrix.TransformPoint(choice->m_position));
        GetPointLight(this, i)->m_matrix = matrix;
        SetLightColor(GetPointLight(this, i), choice->m_color);
    }
}
#pragma auto_inline(on)

// FUNCTION: GRACHTEN 0x0047f610
void MEModelControl::VTable0x3c(undefined4 p_unk)
{
    if (m_model) {
        m_model->FUN_00482680(p_unk);
    }
}

// Takes the model: the bounding sphere tree starts empty, the point lights
// of the old model leave and new ones are made, and the model's tree and
// draw flag are copied. Without a model the control does not draw. The
// sphere at 0x40 and the children at 0x50 are one MEControlUnk0x50 here: the
// exe clears it with Clear and assigns the model's tree to it. The release
// of the old model is written out because the exe calls ReleaseCount there.
// names guessed
// FUNCTION: GRACHTEN 0x0047f630
void MEModelControl::SetModel(MERefPtr<MEModel> p_model)
{
    m_unk0x40.Clear();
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
        m_unk0x18 = FALSE;
        return;
    }
    for (int i = 0; i < m_unk0xa4.size(); i++) {
        ((MEControl*) GetPointLight(this, i))->VTable0x04();
    }
    std::vector<MERefPtr<MEReferencable> >& lights = m_unk0xa4; // name guessed
    std::vector<MERefPtr<MEReferencable> >::iterator last = lights.end(); // name guessed
    std::vector<MERefPtr<MEReferencable> >::iterator first = lights.begin(); // name guessed
#pragma inline_depth(0)
    lights.erase(first, last);
#pragma inline_depth()
    FUN_0047f230();
    m_unk0x40 = m_model->m_sphereTree;
    bool draw = m_model->m_unk0x08; // name guessed
    m_unk0x18 = draw;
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
void MEModelControl::VTable0x08()
{
    if (m_unk0x18) {
        FUN_0047f530();
    }
}

// FUNCTION: GRACHTEN 0x0047f8b0
void MEModelControl::VTable0x0c()
{
    MEControl::VTable0x0c();
    if (m_unk0x18 && m_model) {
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
        m_model->FUN_00482420();
        g_3dAPI->PopModelTransform();
    }
}

// Tests the line from p_from to p_to in the model's own space. A hit gives
// the point back in world space and this control. Names guessed.
// FUNCTION: GRACHTEN 0x0047f920
bool MEModelControl::VTable0x28(const MEVector3& p_from, const MEVector3& p_to, MEPick& p_pick)
{
    if (m_unk0x18) {
        METransform matrix = m_matrix;  // name guessed
        METransform inverse = m_matrix; // name guessed
        inverse.FUN_0046a9b0();
        MEPickRay ray(inverse.TransformPoint(p_from), inverse.TransformPoint(p_to)); // name guessed
        if (m_model->Pick(ray, p_pick)) {
            MEVector3 hit = p_pick.m_unk0x14; // name guessed
            hit = matrix.TransformPoint(hit);
            p_pick.m_position = hit;
            p_pick.m_unk0x20 = (undefined4) this;
            return true;
        }
    }
    return false;
}

// FUNCTION: GRACHTEN 0x0047faf0
void MEModelControl::VTable0x34(MEControlCallback p_callback)
{
    if (m_model) {
        for (int i = 0; i < m_model->GetPartCount(); i++) {
            p_callback(m_model->GetPart(i)->m_face.m_material);
        }
    }
}
