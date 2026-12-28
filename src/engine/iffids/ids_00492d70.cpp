/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
#include "game/gameinfo.h"
#include "engine/menavigator.h"
#include "engine/mecontrol.h"
#include "engine/memath.h"
#include "engine/methreedwords.h"
#include "game/game.h"
#include <mmsystem.h> // mmioFOURCC; MEIffID comes from gameinfo.h
#pragma hdrstop

// One more copy of the chunk-ID list, for the globals at 0x005238ac down to
// 0x00523798. Each source file that included the ID list got its own copy; the
// initializers here are at 0x00492d70-0x004931c0. It follows the code of our
// med3d.cpp, so it is probably that file's copy. The names are guesses, and
// `static` keeps the copies apart. The physics navigator's save function
// (0x00493540) uses this copy, so it is written at the end.
//
// This copy has two more initializers after the list (0x004931d0 and
// 0x004931e0), which set two floats; they are at the end.

// GLOBAL: GRACHTEN 0x005238ac
static MEIffID g_idMDL = mmioFOURCC('M', 'D', 'L', ' '); // name guessed

// GLOBAL: GRACHTEN 0x005238a8
static MEIffID g_idSMDL = mmioFOURCC('S', 'M', 'D', 'L'); // name guessed

// GLOBAL: GRACHTEN 0x005238a4
static MEIffID g_idMESH = mmioFOURCC('M', 'E', 'S', 'H'); // name guessed

// GLOBAL: GRACHTEN 0x005238a0
static MEIffID g_idMATR = mmioFOURCC('M', 'A', 'T', 'R'); // name guessed

// GLOBAL: GRACHTEN 0x0052389c
static MEIffID g_idVTXB = mmioFOURCC('V', 'T', 'X', 'B'); // name guessed

// GLOBAL: GRACHTEN 0x00523898
static MEIffID g_idVTIB = mmioFOURCC('V', 'T', 'I', 'B'); // name guessed

// GLOBAL: GRACHTEN 0x00523894
static MEIffID g_idSPLN = mmioFOURCC('S', 'P', 'L', 'N'); // name guessed

// GLOBAL: GRACHTEN 0x00523890
static MEIffID g_idPHYS = mmioFOURCC('P', 'H', 'Y', 'S'); // name guessed

// GLOBAL: GRACHTEN 0x0052388c
static MEIffID g_idFOG = mmioFOURCC('F', 'O', 'G', ' '); // name guessed

// GLOBAL: GRACHTEN 0x00523888
static MEIffID g_idAMBL = mmioFOURCC('A', 'M', 'B', 'L'); // name guessed

// GLOBAL: GRACHTEN 0x00523884
static MEIffID g_idDIRL = mmioFOURCC('D', 'I', 'R', 'L'); // name guessed

// GLOBAL: GRACHTEN 0x00523880
static MEIffID g_idLENS = mmioFOURCC('L', 'E', 'N', 'S'); // name guessed

// GLOBAL: GRACHTEN 0x0052387c
static MEIffID g_id3DST = mmioFOURCC('3', 'D', 'S', 'T'); // name guessed

// GLOBAL: GRACHTEN 0x00523878
static MEIffID g_idAUST = mmioFOURCC('A', 'U', 'S', 'T'); // name guessed

// GLOBAL: GRACHTEN 0x00523874
static MEIffID g_idAUSS = mmioFOURCC('A', 'U', 'S', 'S'); // name guessed

// GLOBAL: GRACHTEN 0x00523870
static MEIffID g_idPTCL = mmioFOURCC('P', 'T', 'C', 'L'); // name guessed

// GLOBAL: GRACHTEN 0x0052386c
static MEIffID g_idTDBE = mmioFOURCC('T', 'D', 'B', 'E'); // name guessed

// GLOBAL: GRACHTEN 0x00523868
static MEIffID g_idNAME = mmioFOURCC('N', 'A', 'M', 'E'); // name guessed

// GLOBAL: GRACHTEN 0x00523864
static MEIffID g_idLIST = mmioFOURCC('L', 'I', 'S', 'T'); // name guessed

// GLOBAL: GRACHTEN 0x00523860
static MEIffID g_idITEM = mmioFOURCC('I', 'T', 'E', 'M'); // name guessed

// GLOBAL: GRACHTEN 0x0052385c
static MEIffID g_idPROP = mmioFOURCC('P', 'R', 'O', 'P'); // name guessed

