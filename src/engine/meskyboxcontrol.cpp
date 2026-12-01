#include "engine/mecontrol.h"
#include "engine/me3dapi.h"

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

// STUB: GRACHTEN 0x00486a60
MESkyBoxControl::~MESkyBoxControl()
{
    // TODO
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
