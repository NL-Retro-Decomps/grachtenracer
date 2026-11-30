#include "module.h"

// The class chain comes from the RTTI. Only the matched slots are declared.

// VTABLE: GRACHTEN 0x004ed0e0
class CAwardModule : public CModule {
public:
    // FUNCTION: GRACHTEN 0x0042dcb0
    // CAwardModule::`scalar deleting destructor'
    virtual ~CAwardModule();
    CString VTable0x18();    // vtable+0x18
    undefined4 VTable0x1c(); // vtable+0x1c
};

// FUNCTION: GRACHTEN 0x0042dc70
CString CAwardModule::VTable0x18()
{
    return "Award";
}

// FUNCTION: GRACHTEN 0x0042dca0
undefined4 CAwardModule::VTable0x1c()
{
    return 0x2737;
}

// STUB: GRACHTEN 0x0042dcd0
CAwardModule::~CAwardModule()
{
    // TODO
}