// GLOBAL: GRACHTEN 0x00523858
static MEIffID g_idACOL = mmioFOURCC('A', 'C', 'O', 'L'); // name guessed

// GLOBAL: GRACHTEN 0x00523854
static MEIffID g_idDCOL = mmioFOURCC('D', 'C', 'O', 'L'); // name guessed

// GLOBAL: GRACHTEN 0x00523850
static MEIffID g_idSCOL = mmioFOURCC('S', 'C', 'O', 'L'); // name guessed

// GLOBAL: GRACHTEN 0x0052384c
static MEIffID g_idSLVL = mmioFOURCC('S', 'L', 'V', 'L'); // name guessed

// GLOBAL: GRACHTEN 0x00523848
static MEIffID g_idGLOS = mmioFOURCC('G', 'L', 'O', 'S'); // name guessed

// GLOBAL: GRACHTEN 0x00523844
static MEIffID g_idTEX = mmioFOURCC('T', 'E', 'X', ' '); // name guessed

// GLOBAL: GRACHTEN 0x00523840
static MEIffID g_idTEXA = mmioFOURCC('T', 'E', 'X', 'A'); // name guessed

// GLOBAL: GRACHTEN 0x0052383c
static MEIffID g_idTEXE = mmioFOURCC('T', 'E', 'X', 'E'); // name guessed

// GLOBAL: GRACHTEN 0x00523838
static MEIffID g_idALPH = mmioFOURCC('A', 'L', 'P', 'H'); // name guessed

// GLOBAL: GRACHTEN 0x00523834
static MEIffID g_idZRD = mmioFOURCC('Z', 'R', 'D', ' '); // name guessed

// GLOBAL: GRACHTEN 0x00523830
static MEIffID g_idZWR = mmioFOURCC('Z', 'W', 'R', ' '); // name guessed

// GLOBAL: GRACHTEN 0x0052382c
static MEIffID g_idSPHR = mmioFOURCC('S', 'P', 'H', 'R'); // name guessed

// GLOBAL: GRACHTEN 0x00523828
static MEIffID g_idSPHT = mmioFOURCC('S', 'P', 'H', 'T'); // name guessed

// GLOBAL: GRACHTEN 0x00523824
static MEIffID g_idDIM = mmioFOURCC('D', 'I', 'M', ' '); // name guessed

// GLOBAL: GRACHTEN 0x00523820
static MEIffID g_idMASS = mmioFOURCC('M', 'A', 'S', 'S'); // name guessed

// GLOBAL: GRACHTEN 0x0052381c
static MEIffID g_idELAS = mmioFOURCC('E', 'L', 'A', 'S'); // name guessed

// GLOBAL: GRACHTEN 0x00523818
static MEIffID g_idFRIC = mmioFOURCC('F', 'R', 'I', 'C'); // name guessed

// GLOBAL: GRACHTEN 0x00523814
static MEIffID g_idCDMP = mmioFOURCC('C', 'D', 'M', 'P'); // name guessed

// GLOBAL: GRACHTEN 0x00523810
static MEIffID g_idDMP = mmioFOURCC('D', 'M', 'P', ' '); // name guessed

// GLOBAL: GRACHTEN 0x0052380c
static MEIffID g_idFLAR = mmioFOURCC('F', 'L', 'A', 'R'); // name guessed

// GLOBAL: GRACHTEN 0x00523808
static MEIffID g_idSPRG = mmioFOURCC('S', 'P', 'R', 'G'); // name guessed

// GLOBAL: GRACHTEN 0x00523804
static MEIffID g_idDEST = mmioFOURCC('D', 'E', 'S', 'T'); // name guessed

// GLOBAL: GRACHTEN 0x00523800
static MEIffID g_idEMIS = mmioFOURCC('E', 'M', 'I', 'S'); // name guessed

// GLOBAL: GRACHTEN 0x005237fc
static MEIffID g_idLIFE = mmioFOURCC('L', 'I', 'F', 'E'); // name guessed

// GLOBAL: GRACHTEN 0x005237f8
static MEIffID g_idSPRD = mmioFOURCC('S', 'P', 'R', 'D'); // name guessed

// GLOBAL: GRACHTEN 0x005237f4
static MEIffID g_idSPEE = mmioFOURCC('S', 'P', 'E', 'E'); // name guessed

