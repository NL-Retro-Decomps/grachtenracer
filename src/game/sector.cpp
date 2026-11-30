#include "engine/mecontrol.h"

// The class chain comes from the RTTI. Only the matched slots are declared.

// VTABLE: GRACHTEN 0x004ed8c0
class CSector : public MEContainerControl {
public:
    // FUNCTION: GRACHTEN 0x0044e260
    // CSector::`scalar deleting destructor'
    virtual ~CSector();
    CString GetName(); // vtable+0x24

    CString m_name; // 0xb0, name guessed
};

// FUNCTION: GRACHTEN 0x0044e230
CString CSector::GetName()
{
    return m_name;
}

// STUB: GRACHTEN 0x0044e280
CSector::~CSector()
{
    // TODO
}
