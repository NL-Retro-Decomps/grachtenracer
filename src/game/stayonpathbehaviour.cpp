#include "behaviour.h"

#include <math.h>

#include "aicontroller.h"
#include "objectlist.h"
#include "bridgebounds.h"
#include "canalbounds.h"
#include "engine/mecontrol.h"
#include "engine/menavigator.h"
#include "engine/methreedwords.h"

// name guessed
static inline float ClampValue(float p_value, float p_min, float p_max)
{
    return p_value < p_min ? p_min : p_value > p_max ? p_max : p_value;
}

// FUNCTION: GRACHTEN 0x0045bd90
CStayOnPathBehaviour::CStayOnPathBehaviour(undefined4 p_unk, undefined4 p_unk2) : CBehaviour(p_unk)
{
    m_unk0x08 = p_unk2;
}

// Keeps the boat between the banks. When the boat is further from the
// middle of the route than the route is wide (less a margin that grows with
// the speed), it looks for a point ahead and in from the bank: up to ten
// tries, each nearer, until the line to it hits nothing. Then it steers
// towards that point, harder the further out the boat is, and turns hard
// when the point lies behind. names guessed
// 55.1%. Still different: MEHit's second vector (0x00404520, as in
// CFixedCamera::VTable0x44), the clamp of the look-ahead speed (the exe
// keeps the value on the FPU stack and tests it with fcom), and the frame
// (0xf0 in the exe, which shares one slot among the CThreeDwords).
// FUNCTION: GRACHTEN 0x0045bdb0
void CStayOnPathBehaviour::VTable0x04(CBehaviourResult& p_result)
{
    MEControl* control = ((CController*) m_unk0x04)->m_control; // name guessed
    MEPhysicsNavigator* physics = dynamic_cast<MEPhysicsNavigator*>(control->m_navigator); // name guessed
    // The exe builds the three vectors through CThreeDwords' out-of-line
    // constructor and keeps x and z.
    CThreeDwords position3(control->m_matrix.m_unk0x00[3], control->m_matrix.m_unk0x00[7], control->m_matrix.m_unk0x00[11]); // name guessed
    MEVector2 position(position3.m_unk0x00, position3.m_unk0x08); // name guessed
    CThreeDwords axis3(control->m_matrix.m_unk0x00[2], control->m_matrix.m_unk0x00[6], control->m_matrix.m_unk0x00[10]); // name guessed
    MEVector2 axis(axis3.m_unk0x00, axis3.m_unk0x08); // name guessed
    float length = sqrt(axis.LengthSquared()); // name guessed
    MEVector2 forward = -(axis / length); // name guessed
    CThreeDwords side3(control->m_matrix.m_unk0x00[0], control->m_matrix.m_unk0x00[4], control->m_matrix.m_unk0x00[8]); // name guessed
    axis = MEVector2(side3.m_unk0x00, side3.m_unk0x08);
    length = sqrt(axis.LengthSquared());
    MEVector2 side = -(axis / length); // name guessed
    float speed = MEVector2(control->m_unk0x94.m_x, control->m_unk0x94.m_z).Dot(forward); // name guessed

    CPathPosition here; // name guessed
    ((CPath*) m_unk0x08)->FindNearest(position, here);
    float width = (1.0f - here.m_t) * here.m_from->m_width + here.m_t * here.m_to->m_width; // name guessed
    float scaled = speed * 0.033333335f; // name guessed
    float wanted = (scaled < 1.0f ? scaled : 1.0f) * 3.0f + 1.5f; // name guessed
    float margin = wanted < width ? wanted : width; // name guessed
    float outside = here.m_distance - (width - margin); // name guessed
    float push = outside / margin; // name guessed
    if (width < margin) {
        push *= 2.0f;
    }
    if (outside > 0.0) {
        float lookSpeed = speed * 0.05f; // name guessed
        int tries = 10; // name guessed
        MEVector2 direction; // name guessed
        do {
            CPathPosition ahead = here; // name guessed
            ((CPath*) m_unk0x08)->Advance(tries * 0.1f * (ClampValue(lookSpeed, 0.5f, 1.0f) * 30.0f), ahead);

            MEVector2 leg(ahead.m_to->m_position.m_x - ahead.m_from->m_position.m_x, ahead.m_to->m_position.m_y - ahead.m_from->m_position.m_y); // name guessed
            float inverse = 1.0f / (float) sqrt(leg.LengthSquared()); // name guessed
            MEVector2 legDirection = leg * inverse; // name guessed
            MEVector2 across(-legDirection.m_y, legDirection.m_x); // name guessed
            inverse = 1.0f / (float) sqrt(across.LengthSquared());
            MEVector2 normal = across * inverse; // name guessed
            if (normal.m_y * legDirection.m_x - legDirection.m_y * normal.m_x > 0.0f) {
                normal = -normal;
            }
            float room = max(0.0f, (1.0f - ahead.m_t) * ahead.m_from->m_width + ahead.m_t * ahead.m_to->m_width - margin); // name guessed
            MEVector2 offset(normal.m_x * room, normal.m_y * room); // name guessed
            MEVector2 target(offset.m_x + ahead.m_point.m_x, ahead.m_point.m_y + offset.m_y); // name guessed
            MEVector2 toTarget(target.m_x - position.m_x, target.m_y - position.m_y); // name guessed
            inverse = 1.0f / (float) sqrt(toTarget.LengthSquared());
            direction = toTarget * inverse;
            MEVector2 perpendicular(-direction.m_y, direction.m_x); // name guessed
            inverse = 1.0f / (float) sqrt(perpendicular.LengthSquared());
            MEVector2 unused = perpendicular * inverse; // name guessed: worked out and never used

            MEHit hit; // name guessed
            MEVector3 end(target.m_x, 0.0f, target.m_y); // name guessed
            MEVector3 start(position.m_x, 0.0f, position.m_y); // name guessed
            if (!g_objectList.m_unk0x00->m_unk0x10->VTable0x2c(start, end, &hit, NULL)) {
                break;
            }
        } while (--tries > 0);

        CThreeDwords spin((const CThreeDwords&) physics->m_spin); // name guessed
        float angle = spin.m_unk0x04 * 0.3f; // name guessed
        float c = cos(angle); // name guessed
        float s = sin(angle); // name guessed
        MEVector2 turned(forward.m_y * s + forward.m_x * c, forward.m_y * c - forward.m_x * s); // name guessed
        MEVector2 turnedSide(side.m_y * s + side.m_x * c, side.m_y * c - side.m_x * s); // name guessed
        float across = direction.m_x * turnedSide.m_x + direction.m_y * turnedSide.m_y; // name guessed
        if (direction.m_x * turned.m_x + direction.m_y * turned.m_y < 0.0f) {
            if (across > 0.0f) {
                p_result.m_unk0x18.m_value = 1.0f;
                p_result.m_unk0x18.m_weight = 1.0f;
            }
            else {
                p_result.m_unk0x10.m_value = 1.0f;
                p_result.m_unk0x10.m_weight = 1.0f;
            }
        }
        else if (across > 0.0f) {
            p_result.m_unk0x18.m_value = across * push * 3.0f;
            p_result.m_unk0x18.m_weight = push;
        }
        else {
            p_result.m_unk0x10.m_value = across * push * -3.0f;
            p_result.m_unk0x10.m_weight = push;
        }
        if (p_result.m_unk0x10.m_value < 0.0f) {
            p_result.m_unk0x10.m_value = 0.0f;
        }
        else if (p_result.m_unk0x10.m_value > 1.0f) {
            p_result.m_unk0x10.m_value = 1.0f;
        }
        if (p_result.m_unk0x18.m_value < 0.0f) {
            p_result.m_unk0x18.m_value = 0.0f;
        }
        else if (p_result.m_unk0x18.m_value > 1.0f) {
            p_result.m_unk0x18.m_value = 1.0f;
        }
    }
}