// GLOBAL: GRACHTEN 0x005237f0
static MEIffID g_idPLAN = mmioFOURCC('P', 'L', 'A', 'N'); // name guessed

// GLOBAL: GRACHTEN 0x005237ec
static MEIffID g_idISPD = mmioFOURCC('I', 'S', 'P', 'D'); // name guessed

// GLOBAL: GRACHTEN 0x005237e8
static MEIffID g_idACCL = mmioFOURCC('A', 'C', 'C', 'L'); // name guessed

// GLOBAL: GRACHTEN 0x005237e4
static MEIffID g_idLINE = mmioFOURCC('L', 'I', 'N', 'E'); // name guessed

// GLOBAL: GRACHTEN 0x005237e0
static MEIffID g_idRSPD = mmioFOURCC('R', 'S', 'P', 'D'); // name guessed

// GLOBAL: GRACHTEN 0x005237dc
static MEIffID g_idSSZE = mmioFOURCC('S', 'S', 'Z', 'E'); // name guessed

// GLOBAL: GRACHTEN 0x005237d8
static MEIffID g_idMSZE = mmioFOURCC('M', 'S', 'Z', 'E'); // name guessed

// GLOBAL: GRACHTEN 0x005237d4
static MEIffID g_idESZE = mmioFOURCC('E', 'S', 'Z', 'E'); // name guessed

// GLOBAL: GRACHTEN 0x005237d0
static MEIffID g_idSCOL2 = mmioFOURCC('S', 'C', 'O', 'L'); // name guessed

// GLOBAL: GRACHTEN 0x005237cc
static MEIffID g_idMCOL = mmioFOURCC('M', 'C', 'O', 'L'); // name guessed

// GLOBAL: GRACHTEN 0x005237c8
static MEIffID g_idECOL = mmioFOURCC('E', 'C', 'O', 'L'); // name guessed

// GLOBAL: GRACHTEN 0x005237c4
static MEIffID g_idANIT = mmioFOURCC('A', 'N', 'I', 'T'); // name guessed

// GLOBAL: GRACHTEN 0x005237c0
static MEIffID g_idANIT2 = mmioFOURCC('A', 'N', 'I', 'T'); // name guessed

// GLOBAL: GRACHTEN 0x005237bc
static MEIffID g_idLGT1 = mmioFOURCC('L', 'G', 'T', '1'); // name guessed

// GLOBAL: GRACHTEN 0x005237b8
static MEIffID g_idLGTA = mmioFOURCC('L', 'G', 'T', 'A'); // name guessed

// GLOBAL: GRACHTEN 0x005237b4
static MEIffID g_idREFL = mmioFOURCC('R', 'E', 'F', 'L'); // name guessed

// GLOBAL: GRACHTEN 0x005237b0
static MEIffID g_idMIPS = mmioFOURCC('M', 'I', 'P', 'S'); // name guessed

// GLOBAL: GRACHTEN 0x005237ac
static MEIffID g_idATES = mmioFOURCC('A', 'T', 'E', 'S'); // name guessed

// GLOBAL: GRACHTEN 0x005237a8
static MEIffID g_idATVL = mmioFOURCC('A', 'T', 'V', 'L'); // name guessed

// GLOBAL: GRACHTEN 0x005237a4
static MEIffID g_idWIND = mmioFOURCC('W', 'I', 'N', 'D'); // name guessed

// GLOBAL: GRACHTEN 0x005237a0
static MEIffID g_idSMOO = mmioFOURCC('S', 'M', 'O', 'O'); // name guessed

// GLOBAL: GRACHTEN 0x0052379c
static MEIffID g_idDFOG = mmioFOURCC('D', 'F', 'O', 'G'); // name guessed

// GLOBAL: GRACHTEN 0x00523798
static MEIffID g_idTEXF = mmioFOURCC('T', 'E', 'X', 'F'); // name guessed

inline double Square(double p_value) // name guessed
{
    return p_value * p_value;
}

// GLOBAL: GRACHTEN 0x00523794
static float g_restSpeedSquared = Square(0.5f); // name guessed

// Ten degrees in radians, squared. The constant in the exe is only right to
// the last bit when this is worked out in double, so not with MEDegToRad.
// GLOBAL: GRACHTEN 0x00523790
static float g_restSpinSquared = Square(10.0 * 3.14159265358979 / 180.0); // name guessed

