// Functions of files that are not in the port yet, because the rest of the file
// needs the whole game. They go when the file comes in.

#include "engine/mecontrol.h"
#include "engine/methreedwords.h"

// src/game/meiffid.cpp
CThreeDwords::CThreeDwords() : m_unk0x00(0), m_unk0x04(0), m_unk0x08(0)
{
}

// src/game/gamestrings.cpp
CThreeDwords::CThreeDwords(float p_x, float p_y, float p_z) : m_unk0x00(p_x), m_unk0x04(p_y), m_unk0x08(p_z)
{
}

// src/game/objectlist.cpp
void MEControl::VTable0x08()
{
}

// src/game/ingameinfocontrol_setupinfo3.cpp
CString MEControl::GetName()
{
    return "MEControl";
}

// src/game/iffids/ids_00441490.cpp
CString MEModel::GetFile()
{
    return m_unk0x10;
}
