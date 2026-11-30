#ifndef MENAVIGATOR_H
#define MENAVIGATOR_H

#include "decomp.h"
#include "engine/mecontrol.h"

class MEControl;
class MEWorld;

// Moves a control around. It adds itself to the current world when it is made
// and hands itself to its control. The class name comes from the RTTI; the
// members are not known yet.
// VTABLE: GRACHTEN 0x004ef79c
// SIZE 0x0c
class MENavigator {
public:
    MENavigator(MEControl* p_control);

    // FUNCTION: GRACHTEN 0x004a8b40
    // MENavigator::`scalar deleting destructor'
    virtual ~MENavigator()
    {
        if (m_world) {
            m_world->RemoveNavigator(this);
        }
    }

    virtual void VTable0x04() = 0; // vtable+0x04

    void Attach(); // name guessed: adds the navigator to the current world if it is in none
    void Detach(); // name guessed

    MEControl* m_control; // 0x04, name guessed
    MEWorld* m_world;     // 0x08, name guessed
};

#endif // MENAVIGATOR_H
