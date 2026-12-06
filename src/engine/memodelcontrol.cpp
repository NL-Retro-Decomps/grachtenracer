#include "engine/mecontrol.h"
#include "engine/mevertexbuffer.h"
#include "engine/meutil.h"

// The same code as MEPointLightControl::VTable0x1c (0x0047f470); the linker
// kept one copy.
float MEModelControl::VTable0x1c()
{
    MEVector3 position = m_matrix.GetPosition();
    return (position - g_unk0x522e6c->m_unk0x300.GetPosition()).Length();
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

// STUB: GRACHTEN 0x0047f530
void MEModelControl::FUN_0047f530()
{
    // TODO
}

// FUNCTION: GRACHTEN 0x0047f610
void MEModelControl::VTable0x3c(undefined4 p_unk)
{
    if (m_model) {
        m_model->FUN_00482680(p_unk);
    }
}

// STUB: GRACHTEN 0x0047f630
void MEModelControl::SetModel(MERefPtr<MEModel> p_model)
{
    // TODO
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
        g_unk0x522e6c->FUN_00479850();
        g_unk0x522e6c->VTable0x18(m_matrix);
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
        g_unk0x522e6c->FUN_00479870();
    }
}

// FUNCTION: GRACHTEN 0x0047faf0
void MEModelControl::VTable0x34(MEControlCallback p_callback)
{
    if (m_model) {
        for (int i = 0; i < m_model->GetPartCount(); i++) {
            p_callback(m_model->GetPart(i)->m_face.m_unk0x04);
        }
    }
}

// FUNCTION: GRACHTEN 0x00481b20
MEModelChoice* MEModelChoiceList::Pick()
{
    int count = m_choices.size();
    if (count == 0) {
        return NULL;
    }
    if (count == 1) {
        return &m_choices[0];
    }
    int pick = GetTickCount() % m_choices[count - 1].m_weight;
    unsigned int i = 0;
    while (i < m_choices.size() && m_choices[i].m_weight <= pick) {
        i++;
    }
    if (i >= m_choices.size()) {
        i = m_choices.size() - 1;
    }
    return &m_choices[i];
}

// GLOBAL: GRACHTEN 0x00522f90
std::vector<MERefPtr<MEModel> > g_models;

// 99%: the original's linker folded the vector<MERefPtr<...> >::insert copies
// into one (0x0044d570), so the call goes to the MEControl copy there.
// FUNCTION: GRACHTEN 0x00481c00
MEModel::MEModel() : m_unk0x64(0), m_unk0x68(0), m_unk0x6c(0), m_unk0x70(0)
{
    m_unk0x08 = true;
    m_name = "Empty";
    m_unk0x10 = "Empty";
    m_frameCount = 0;
    m_frame = 0;
    g_models.push_back(MERefPtr<MEModel>(this));
}

// The name is made lower case before it is searched for ".MEO" in capitals.
// 99%: the same folded insert as the constructor above.
// FUNCTION: GRACHTEN 0x00481d50
MEModel::MEModel(const CString& p_file) : m_unk0x64(0), m_unk0x68(0), m_unk0x6c(0), m_unk0x70(0)
{
    m_unk0x08 = true;
    m_name = "Empty";
    m_unk0x10 = "Empty";
    m_frameCount = 0;
    m_frame = 0;
    m_name = m_unk0x10 = MEGetFileName(p_file);
    g_models.push_back(MERefPtr<MEModel>(this));
    m_unk0x10.MakeLower();
    if (m_unk0x10.Find(".MEO") >= 0) {
        m_unk0x08 = Load(p_file);
    }
    else {
        m_unk0x08 = false;
    }
}

// STUB: GRACHTEN 0x00481ef0
MEModel::~MEModel()
{
    // TODO
}

// 0x004822a0 here is the folded copy of MEModelPart::GetName, which reccmp
// knows as MEAudioSource::GetName; our build keeps the two apart.
// FUNCTION: GRACHTEN 0x00482220
MEModelPart* MEModel::FindPart(const char* p_name)
{
    for (std::vector<MEModelPart*>::iterator it = m_parts.begin(); it != m_parts.end(); it++) {
        if ((*it)->GetName() == p_name) {
            return *it;
        }
    }
    return NULL;
}

// FUNCTION: GRACHTEN 0x004822c0
void MEModel::Transform(METransform p_matrix)
{
    for (std::vector<MEModelPart*>::iterator it = m_parts.begin(); it != m_parts.end(); it++) {
        (*it)->Transform(p_matrix);
    }
}

