/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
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
CScenery::CScenery()
{
    m_gravity = new MEGravityActuator();
    m_waterActuator = new CWaterActuator();
    m_container = new MEContainerControl();
}

// The exe keeps one copy of the entry block's vector destructor (0x00403ee0)
// and nothing in it calls it. This call on a zeroed block of memory (which
// frees nothing) keeps that copy in the build; inline_depth(0) stops it being
// expanded away here. name guessed
#pragma inline_depth(0)
void FUN_itemsource_entryvector_holder()
{
    unsigned long rgEmpty[4] = { 0, 0, 0, 0 };
    ((CEntryVector*) rgEmpty)->CEntryVector::~CEntryVector();
}
#pragma inline_depth()

// The SCEN chunk ID, in game/iffids/ids_0040db40.cpp. name guessed
extern MEIffID g_itemSourceIdSCEN;

void ShowLoadProgress(float p_progress); // 0x00408200, in game/grachtenapp.cpp: moves the shutter while a level loads
void ReadScenery(MEIFFReader& p_reader, MEIFFReadChunk& p_chunk, CScenery* p_source); // 0x0040f290, in game/iffids/ids_0040db40.cpp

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
CScenery::CScenery(const char* p_name) : m_name(p_name)
{
    SetSourceRef(m_gravity, new MEGravityActuator());
    m_waterActuator = new CWaterActuator();
    SetSourceRef(m_container, new MEContainerControl());

    MEIFFReader reader(p_name);
    if (reader.m_ok) {
        reader.SetProgress(ShowLoadProgress, 0.02f);
        MEIFFReadChunk root(reader);
        if (root.m_id.m_id != g_itemSourceIdSCEN.m_id) {
            MEDebugPrint("ERROR: %s, unexpected chunk %s, expected %s.\n", p_name,
                         root.m_id.GetText(), g_itemSourceIdSCEN.GetText());
        }
        else {
            ReadScenery(reader, root, this);
            root.Close();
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
CScenery::~CScenery()
{
    if (m_level.m_ptr) {
        m_level.m_ptr->Kill();
        SetControlRef(m_level);
    }
    if (m_canalBounds.m_ptr) {
        m_canalBounds.m_ptr->Kill();
        m_canalBounds = NULL;
    }
    if (m_bridgeBounds.m_ptr) {
        m_bridgeBounds.m_ptr->Kill();
        m_bridgeBounds = NULL;
    }
    if (m_water.m_ptr) {
        m_water.m_ptr->Kill();
        m_water = NULL;
    }
    if (m_container.m_ptr) {
        m_container.m_ptr->Kill();
        m_container = NULL;
    }
    if (GetWorld()) {
        GetWorld()->RemoveObserver((MEControlObserver*) (MEGravityActuator*) m_gravity);
    }
    SetControlRef(m_gravity);
    if (GetWorld()) {
        GetWorld()->RemoveObserver((MEControlObserver*) (CWaterActuator*) m_waterActuator);
    }
    SetControlRef(m_waterActuator);
}

// Adds the source's controls and its two observers to the world, switches the
// ambient sounds of its entries on, and wakes the level at 0x08. name guessed
// FUNCTION: GRACHTEN 0x0040eae0
void CScenery::AddToWorld()
{
    g_world->AddChild(m_container);
    g_world->AddChild(m_level);
    g_world->AddChild(m_canalBounds);
    g_world->AddChild(m_bridgeBounds);
    g_world->AddChild(m_water);
    g_world->AddObserver((MEControlObserver*) m_gravity.m_ptr);
    g_world->AddObserver((MEControlObserver*) m_waterActuator.m_ptr);
    for (CSceneryItem* entry = m_items.begin(); entry != m_items.end(); entry++) {
        CAmbientSoundControl* control = dynamic_cast<CAmbientSoundControl*>((MEControl*) entry->m_control);
        if (control) {
            control->m_enabled = true;
            if (control->m_sound) {
                control->m_sound->Play(false);
            }
        }
    }
    if (m_level) {
        m_level->Relight(1);
    }
}

// Makes the control of a new entry: a sound for a .wav file, a floating model
// when the byte at 0x38 is set, else a plain model. With a second name it
// follows that spline; else it goes into the sector it is in. The old control
// is dropped through the out-of-line MERefPtr::Clear (0x0041b700), as in
// gamemodule.cpp. names guessed
// FUNCTION: GRACHTEN 0x0040ebb0
CSceneryItem* CScenery::AddEntry(const CSceneryItem& p_entry) // name guessed
{
    m_items.push_back(p_entry);
    bool sound = MEGetExtension(m_items.back().m_file).CompareNoCase("wav") == 0; // name guessed
    if (!sound && m_items.back().m_floats) {
        MEControl* control = new CFakeFloatingControl(m_items.back().m_transform, m_items.back().m_file); // name guessed
        CSceneryItemRef& ref = m_items.back().m_control;
        if (ref.m_ptr != control) {
#pragma inline_depth(0)
            ((MERefPtr<MEReferencable>&) ref).Clear();
#pragma inline_depth()
            ref.m_ptr = control;
            ((CRefHolder*) &ref)->AddRefHolder();
        }
    }
    else if (sound) {
        MEControl* control = new CAmbientSoundControl(m_items.back().m_transform, m_items.back().m_file); // name guessed
        CSceneryItemRef& ref = m_items.back().m_control;
        if (ref.m_ptr != control) {
#pragma inline_depth(0)
            ((MERefPtr<MEReferencable>&) ref).Clear();
#pragma inline_depth()
            ref.m_ptr = control;
            ((CRefHolder*) &ref)->AddRefHolder();
        }
    }
    else {
        MEControl* control = new MEModelControl(m_items.back().m_transform, m_items.back().m_file); // name guessed
        CSceneryItemRef& ref = m_items.back().m_control;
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
    if (!m_items.back().m_splineFile.IsEmpty()) {
        MESplineNavigator* navigator = new MESplineNavigator(m_items.back().m_control, (const char*) m_items.back().m_splineFile); // name guessed
        m_items.back().m_control->SetNavigator(navigator);
        navigator->m_loop = true;
        navigator->m_active = true;
        m_container->AddChild(m_items.back().m_control);
    }
    else if (sound) {
        m_container->AddChild(m_items.back().m_control);
    }
    else {
        m_level->AddControl(m_items.back().m_control);
    }
    return &m_items.back();
}

// The entry of the control made from this source, or NULL when the source has
// none. name guessed
// FUNCTION: GRACHTEN 0x0040f030
CSceneryItem* CScenery::FindControl(MEControl* p_control) // name guessed
{
    for (CSceneryItem* entry = m_items.begin(); entry != m_items.end(); entry++) {
        if (entry->m_control == p_control) {
            return entry;
        }
    }
    return NULL;
}

// FindControl inlined: the entry whose control is p_control, or NULL.
// name guessed
static inline CSceneryItem* FindEntry(CSceneryItem* p_first, CSceneryItem* p_last, MEControl* p_control)
{
    for (CSceneryItem* entry = p_first; entry != p_last; entry++) {
        if (entry->m_control == p_control) {
            return entry;
        }
    }
    return NULL;
}

// The test reads the list's last entry, not the one found. name guessed
// FUNCTION: GRACHTEN 0x0040f050
void CScenery::UpdateSector(MEControl* p_control) // name guessed
{
    CSceneryItem* first = m_items.begin(); // name guessed
    CSceneryItem* last = m_items.end();    // name guessed
    CSceneryItem* entry = FindEntry(first, last, p_control); // name guessed
    if (entry != NULL && last[-1].m_splineFile.IsEmpty()) {
        MERefPtr<MEControl> control = p_control; // name guessed
        m_level->RemoveControl((undefined4) (MEControl*) control);
        m_level->AddControl(control);
    }
}

// FUNCTION: GRACHTEN 0x0040f100
void CScenery::RemoveControl(MEControl* p_control)
{
    for (CSceneryItem* entry = m_items.begin(); entry != m_items.end(); entry++) {
        if (entry->m_control == p_control) {
            m_level->RemoveControl((undefined4) p_control);
            ((MEContainerControl*)m_container)->RemoveChild(p_control);
            m_items.erase(entry);
            return;
        }
    }
}

// FUNCTION: GRACHTEN 0x0040f210
void CScenery::Relight()
{
    if (m_level) {
        m_level->Relight(1);
    }
}

// Switches the ambient sounds of the source on or off. name guessed
// FUNCTION: GRACHTEN 0x0040f220
void CScenery::EnableAmbientSounds(bool p_enable)
{
    for (CSceneryItem* entry = m_items.begin(); entry != m_items.end(); entry++) {
        CAmbientSoundControl* control = dynamic_cast<CAmbientSoundControl*>((MEControl*) entry->m_control);
        if (control) {
            control->m_enabled = p_enable;
            if (control->m_sound) {
                if (p_enable) {
                    control->m_sound->Play(false);
                }
                else {
                    control->m_sound->Stop();
                }
            }
        }
    }
}
