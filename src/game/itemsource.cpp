#include "objectlist.h"
#include "bridgebounds.h"
#include "canalbounds.h"

#include "engine/mereferencable.h" // MEReferencable::ReleaseCount (0x00404530)
#include "aicontroller.h" // CUserController, CRacerAIController
#include "ambientsoundcontrol.h"
#include "engine/mesplinenavigator.h"
#include "engine/meutil.h" // MEGetExtension
#include "boatcontrol.h" // CBoatControl's constructor (0x00430be0)
#include "torpedocontrol.h"
#include "gameinfo.h" // KeyDefaults: the byte at 0x08 is read from one of these
#include "level.h"
#include "waterarea.h" // the waypoints
#include "watercontrol.h" // CWaterControl (0x0040eae0 adds it to the world)
#include "unknowns.h" // CRefHolder::AddRefHolder (0x00403f20)

#include <math.h>
#include <mbstring.h> // _mbscmp (0x004b6e4a)

// The default constructor: the gravity and water actuators and the container
// the source works with; the initializer list empties the four plain pointer
// members the compiler would otherwise leave alone. name guessed
// FUNCTION: GRACHTEN 0x0040e470
CItemSource::CItemSource()
{
    m_unk0x30 = new MEGravityActuator();
    m_unk0x34 = new CWaterActuator();
    m_unk0x04 = new MEContainerControl();
}

// The exe keeps one copy of the entry block's vector destructor (0x00403ee0)
// and nothing in it calls it. Until a real vector member is decompiled, this
// call on a zeroed block of memory (which frees nothing) is what keeps that
// one copy in the build; inline_depth(0) stops it being expanded away here.
// name guessed
#pragma inline_depth(0)
void FUN_itemsource_entryvector_holder()
{
    unsigned long rgEmpty[4] = { 0, 0, 0, 0 };
    ((CEntryVector*) rgEmpty)->CEntryVector::~CEntryVector();
}
#pragma inline_depth()

// The SCEN chunk ID, in game/iffids/ids_0040db40.cpp. name guessed
extern MEIffID g_itemSourceIdSCEN;

void FUN_00408200(float p_progress); // 0x00408200, in game/grachtenapp.cpp: moves the shutter while a level loads
void ReadItemSource(CGameInfoParams& p_params, CGameInfoFile& p_file, CItemSource* p_source); // 0x0040f290, in game/iffids/ids_0040db40.cpp

// The first and last assignments in the file constructor keep the call
// to ReleaseCount (0x00404530). name guessed
template <class T>
static inline void SetSourceRef(MERefPtr<T>& p_ref, T* p_value)
{
    if (p_ref.m_ptr != p_value) {
        if (p_ref.m_ptr) {
            p_ref.m_ptr->ReleaseCount();
            p_ref.m_ptr = NULL;
        }
        p_ref.m_ptr = p_value;
        p_ref.AddRefHolder();
    }
}

// Makes what the default constructor makes, then reads the source from the
// file p_name: a SCEN chunk, or an error message. names guessed
// FUNCTION: GRACHTEN 0x0040e620
CItemSource::CItemSource(const char* p_name) : m_unk0x00(p_name)
{
    SetSourceRef(m_unk0x30, new MEGravityActuator());
    m_unk0x34 = new CWaterActuator();
    SetSourceRef(m_unk0x04, new MEContainerControl());

    CGameInfoParams params(p_name); // name guessed
    if (params.m_unk0x00) {
        params.SetRange(FUN_00408200, 0.02f);
        CGameInfoFile file(params); // name guessed
        if (file.m_unk0x04.m_id != g_itemSourceIdSCEN.m_id) {
            MEDebugPrint("ERROR: %s, unexpected chunk %s, expected %s.\n", p_name,
                         file.m_unk0x04.GetIdString(), g_itemSourceIdSCEN.GetIdString());
        }
        else {
            ReadItemSource(params, file, this);
            file.Close();
        }
    }
}

// The level and both actuators use the form of MERefPtr assignment that
// calls AddRefHolder on the new pointer, even for NULL. name guessed
template <class T>
static inline void SetControlRef(MERefPtr<T>& p_control, T* p_value = NULL)
{
    if (p_control.m_ptr != p_value) {
        p_control.Clear();
        p_control.m_ptr = p_value;
        p_control.AddRefHolder();
    }
}

// The template folds away AddRefHolder for the level. This overload
// leaves both Clear and AddRefHolder out of line. name guessed
#pragma inline_depth(0)
static inline void SetControlRef(MERefPtr<CLevel>& p_control)
{
    if (p_control.m_ptr) {
        p_control.Clear();
        p_control.m_ptr = NULL;
        p_control.AddRefHolder();
    }
}
#pragma inline_depth()

