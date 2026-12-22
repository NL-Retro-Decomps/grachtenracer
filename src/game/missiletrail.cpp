#include "missiletrail.h"

#include "game.h"
#include "engine/memath.h"
#include "engine/mevertexbuffer.h"
#include "engine/mevertexindexbuffer.h"
#include "engine/mematerial.h"
#include "engine/methreedwords.h"

DECOMP_SIZE_ASSERT(CMissileTrail, 0x118)

// The texture of the trail. The reference MELoadTexture returns goes away at
// once, so only the texture cache keeps it. name guessed
//
// It comes before the constructor, which inlines it (/Ob2): only then does the
// constructor both read the texture through the pointer MELoadTexture returns
// (mov edi, [eax]) and clear the copy it releases. A temporary in the
// constructor gives the first, a named local the second.
// FUNCTION: GRACHTEN 0x0044bf90
MEReferencable* LoadMissileTrailTexture() // name guessed
{
    MEMaterial material; // name guessed
    material.m_unk0x20 = "missile_trail.bmp";
    material.m_unk0x28 = 2;
    material.m_unk0x3a = false;
    material.m_unk0x44 = 0;
    material.m_unk0x40 = true;
    return MELoadTexture(material);
}

// FUNCTION: GRACHTEN 0x0044bd50
CMissileTrail::CMissileTrail() :
    m_unk0xe0(100), m_unk0xe4(1000), m_unk0xe8(0), m_unk0xec(0.2f), m_unk0xf0(2.0f), m_unk0xf4(0), m_unk0xf8(0x7f),
    m_unk0xfc(0), m_unk0x100(false), m_unk0x104(300), m_unk0x10c(0.05f), m_unk0x110(10.0f), m_unk0x114(1.0f)
{
    m_unk0xb0.m_unk0x04 = (MEModelPartUnk0x10*) LoadMissileTrailTexture();
}

// The compiler writes this one; it frees the buffer at 0xa4 and destroys
// the face. name guessed
// FUNCTION: GRACHTEN 0x0044bf10
CMissileTrail::~CMissileTrail()
{
}

// Adds the missile's position as the newest point, then thins the trail out:
// the middle one of three points goes when the outer two are closer than
// m_unk0x114, or when they are within m_unk0x110 and the middle one lies
// within m_unk0x10c of the line between them. names guessed
// FUNCTION: GRACHTEN 0x0044c040
void CMissileTrail::FUN_0044c040(const MEVector3& p_position)
{
    CMissileTrailPoint point; // name guessed
    point.m_position = p_position;
    point.m_time = g_game->m_time;
    point.m_unk0x10 = g_game->m_time;
    m_points.push_back(point);

    for (int i = 0; i < (int) m_points.size() - 2; i += 2) {
        MEVector3 span; // name guessed
        span = m_points[i + 2].m_position - m_points[i].m_position;
        float lengthSquared = span.LengthSquared(); // name guessed
        if (lengthSquared <= m_unk0x110 * m_unk0x110) {
            if (lengthSquared < m_unk0x114 * m_unk0x114) {
                m_points.erase(m_points.begin() + i + 1);
                i--;
            }
            else {
                float t = MEProjectOnSegment(m_points[i].m_position, m_points[i + 2].m_position, m_points[i + 1].m_position); // name guessed
#pragma inline_depth(0) // the exe calls the vector's constructor here
                MEVector3 offset(span.m_x * t, span.m_y * t, span.m_z * t); // name guessed
#pragma inline_depth()
                MEVector3 closest = m_points[i].m_position + offset; // name guessed
                if ((m_points[i + 1].m_position - closest).Length() < m_unk0x10c) {
                    m_points.erase(m_points.begin() + i + 1);
                    i--;
                }
            }
        }
    }
}

// Sets the active flag and notes the time it started; the missile control
// calls it when the trail begins. name guessed
// FUNCTION: GRACHTEN 0x0044c2c0
void CMissileTrail::Start()
{
    m_unk0x100 = true;
    m_unk0x108 = g_game->m_time;
}