// Reads a PHYS group into p_navigator: starts from the body it has, takes
// what the DIM, MASS, ELAS and FRIC chunks give and sets the body with it;
// CDMP goes straight to the two dampings. names guessed
// FUNCTION: GRACHTEN 0x00493370
void ReadPhysics(MEIFFReader& p_reader, MEIFFReadChunk& p_chunk, MEPhysicsNavigator* p_navigator) // name guessed
{
    if (p_chunk.m_isGroup && p_chunk.m_id.m_id == g_idPHYS.m_id) {
        MEVector3 size = p_navigator->m_size; // name guessed
        MEVector3 friction = p_navigator->m_friction;
        float mass = p_navigator->GetMass(); // name guessed
        MEVector3 friction2; // name guessed
        friction2 = p_navigator->m_friction2;
        float elasticity = p_navigator->GetElasticity();
        if (p_chunk.NextChunk()) {
            do {
                MEIFFReadChunk chunk(p_reader);
                if (chunk.m_id.m_id == g_idDIM.m_id) {
                    ReadIffFloat(p_reader, &size.m_x);
                    ReadIffFloat(p_reader, &size.m_y);
                    ReadIffFloat(p_reader, &size.m_z);
                }
                else if (chunk.m_id.m_id == g_idMASS.m_id) {
                    ReadIffFloat(p_reader, &mass);
                }
                else if (chunk.m_id.m_id == g_idELAS.m_id) {
                    ReadIffFloat(p_reader, &elasticity);
                }
                else if (chunk.m_id.m_id == g_idFRIC.m_id) {
                    ReadIffFloat(p_reader, &friction.m_x);
                    ReadIffFloat(p_reader, &friction.m_y);
                    ReadIffFloat(p_reader, &friction.m_z);
                    ReadIffFloat(p_reader, &friction2.m_x);
                    ReadIffFloat(p_reader, &friction2.m_y);
                    ReadIffFloat(p_reader, &friction2.m_z);
                }
                else if (chunk.m_id.m_id == g_idCDMP.m_id) {
                    float damping; // name guessed
                    float damping2; // name guessed
                    ReadIffFloat(p_reader, &damping);
                    ReadIffFloat(p_reader, &damping2);
                    p_navigator->SetDamping(damping, damping2);
                }
                chunk.Close();
            } while (p_chunk.NextChunk());
        }
        p_navigator->SetBody(size, mass, elasticity, friction, friction2);
    }
    p_chunk.Close();
}

// Saves a physics navigator's body: a PHYS group with the box size (DIM), the
// mass (MASS), the elasticity (ELAS), the friction (FRIC) and the damping
// (CDMP). names guessed
// FUNCTION: GRACHTEN 0x00493540
void WritePhysics(MEIFFOStream& p_writer, MEPhysicsNavigator* p_navigator) // name guessed
{
    MEIFFWriteChunk physics(p_writer, g_idPHYS, true);
    MEIFFWriteChunk dim(p_writer, g_idDIM, false);
    WriteIffFloat(p_writer, p_navigator->m_size.m_x);
    WriteIffFloat(p_writer, p_navigator->m_size.m_y);
    WriteIffFloat(p_writer, p_navigator->m_size.m_z);
    dim.End();
    MEIFFWriteChunk mass(p_writer, g_idMASS, false);
    WriteIffFloat(p_writer, p_navigator->GetMass());
    mass.End();
    MEIFFWriteChunk elasticity(p_writer, g_idELAS, false);
    WriteIffFloat(p_writer, p_navigator->GetElasticity());
    elasticity.End();
    MEIFFWriteChunk friction(p_writer, g_idFRIC, false);
    WriteIffFloat(p_writer, p_navigator->m_friction.m_x);
    WriteIffFloat(p_writer, p_navigator->m_friction.m_y);
    WriteIffFloat(p_writer, p_navigator->m_friction.m_z);
    WriteIffFloat(p_writer, p_navigator->m_friction2.m_x);
    WriteIffFloat(p_writer, p_navigator->m_friction2.m_y);
    WriteIffFloat(p_writer, p_navigator->m_friction2.m_z);
    friction.End();
    MEIFFWriteChunk damping(p_writer, g_idCDMP, false);
    WriteIffFloat(p_writer, p_navigator->m_slideDamping);
    WriteIffFloat(p_writer, p_navigator->m_spinDamping);
    damping.End();
    physics.End();
}