// These inlined reads leave Clear out of line for all five controls. name guessed
static inline MEWorld* GetWorld()
{
    return g_world;
}

// Lets the level, the bounds, the water and the container go, and takes the
// two actuators out of the world. names guessed
// Reading m_ptr directly keeps the water actuator's final Clear as a call.
// FUNCTION: GRACHTEN 0x0040e880
CItemSource::~CItemSource()
{
    if (m_unk0x08.m_ptr) {
        m_unk0x08.m_ptr->VTable0x04();
        SetControlRef(m_unk0x08);
    }
    if (m_unk0x10.m_ptr) {
        m_unk0x10.m_ptr->VTable0x04();
        m_unk0x10 = NULL;
    }
    if (m_unk0x18.m_ptr) {
        m_unk0x18.m_ptr->VTable0x04();
        m_unk0x18 = NULL;
    }
    if (m_unk0x20.m_ptr) {
        m_unk0x20.m_ptr->VTable0x04();
        m_unk0x20 = NULL;
    }
    if (m_unk0x04.m_ptr) {
        m_unk0x04.m_ptr->VTable0x04();
        m_unk0x04 = NULL;
    }
    if (GetWorld()) {
        GetWorld()->RemoveObserver((MEControlObserver*) (MEGravityActuator*) m_unk0x30);
    }
    SetControlRef(m_unk0x30);
    if (GetWorld()) {
        GetWorld()->RemoveObserver((MEControlObserver*) (CWaterActuator*) m_unk0x34);
    }
    SetControlRef(m_unk0x34);
}

// Adds the source's controls and its two observers to the world, switches the
// ambient sounds of its entries on, and wakes the level at 0x08. name guessed
// FUNCTION: GRACHTEN 0x0040eae0
void CItemSource::FUN_0040eae0() // name guessed
{
    g_world->AddChild(m_unk0x04);
    g_world->AddChild(m_unk0x08);
    g_world->AddChild(m_unk0x10);
    g_world->AddChild(m_unk0x18);
    g_world->AddChild(m_unk0x20);
    g_world->AddObserver((MEControlObserver*) m_unk0x30.m_ptr);
    g_world->AddObserver((MEControlObserver*) m_unk0x34.m_ptr);
    for (CItemSourceEntry* entry = m_unk0x38.begin(); entry != m_unk0x38.end(); entry++) {
        CAmbientSoundControl* control = dynamic_cast<CAmbientSoundControl*>((MEControl*) entry->m_unk0x40);
        if (control) {
            control->m_unk0xb8 = true;
            if (control->m_sound) {
                control->m_sound->VTable0x1c(false);
            }
        }
    }
    if (m_unk0x08) {
        m_unk0x08->VTable0x3c(1);
    }
}

// Makes the control of a new entry: a sound for a .wav file, a floating model
// when the byte at 0x38 is set, else a plain model. With a second name it
// follows that spline; else it goes into the sector it is in. The old control
// is dropped through the out-of-line MERefPtr::Clear (0x0041b700), as in
// gamemodule.cpp. names guessed
// FUNCTION: GRACHTEN 0x0040ebb0
CItemSourceEntry* CItemSource::AddEntry(const CItemSourceEntry& p_entry) // name guessed
{
    m_unk0x38.push_back(p_entry);
    bool sound = MEGetExtension(m_unk0x38.back().m_unk0x00).CompareNoCase("wav") == 0; // name guessed
    if (!sound && m_unk0x38.back().m_unk0x38) {
        MEControl* control = new CFakeFloatingControl(m_unk0x38.back().m_unk0x08, m_unk0x38.back().m_unk0x00); // name guessed
        MERefPtr<MEControl>& ref = m_unk0x38.back().m_unk0x40; // name guessed
        if (ref.m_ptr != control) {
#pragma inline_depth(0)
            ((MERefPtr<MEReferencable>&) ref).Clear();
#pragma inline_depth()
            ref.m_ptr = control;
            ((CRefHolder*) &ref)->AddRefHolder();
        }
    }
    else if (sound) {
        MEControl* control = new CAmbientSoundControl(m_unk0x38.back().m_unk0x08, m_unk0x38.back().m_unk0x00); // name guessed
        MERefPtr<MEControl>& ref = m_unk0x38.back().m_unk0x40; // name guessed
        if (ref.m_ptr != control) {
#pragma inline_depth(0)
            ((MERefPtr<MEReferencable>&) ref).Clear();
#pragma inline_depth()
            ref.m_ptr = control;
            ((CRefHolder*) &ref)->AddRefHolder();
        }
    }
    else {
        MEControl* control = new MEModelControl(m_unk0x38.back().m_unk0x08, m_unk0x38.back().m_unk0x00); // name guessed
        MERefPtr<MEControl>& ref = m_unk0x38.back().m_unk0x40; // name guessed
        if (ref.m_ptr != control) {
#pragma inline_depth(0)
            ((MERefPtr<MEReferencable>&) ref).Clear();
#pragma inline_depth()
            ref.m_ptr = control;
            if (control) {
                control->AddRef();
            }
        }
    }
    if (!m_unk0x38.back().m_unk0x04.IsEmpty()) {
        MESplineNavigator* navigator = new MESplineNavigator(m_unk0x38.back().m_unk0x40, (const char*) m_unk0x38.back().m_unk0x04); // name guessed
        m_unk0x38.back().m_unk0x40->VTable0x38(navigator);
        navigator->m_loop = true;
        navigator->m_active = true;
        m_unk0x04->AddChild(m_unk0x38.back().m_unk0x40);
    }
    else if (sound) {
        m_unk0x04->AddChild(m_unk0x38.back().m_unk0x40);
    }
    else {
        m_unk0x08->FUN_0044af70(m_unk0x38.back().m_unk0x40);
    }
    return &m_unk0x38.back();
}