// The trail's bounding sphere. The exe copies the centre with CThreeDwords'
// out-of-line copy constructor (0x00419e20). names guessed
struct CTrailSphere {
    CTrailSphere(const CThreeDwords& p_center, float p_radius) : m_center(p_center), m_radius(p_radius) {}

    CThreeDwords m_center; // 0x00
    float m_radius;        // 0x0c
};

// Draws the trail as a ribbon: two vertices per point, pushed apart at right
// angles to the trail and to the line to the camera. Points older than
// m_unk0xe0 + m_unk0xe4 milliseconds go first, the rest drift with
// m_unk0x94, and the ribbon narrows and fades with age; once Start has run,
// it also shrinks over m_unk0x104 milliseconds and the trail removes itself
// at the end. names guessed
// 60%: the exe keeps the centre and the radius in memory (its sphere copies
// the centre through the out-of-line 0x00419e20) and allocates registers and
// x87 operands differently through the vertex loop; its erase calls a
// _Destroy that the linker folded under another vector's name.
// Still different: the exe keeps the start of m_points in a register for the
// first reads of the vertex loop, and pops the ribbon length once after both
// branches. Which reads go through `point' decides most of the registers.
// FUNCTION: GRACHTEN 0x0044c2e0
void CMissileTrail::VTable0x0c()
{
    int now = g_game->m_time; // name guessed
    if (m_unk0x100 && now - m_unk0x108 > m_unk0x104) {
        VTable0x04();
        return;
    }

    int i; // name guessed
    for (i = m_points.size() - 1; i >= 0; i--) {
        if (now - m_points[i].m_time > m_unk0xe0 + m_unk0xe4) {
            m_points.erase(m_points.begin(), m_points.begin() + i);
            break;
        }
    }
    if (m_points.size() < 2) {
        if (m_unk0x100) {
            VTable0x04();
        }
        return;
    }

#pragma inline_depth(0)
    float drift = m_unk0x94.LengthSquared(); // name guessed
#pragma inline_depth()
    if (MEExponent(drift) > -15) {
        for (unsigned int j = 0; j < m_points.size(); j++) { // name guessed
            float seconds = (now - m_points[j].m_unk0x10) * 0.001f; // name guessed
            m_points[j].m_position += m_unk0x94 * seconds;
            m_points[j].m_unk0x10 = now;
        }
    }

    {
        MEVector3 center(0.0f, 0.0f, 0.0f); // name guessed
        unsigned int k; // name guessed
        for (k = 0; k < m_points.size(); k++) {
            center += m_points[k].m_position;
        }
        float radius = 0.0f; // name guessed
        for (k = 0; k < m_points.size(); k++) {
            float distance = (center - m_points[k].m_position).LengthSquared(); // name guessed
            if (distance > radius) {
                radius = distance;
            }
        }
        CTrailSphere sphere((const CThreeDwords&) center, sqrt(radius)); // name guessed
        if (!((MESphere&) sphere).IsInside(g_unk0x522e6c->m_unk0x18c)) {
            return;
        }
    }

    g_unk0x522e6c->FUN_00479850();
    g_unk0x522e6c->VTable0x18(METransform());
    g_unk0x522e6c->FUN_0047a9d0(&m_unk0xb0, m_points.size() * 2, (m_points.size() - 1) * 6, false);
    for (unsigned int n = 0; n < m_points.size(); n++) { // name guessed
        CMissileTrailPoint& point = m_points[n]; // name guessed
        int age = now - m_points[n].m_time; // name guessed
        if (age > m_unk0xe0 + m_unk0xe4) {
            age = m_unk0xe0 + m_unk0xe4;
        }
        MEVector3 side; // name guessed
        BYTE shade;     // name guessed
        if (n != m_points.size() - 1) {
            MEVector3 eye = g_unk0x522e6c->m_unk0x300.GetTranslation(); // name guessed
            MEVector3 toEye = eye - m_points[n].m_position; // name guessed
            MEVector3 along = m_points[n + 1].m_position - point.m_position;     // name guessed
            side = toEye.Cross(along);
            double length = sqrt(side.LengthSquared()); // name guessed
            if (MEExponent(length) > -15) {
                float width; // name guessed
                if (age < m_unk0xe0) {
                    width = (m_unk0xec - m_unk0xe8) * age / m_unk0xe0 + m_unk0xe8;
                }
                else {
                    width = (m_unk0xf0 - m_unk0xec) * (age - m_unk0xe0) / m_unk0xe4 + m_unk0xec;
                }
                if (m_unk0x100) {
                    width *= 1.0f - (float) (now - m_unk0x108) / m_unk0x104;
                }
                side.Scale(width / length);
            }
            if (age < m_unk0xe0) {
                shade = (m_unk0xf8 - m_unk0xf4) * age / m_unk0xe0 + m_unk0xf4;
            }
            else {
                shade = (m_unk0xfc - m_unk0xf8) * (age - m_unk0xe0) / m_unk0xe4 + m_unk0xf8;
            }
        }
        else {
            side = MEVector3(0.0f, 0.0f, 0.0f);
            shade = 0;
        }
        int first = n * 2; // name guessed
        m_unk0xb0.m_vertices->m_vertices[m_unk0xb0.m_vertexStart + first].m_position = m_points[n].m_position + side;
        m_unk0xb0.m_vertices->m_vertices[m_unk0xb0.m_vertexStart + first].m_color = MEColor(shade, shade, shade);
        *(MEVector2*) m_unk0xb0.m_vertices->m_vertices[m_unk0xb0.m_vertexStart + first].m_texCoord = MEVector2(0.0f, 0.0f);
        m_unk0xb0.m_vertices->m_vertices[m_unk0xb0.m_vertexStart + first + 1].m_position = m_points[n].m_position - side;
        m_unk0xb0.m_vertices->m_vertices[m_unk0xb0.m_vertexStart + first + 1].m_color = MEColor(shade, shade, shade);
        *(MEVector2*) m_unk0xb0.m_vertices->m_vertices[m_unk0xb0.m_vertexStart + first + 1].m_texCoord = MEVector2(0.0f, 1.0f);
    }
    for (unsigned int m = 0; m < m_points.size() - 1; m++) { // name guessed
        m_unk0xb0.m_indices->m_indices[m * 6 + m_unk0xb0.m_start] = m * 2;
        m_unk0xb0.m_indices->m_indices[m * 6 + m_unk0xb0.m_start + 1] = m * 2 + 1;
        m_unk0xb0.m_indices->m_indices[m * 6 + m_unk0xb0.m_start + 2] = m * 2 + 3;
        m_unk0xb0.m_indices->m_indices[m * 6 + m_unk0xb0.m_start + 3] = m * 2;
        m_unk0xb0.m_indices->m_indices[m * 6 + m_unk0xb0.m_start + 4] = m * 2 + 3;
        m_unk0xb0.m_indices->m_indices[m * 6 + m_unk0xb0.m_start + 5] = m * 2 + 2;
    }
    g_unk0x522e6c->DrawFaceOnce(&m_unk0xb0);
    g_unk0x522e6c->FUN_00479870();
}

// The same number as MEParticleSystem::VTable0x1c; the linker folds the two
// into one copy. Name guessed.
static const float g_missileTrailUnk0x1c = -10996.0f; // name guessed

float CMissileTrail::VTable0x1c()
{
    return g_missileTrailUnk0x1c;
}

// FUN_0044c040 adds the points with an inlined push_back that calls the
// vector's insert out of line; this unused function keeps it and its helpers
// in the build until that function is decompiled. name guessed
#pragma inline_depth(0)
void FUN_trail_points_holder(CMissileTrail* p_trail, const CMissileTrailPoint& p_point) // name guessed
{
    p_trail->m_points.insert(p_trail->m_points.end(), p_point);
}
#pragma inline_depth()
