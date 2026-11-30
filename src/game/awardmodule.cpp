#include "module.h"

// The class chain comes from the RTTI. Only the matched slots are declared.

// VTABLE: GRACHTEN 0x004ed0e0
class CAwardModule : public CModule {
public:
    // FUNCTION: GRACHTEN 0x0042dcb0
    // CAwardModule::`scalar deleting destructor'
    virtual ~CAwardModule();
    CString VTable0x18(); // vtable+0x18
};

// FUNCTION: GRACHTEN 0x0042dc70
CString CAwardModule::VTable0x18()
{
    return "Award";
}

// STUB: GRACHTEN 0x0042dcd0
CAwardModule::~CAwardModule()
{
    // TODO
}
