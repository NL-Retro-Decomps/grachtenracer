#include "engine/mecontrol.h"
#include "engine/me3dapi.h"
#include "engine/mevertexbuffer.h"

// STUB: GRACHTEN 0x00486370
MESkyBoxControl::MESkyBoxControl(const char* p_texture, bool p_unk)
{
    // The original builds the eight corners of the box here, each with the
    // out-of-line copy of MEVertex's constructor (0x0044e9a0); that copy only
    // stays in the build while this body is empty. inline_depth(0) keeps the
    // call.
#pragma inline_depth(0)
    MEVertex corners[8];
    corners[0].m_position.m_x = 0; // keep it "used"
#pragma inline_depth()
    // TODO
}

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
