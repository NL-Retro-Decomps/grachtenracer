#include "moviemodule.h"

DECOMP_SIZE_ASSERT(CMovieModule, 0x54)

// FUNCTION: GRACHTEN 0x0042d800
CMovieModule::CMovieModule(CString p_file) : m_file(p_file), m_unk0x50(false)
{
}

// FUNCTION: GRACHTEN 0x0042d8a0
CMovieModule::~CMovieModule()
{
}