// FUNCTION: GRACHTEN 0x00482420
void MEModel::FUN_00482420()
{
    if (m_unk0x08) {
        MESphere bounds = m_box.m_sphere;
        bounds.Transform(g_unk0x522e6c->m_unk0x330);
        if (bounds.IsInside(g_unk0x522e6c->m_unk0x18c)) {
            for (std::vector<MEModelPart*>::iterator it = m_parts.begin(); it != m_parts.end(); it++) {
                (*it)->FUN_004992f0();
            }
        }
    }
}

// FUNCTION: GRACHTEN 0x004824a0
bool MEModel::Pick(const MEVector3& p_point, MEPick& p_pick)
{
    bool found = false; // name guessed
    float best = 0.0f;  // name guessed
    MEPick pick; // name guessed
    for (std::vector<MEModelPart*>::iterator it = m_parts.begin(); it != m_parts.end(); it++) {
        if ((*it)->Pick(p_point, pick)) {
            float distance = (pick.m_position - p_point).Length(); // name guessed
            if (!found || distance < best) {
                best = distance;
                found = true;
                p_pick = pick;
            }
        }
    }
    return found;
}

// FUNCTION: GRACHTEN 0x00482630
int MEModel::FUN_00482630() // the number of triangles?
{
    int count = 0; // name guessed
    for (std::vector<MEModelPart*>::iterator it = m_parts.begin(); it != m_parts.end(); it++) {
        count += (*it)->m_face.GetIndexCount() / 3;
    }
    return count;
}

// FUNCTION: GRACHTEN 0x00482680
void MEModel::FUN_00482680(undefined4 p_unk)
{
    for (std::vector<MEModelPart*>::iterator it = m_parts.begin(); it != m_parts.end(); it++) {
        (*it)->m_face.m_unk0x04->m_unk0x1d = true;
        (*it)->m_unk0x9c = false;
    }
}

#pragma auto_inline(off) // a stub: the original's body is too big to inline
// STUB: GRACHTEN 0x004826b0
bool MEModel::Load(const CString& p_file)
{
    // TODO
    return false;
}
#pragma auto_inline(on)

// FUNCTION: GRACHTEN 0x00498ec0
MEModelPart::~MEModelPart()
{
}

#pragma auto_inline(off) // a stub: the original's body is too big to inline
// STUB: GRACHTEN 0x00498f30
void MEModelPart::FUN_00498f30()
{
    // TODO
}
#pragma auto_inline(on)

// FUNCTION: GRACHTEN 0x004990a0
void MEModelPart::Transform(METransform p_matrix)
{
    if (m_unk0x3c.size() == 0) {
        m_face.m_vertices->Transform(p_matrix);
        if (p_matrix.Determinant() < 0.0f) {
            m_face.FlipWinding();
        }
        return;
    }
    for (unsigned int i = 0; i < m_unk0x3c.size(); i++) {
        m_unk0x3c[i].m_transform = p_matrix * m_unk0x3c[i].m_transform;
    }
}

// FUNCTION: GRACHTEN 0x00499160
METransform MEModelPart::GetTransform() const
{
    if (m_unk0x3c.size() == 0) {
        return METransform();
    }
    if (m_unk0x3c.size() == 1) {
        return m_unk0x3c[0].m_transform;
    }
    int frame = m_model->m_frame; // name guessed
    if (frame == m_model->m_frameCount) {
        return m_unk0x3c[m_unk0x3c.size() - 1].m_transform;
    }
    unsigned int i = 0;
    while (i < m_unk0x3c.size() && m_unk0x3c[i].m_unk0x00 <= frame) {
        i++;
    }
    if (i >= m_unk0x3c.size()) {
        i = m_unk0x3c.size() - 1;
    }
    return m_unk0x3c[i].m_transform;
}

// STUB: GRACHTEN 0x004992f0
void MEModelPart::FUN_004992f0()
{
    // TODO
}

// Draws the part through FUN_00498f30 and always reports success. name guessed
// FUNCTION: GRACHTEN 0x00499450
bool MEModelPart::FUN_00499450() // name guessed
{
    FUN_00498f30();
    return true;
}

// STUB: GRACHTEN 0x00499460
bool MEModelPart::Pick(const MEVector3& p_point, MEPick& p_pick)
{
    // TODO
    return false;
}