// The entry of the control made from this source, or NULL when the source has
// none. name guessed
// FUNCTION: GRACHTEN 0x0040f030
CItemSourceEntry* CItemSource::FindControl(MEControl* p_control) // name guessed
{
    for (CItemSourceEntry* entry = m_unk0x38.begin(); entry != m_unk0x38.end(); entry++) {
        if (entry->m_unk0x40 == p_control) {
            return entry;
        }
    }
    return NULL;
}

// FindControl inlined: the entry whose control is p_control, or NULL.
// name guessed
static inline CItemSourceEntry* FindEntry(CItemSourceEntry* p_first, CItemSourceEntry* p_last, MEControl* p_control)
{
    for (CItemSourceEntry* entry = p_first; entry != p_last; entry++) {
        if (entry->m_unk0x40 == p_control) {
            return entry;
        }
    }
    return NULL;
}

// The test reads the list's last entry, not the one found. name guessed
// FUNCTION: GRACHTEN 0x0040f050
void CItemSource::UpdateSector(MEControl* p_control) // name guessed
{
    CItemSourceEntry* first = m_unk0x38.begin(); // name guessed
    CItemSourceEntry* last = m_unk0x38.end();    // name guessed
    CItemSourceEntry* entry = FindEntry(first, last, p_control); // name guessed
    if (entry != NULL && last[-1].m_unk0x04.IsEmpty()) {
        MERefPtr<MEControl> control = p_control; // name guessed
        m_unk0x08->FUN_0044b070((undefined4) (MEControl*) control);
        m_unk0x08->FUN_0044af70(control);
    }
}

// FUNCTION: GRACHTEN 0x0040f100
void CItemSource::RemoveControl(MEControl* p_control) // name guessed
{
    for (CItemSourceEntry* entry = m_unk0x38.begin(); entry != m_unk0x38.end(); entry++) {
        if (entry->m_unk0x40 == p_control) {
            m_unk0x08->FUN_0044b070((undefined4) p_control);
            ((MEContainerControl*)m_unk0x04)->RemoveChild(p_control);
            m_unk0x38.erase(entry);
            return;
        }
    }
}

// FUNCTION: GRACHTEN 0x0040f210
void CItemSource::FUN_0040f210()
{
    if (m_unk0x08) {
        m_unk0x08->VTable0x3c(1);
    }
}

// Switches the ambient sounds of the source on or off. name guessed
// FUNCTION: GRACHTEN 0x0040f220
void CItemSource::EnableAmbientSounds(bool p_enable)
{
    for (CItemSourceEntry* entry = m_unk0x38.begin(); entry != m_unk0x38.end(); entry++) {
        CAmbientSoundControl* control = dynamic_cast<CAmbientSoundControl*>((MEControl*) entry->m_unk0x40);
        if (control) {
            control->m_unk0xb8 = p_enable;
            if (control->m_sound) {
                if (p_enable) {
                    control->m_sound->VTable0x1c(false);
                }
                else {
                    control->m_sound->VTable0x24();
                }
            }
        }
    }
}
