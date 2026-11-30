#include "engine/mecontrol.h"

// The class chain comes from the RTTI. Only the matched slots are declared.

// VTABLE: GRACHTEN 0x004ed45c
class CEditControl : public METextControl {
public:
    CString GetName(); // vtable+0x24
};

// FUNCTION: GRACHTEN 0x0043f930
CString CEditControl::GetName()
{
    return "CEditControl";
}
