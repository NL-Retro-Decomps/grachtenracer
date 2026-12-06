#include "engine/mecontrol.h"
#include "engine/mevertexbuffer.h"
#include "engine/meutil.h"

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
    m_unk0x10.MakeUpper();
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
