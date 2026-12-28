/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
#ifndef MISSILETRAIL_H
#define MISSILETRAIL_H

#include <vector>

#include "engine/me3dapi.h"
#include "engine/mecontrol.h"

// One point of the trail: where the missile was and when. AddPoint adds
// one each time. names guessed
struct CMissileTrailPoint { // SIZE 0x14
    MEVector3 m_position; // 0x00
    int m_time;           // 0x0c, the game's time then
    int m_driftTime;      // 0x10, the same time again; the drift moves it on to now
};

// The class chain comes from the RTTI. Only the destructors are declared so
// far.
// VTABLE: GRACHTEN 0x004ed7f8
// SIZE 0x118
class CMissileTrail : public MEControl {
public:
    CMissileTrail(); // loads missile_trail.bmp onto the face
    // FUNCTION: GRACHTEN 0x0044bef0
    // CMissileTrail::`scalar deleting destructor'
    virtual ~CMissileTrail(); // frees the buffer at 0xa4, member names guessed

    void Draw();                                // vtable+0x0c, draws the trail as a ribbon facing the camera
    float GetDrawDepth();                       // vtable+0x1c, the same number as MEParticleSystem's
    void AddPoint(const MEVector3& p_position); // 0x0044c040, adds a point and thins the trail out
    void End();              // name guessed: 0x0044c2c0, sets the flag and the start time

    // The VC6 vector object starts four bytes before its first pointer, so
    // this lands its pointers at 0xa4, 0xa8 and 0xac.
    std::vector<CMissileTrailPoint> m_points; // 0xa0, name guessed
    MEFace m_face;                            // 0xb0
    int m_growTime;                           // 0xe0, 100 at first
    int m_fadeTime;                           // 0xe4, 1000 at first
    float m_startWidth;                       // 0xe8, the width of a new point
    float m_midWidth;                         // 0xec, 0.2 at first
    float m_endWidth;                         // 0xf0, 2.0 at first
    int m_startShade;                         // 0xf4
    int m_midShade;                           // 0xf8, 0x7f at first
    int m_endShade;                           // 0xfc
    bool m_ending;                            // 0x100
    undefined m_unk0x101[0x03];               // 0x101
    int m_endDuration;                        // 0x104, 300 at first
    int m_endStart;                           // 0x108, when End ran; not set by the constructor
    float m_lineTolerance;                    // 0x10c, 0.05 at first
    float m_maxSpan;                          // 0x110, 10.0 at first
    float m_minSpan;                          // 0x114, 1.0 at first
};

MEReferencable* LoadMissileTrailTexture(); // 0x0044bf90, name guessed

// The insert (0x0044cbb0) and its helpers.
// TEMPLATE: GRACHTEN 0x0044cbb0
// ?insert@?$vector@UCMissileTrailPoint@@V?$allocator@UCMissileTrailPoint@@@std@@@std@@QAEPAUCMissileTrailPoint@@PAU3@ABU3@@Z

// TEMPLATE: GRACHTEN 0x0044cdb0
// ?size@?$vector@UCMissileTrailPoint@@V?$allocator@UCMissileTrailPoint@@@std@@@std@@QBEIXZ

// TEMPLATE: GRACHTEN 0x0044cde0
// ?_Ucopy@?$vector@UCMissileTrailPoint@@V?$allocator@UCMissileTrailPoint@@@std@@@std@@IAEPAUCMissileTrailPoint@@PBU3@0PAU3@@Z

// TEMPLATE: GRACHTEN 0x0044ce20
// ?_Ufill@?$vector@UCMissileTrailPoint@@V?$allocator@UCMissileTrailPoint@@@std@@@std@@IAEXPAUCMissileTrailPoint@@IABU3@@Z

// TEMPLATE: GRACHTEN 0x0044ce50
// ?_Construct@std@@YAXPAUCMissileTrailPoint@@ABU2@@Z

#endif // MISSILETRAIL_H
