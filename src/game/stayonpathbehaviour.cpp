#include "behaviour.h"

#include <math.h>

#include "aicontroller.h"
#include "objectlist.h"
#include "bridgebounds.h"
#include "camerautil.h"
#include "canalbounds.h"
#include "pathvectors.h"
#include "engine/mecontrol.h"
#include "engine/menavigator.h"

// name guessed
static inline float ClampValue(float p_value, float p_min, float p_max)
{
    if (p_value < p_min) {
        p_value = p_min;
    }
    else if (p_value > p_max) {
        p_value = p_max;
    }
    return p_value;
}

// The two-float constructor keeps the last store of the forward vector
// between the pushes and the constructor call for the side axis. Names guessed.
static inline MEVector2 Reverse(const MEVector2& p_axis)
{
    return MEVector2(-p_axis.m_x, -p_axis.m_y);
}

// The width is interpolated again at every point ahead. Names guessed.
static inline float PathWidth(const CPathPosition& p_point)
{
    return (1.0f - p_point.m_t) * p_point.m_from->m_width + p_point.m_t * p_point.m_to->m_width;
}

// Each column calls the three-float constructor at 0x00413490. Names guessed.
#pragma inline_depth(0)
static inline MEVector3 Column(const METransform& p_matrix, int p_column)
{
    return MEVector3(p_matrix.m_unk0x00[p_column], p_matrix.m_unk0x00[4 + p_column],
                     p_matrix.m_unk0x00[8 + p_column]);
}
#pragma inline_depth()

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
// FUNCTION: GRACHTEN 0x0045bdb0
void CStayOnPathBehaviour::VTable0x04(CBehaviourResult& p_result)
{
    MEControl* control = ((CController*) m_unk0x04)->m_control; // name guessed
    MENavigator* navigator = control->m_navigator; // name guessed
    MEPhysicsNavigator* physics = dynamic_cast<MEPhysicsNavigator*>(navigator); // name guessed
    const METransform& matrix = control->m_matrix; // name guessed
    MEVector2 position = OnWater(Column(matrix, 3)); // name guessed
    MEVector2 forward = Reverse(AxisDirection(OnWater(Column(matrix, 2)))); // name guessed
    MEVector2 side = Reverse(AxisDirection(OnWater(Column(matrix, 0)))); // name guessed
    float speed = Along(OnWater(control->m_unk0x94), forward); // name guessed

    CPathPosition here(-1); // name guessed
    ((CPath*) m_unk0x08)->FindNearest(position, here);
    float width = PathWidth(here); // name guessed
    float scaled = speed * 0.033333335f; // name guessed
    float wanted = (scaled < 1.0f ? scaled : 1.0f) * 3.0f + 1.5f; // name guessed
    float margin = wanted < width ? wanted : width; // name guessed
    float outside = here.m_distance - (width - margin); // name guessed
    float push = outside / margin; // name guessed
    if (width < margin) {
        push *= 2.0f;
    }
    if (outside > 0.0) {
        int tries = 10; // name guessed
        MEVector2 direction; // name guessed
        do {
            CPathPosition ahead = here; // name guessed
            // VC6 hoists the division but keeps the value on the x87
            // stack for both comparisons when it is a ClampValue argument.
            ((CPath*) m_unk0x08)->Advance((tries * 0.1f) * (ClampValue(speed / 20.0f, 0.5f, 1.0f) * 30.0f), ahead);

            MEVector2 legDirection = Unit(Leg(ahead)); // name guessed
            MEVector2 normal = Unit(MEVector2(-legDirection.m_y, legDirection.m_x)); // name guessed
            if (Cross(legDirection, normal) > 0.0f) {
                normal = -normal;
            }
            float room = max(0.0f, PathWidth(ahead) - margin); // name guessed
            MEVector2 target = Offset(ahead.m_point, Shift(normal, room)); // name guessed
            MEVector2 toTarget; // name guessed
            // Grouping both differences also schedules the hit setup below.
            toTarget.m_x = (target.m_x - position.m_x);
            toTarget.m_y = (target.m_y - position.m_y);
            direction = Unit(toTarget);
            MEVector2 unused = Unit(MEVector2(-direction.m_y, direction.m_x)); // name guessed, computed but never used

            // The same hit layout and second vector constructor as in CFixedCamera.
            CCameraHit hit; // name guessed
            MEVector3 end(target.m_x, 0.0f, target.m_y); // name guessed
            MEVector3 start(position.m_x, 0.0f, position.m_y); // name guessed
            if (!g_objectList.m_unk0x00->m_unk0x10->VTable0x2c(start, end, (MEHit*) &hit, NULL)) {
                break;
            }
        } while (--tries > 0);

        float angle = SpinAngle(physics->m_spin); // name guessed
        float c = cos(angle); // name guessed
        float s = sin(angle); // name guessed
        MEVector2 turned(forward.m_y * s + forward.m_x * c, forward.m_y * c - forward.m_x * s); // name guessed
        MEVector2 turnedSide(side.m_y * s + side.m_x * c, side.m_y * c - side.m_x * s); // name guessed
        float across = (direction.m_x * turnedSide.m_x) + direction.m_y * turnedSide.m_y; // name guessed
        if ((direction.m_x * turned.m_x) + direction.m_y * turned.m_y < 0.0f) {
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