// The helpers below are inline, as is StopSpin, whose out-of-line copy
// follows the physics step in the exe: the step expands some of them and
// calls others, which fixes where VC6's inline budget runs out.
// The navigator's control. The physics step reads it through a getter each
// time: that adds to the inline call sites VC6 shares its budget over.
// name guessed
static inline MEControl* ControlOf(const MENavigator* p_navigator)
{
    return p_navigator->m_control;
}

// name guessed
#pragma inline_depth(0)
static inline float Length(const MEVector3& p_vector)
{
    return sqrt(p_vector.LengthSquared());
}

#pragma inline_depth()
// The vector scaled to length 1. name guessed
static inline MEVector3 Normalized(const MEVector3& p_vector)
{
    float scale = 1.0f / Length(p_vector); // name guessed
    return scale * p_vector;
}

// The fourth column, built through CThreeDwords' out-of-line constructor
// (0x00413490). name guessed
static inline CThreeDwords PositionOf(const METransform& p_matrix)
{
    return CThreeDwords(p_matrix.m_values[3], p_matrix.m_values[7], p_matrix.m_values[11]);
}

static inline const MEVector3& AsVector(const CThreeDwords& p_vector)
{
    return (const MEVector3&) p_vector;
}

// name guessed
static inline void ZeroVelocity(MEControl* p_control, const CThreeDwords& p_zero)
{
    p_control->m_velocity = AsVector(p_zero);
}

// Stops the body: no velocity, no turn, no time left over. The zero vector is
// built through CThreeDwords' out-of-line constructor (0x00404520). name guessed
static inline void Stop(MEPhysicsNavigator* p_navigator)
{
    ZeroVelocity(p_navigator->m_control, CThreeDwords());
#pragma inline_depth(0)
    p_navigator->StopSpin();
#pragma inline_depth()
    p_navigator->m_stepTime = 0.0f;
}

// name guessed
static inline bool IsTinyNormal(const MEVector3& p_vector)
{
    float lengthSquared = p_vector.m_x * p_vector.m_x + (p_vector.m_y * p_vector.m_y + p_vector.m_z * p_vector.m_z); // name guessed
    return MEExponent(lengthSquared) <= -15;
}

// Whether a vector is too short to have a direction. name guessed
static inline bool IsTiny(const MEVector3& p_vector)
{
    float lengthSquared = p_vector.LengthSquared(); // name guessed
    return MEExponent(lengthSquared) <= -15;
}

// The length of one physics step in seconds, in engine/mephysicsnavigator.cpp.
// name guessed
extern const float g_physicsStep;

// The longest time one frame may cover, in seconds. name guessed
// GLOBAL: GRACHTEN 0x004eeaf4
static const float c_maxStep = 0.5f;

// One frame of the body: it moves in steps of 0.02 seconds. Each step the
// control and the world add their forces (again while m_repeatForces is set),
// a body at rest falls asleep, and the body's sphere tree is tested against
// the world. A hit bounces the body; a body stuck for five seconds and more
// than 100 steps goes back to where it was last free. names guessed
// MEHit's layout, with the second vector built through the out-of-line
// CThreeDwords constructor (0x00404520), as this function's inline budget
// leaves it; the cameras' CCameraHit (game/camerautil.h) is the same. The
// MEHit* cast relies on both vector types being three floats. names guessed
struct CBodyHit { // SIZE 0x20
    CBodyHit() : m_point(0.0f, 0.0f, 0.0f), m_depth(0.0f), m_control(NULL) {}

    MEVector3 m_point;    // 0x00
    CThreeDwords m_normal; // 0x0c
    float m_depth;        // 0x18
    MEControl* m_control;   // 0x1c
};

DECOMP_SIZE_ASSERT(CBodyHit, 0x20)

// Keep the call to each child destructor in the inlined cleanup loop.
namespace std {
template <>
inline void vector<MESphereTree>::_Destroy(iterator p_first, iterator p_last)
{
    for (; p_first != p_last; ++p_first) {
#pragma inline_depth(0)
        p_first->~MESphereTree();
#pragma inline_depth()
    }
}
}

