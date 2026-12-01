#include "menu.h"
#include "hudstyle.h"

// This file's copies of constants that several files define the same way.
// What they are for is not known yet.

// GLOBAL: GRACHTEN 0x005209d8
static MESize2 g_unk0x5209d8 = MESize2(0.03f, 0.05f);

// GLOBAL: GRACHTEN 0x005209d0
static MESize2 g_unk0x5209d0 = MESize2(0.04f, 0.06f);

// GLOBAL: GRACHTEN 0x005209c8
static MESize2 g_unk0x5209c8 = MESize2(-0.025f, 0.025f);

// GLOBAL: GRACHTEN 0x005209c4
static MEColor g_unk0x5209c4 = MEColor(0x7d, 0xad, 0xff);

// GLOBAL: GRACHTEN 0x005209c0
static MEColor g_unk0x5209c0 = MEColor(0x00, 0x00, 0x00);

// GLOBAL: GRACHTEN 0x005209bc
static MEColor g_unk0x5209bc = MEColor(0xb1, 0xcd, 0xff);

// Our build emits the vtable and the scalar deleting destructor only for a
// class with a constructor in the source.
// FUNCTION: GRACHTEN 0x0041a0a0
CMenuModule::CMenuModule() :
    m_unk0x18(NULL), m_unk0x1c(0), m_unk0x20(0), m_unk0x3c(0), m_unk0x40(200.0f), m_unk0x44(1.5707964f),
    m_unk0x48(0), m_unk0x7c(0), m_unk0x80(0), m_unk0x84(0), m_unk0x88(false), m_unk0x89(false),
    m_unk0x8a(false), m_unk0x8b(false)
{
}

// FUNCTION: GRACHTEN 0x0041a1d0
CMenuModule::~CMenuModule()
{
    if (g_world) {
        g_world->ReleaseCount();
        g_world = NULL;
    }
}

// FUNCTION: GRACHTEN 0x0041a310
void CMenuModule::VTable0x10()
{
    delete m_unk0x18;
    m_unk0x18 = NULL;
    if (m_unk0x30.m_unk0x00) {
        m_unk0x30.m_unk0x00->Release();
        m_unk0x30.m_unk0x00 = NULL;
    }
}

// STUB: GRACHTEN 0x0041a9e0
void CMenuModule::FUN_0041a9e0(int p_unk)
{
    // TODO
}

// STUB: GRACHTEN 0x0041ac00
void CMenuModule::VTable0x20()
{
    // TODO
}

// STUB: GRACHTEN 0x0041b150
int CMenuModule::VTable0x28()
{
    // TODO
    return 0;
}

// STUB: GRACHTEN 0x0041b200
void CMenuModule::VTable0x2c()
{
    // TODO
}

// STUB: GRACHTEN 0x0041b4c0
void CMenuModule::FUN_0041b4c0()
{
    // TODO
}
