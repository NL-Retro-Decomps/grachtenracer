#include "engine/mecontrol.h"
#include "engine/mevertexbuffer.h"
#include "engine/meutil.h"

// Nothing decompiled calls operator[] on MEModelChoiceList::m_choices yet;
// 0x0047f230 does it out of line (0x0047ff50). Taking the member's address
// keeps the instantiation in the build. name guessed
static MEModelChoice& (std::vector<MEModelChoice>::*const g_modelChoiceIndex)(size_t) =
    &std::vector<MEModelChoice>::operator[];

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

#pragma auto_inline(off) // a stub: the original's body is too big to inline
// STUB: GRACHTEN 0x0047f530
void MEModelControl::FUN_0047f530()
{
    // TODO
}
#pragma auto_inline(on)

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