// FUNCTION: GRACHTEN 0x004936b0
void MEPhysicsNavigator::Update()
{
    METransform rotation = GetRotation(); // name guessed
    rotation.Transpose();
    m_worldInverseInertia = GetRotation() * m_inverseInertia * rotation;
    m_spin = m_worldInverseInertia.TransformPoint(m_angularMomentum);

    int frameTime = g_game->m_frameTime; // name guessed
    m_stepTime += frameTime * 0.001f;
    if (m_stepTime > c_maxStep) {
        m_stepTime = c_maxStep;
    }

    if (m_stepTime >= g_physicsStep) {
        MEVector3 noForce(0.0f, 0.0f, 0.0f); // name guessed
        MEVector3 noTorque(0.0f, 0.0f, 0.0f); // name guessed
        while (m_stepTime >= g_physicsStep) {
            m_stepTime -= g_physicsStep;
            do {
                m_repeatForces = false;
                m_force = noForce;
                m_torque = noTorque;
                ControlOf(this)->ApplyForces((undefined4) this);
                g_world->ApplyForces((undefined4) this);
            } while (m_repeatForces);

            if (m_canSleep && Length(m_force) * m_inverseMass < 0.5f &&
                ControlOf(this)->m_velocity.LengthSquared() < g_restSpeedSquared &&
                m_spin.LengthSquared() < g_restSpinSquared) {
                Stop(this);
                return;
            }

            // MECollisionTree and MESphereTree have one layout and may be one class.
            MESphereTree tree = m_control->m_sphereTree;
            tree.TransformTree(ControlOf(this)->m_matrix);
            bool inView = !m_onlyInView || tree.IsInside(g_3dAPI->m_worldClipPlanes); // name guessed
            CBodyHit body;               // name guessed
            MEHit& hit = (MEHit&) body; // name guessed
            bool collided = false; // name guessed
            if (inView) {
                collided = g_world->Collide((MECollisionTree*) &tree, &hit, ControlOf(this));
            }
            if (collided) {
                if ((float) (g_game->GetTime() - m_freeTime) > 5000.0f && (int) m_stuckSteps > 100) {
                    ControlOf(this)->m_matrix = m_freeMatrix;
                    // StopSpin expanded, with the zero vectors out of line.
                    ZeroVelocity(m_control, CThreeDwords());
                    *(CThreeDwords*) &m_angularMomentum = CThreeDwords();
                    *(CThreeDwords*) &m_spin = CThreeDwords();
                    m_stepTime = 0.0f;
                    unsigned int now = g_game->GetTime(); // name guessed
                    m_stuckSteps = 0;
                    m_freeTime = now;
                }
                else {
                    if (IsTinyNormal(hit.m_normal)) {
                        hit.m_normal = IsTiny(ControlOf(this)->m_velocity)
                            ? MEVector3(0.0f, 0.0f, 1.0f)
                            : -Normalized(ControlOf(this)->m_velocity);
                        MEVector3 position = ControlOf(this)->m_matrix.GetTranslation(); // name guessed
                        hit.m_point = position;
                        hit.m_depth = ControlOf(this)->m_velocity.Length() * g_physicsStep;
                    }
                    MEVector3 velocity(0.0f, 0.0f, 0.0f); // name guessed
                    if (Bounce(hit, velocity)) {
                        ControlOf(this)->m_matrix.SetPosition(
                            AsVector(PositionOf(ControlOf(this)->m_matrix)) + hit.m_normal * hit.m_depth
                        );
                        ControlOf(this)->OnHit(hit, velocity);
                        if (hit.m_control) {
                            MEControl* other = hit.m_control; // name guessed
                            hit.m_control = m_control;
                            other->OnHit(hit, velocity);
                        }
                    }
                    m_stuckSteps++;
                }
            }
            else {
                if (inView) {
                    m_freeMatrix = ControlOf(this)->m_matrix;
                }
                unsigned int now = g_game->GetTime(); // name guessed
                m_stuckSteps = 0;
                m_freeTime = now;
            }
            Step();
        }
    }
    // Keep the implicit MESphere copy out of line in the tree copy.
#pragma inline_depth(1)
}
#pragma inline_depth()

// The physics step (0x004936b0) expands it in one place, and the copy the
// other place calls follows that function.
// FUNCTION: GRACHTEN 0x00493df0
inline void MEPhysicsNavigator::StopSpin()
{
    m_angularMomentum = MEVector3(0.0f, 0.0f, 0.0f);
    m_spin = MEVector3(0.0f, 0.0f, 0.0f);
}
