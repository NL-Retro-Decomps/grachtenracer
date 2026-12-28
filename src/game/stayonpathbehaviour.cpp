/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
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

// The width is interpolated again at every point ahead.
static inline float PathWidth(const CPathPosition& p_point)
{
    return (1.0f - p_point.m_t) * p_point.m_from->m_width + p_point.m_t * p_point.m_to->m_width;
}

// FUNCTION: GRACHTEN 0x0045bd90
CStayOnPathBehaviour::CStayOnPathBehaviour(CController* p_controller, CPath* p_path) : CBehaviour(p_controller)
{
    m_path = p_path;
}

// Keeps the boat between the banks. When the boat is further from the
// middle of the route than the route is wide (less a margin that grows with
// the speed), it looks for a point ahead and in from the bank: up to ten
// tries, each nearer, until the line to it hits nothing. Then it steers
// towards that point, harder the further out the boat is, and turns hard
// when the point lies behind.
// FUNCTION: GRACHTEN 0x0045bdb0
void CStayOnPathBehaviour::Decide(CBehaviourResult& p_result)
{
    MEControl* control = m_controller->m_control;
    MENavigator* navigator = control->m_navigator;
    MEPhysicsNavigator* physics = dynamic_cast<MEPhysicsNavigator*>(navigator);
    const METransform& matrix = control->m_matrix;
    MEVector2 position = OnWater(Column(matrix, 3));
    MEVector2 forward = Reverse(AxisDirection(OnWater(Column(matrix, 2))));
    MEVector2 side = Reverse(AxisDirection(OnWater(Column(matrix, 0))));
    float speed = Along(OnWater(control->m_velocity), forward);

    CPathPosition here(-1);
    m_path->FindNearest(position, here);
    float width = PathWidth(here);
    float scaled = speed * 0.033333335f;
    float wanted = (scaled < 1.0f ? scaled : 1.0f) * 3.0f + 1.5f;
    float margin = wanted < width ? wanted : width;
    float outside = here.m_distance - (width - margin);
    float push = outside / margin;
    if (width < margin) {
        push *= 2.0f;
    }
    if (outside > 0.0) {
        int tries = 10;
        MEVector2 direction;
        do {
            CPathPosition ahead = here;
            // VC6 hoists the division but keeps the value on the x87
            // stack for both comparisons when it is a ClampValue argument.
            m_path->Advance((tries * 0.1f) * (ClampValue(speed / 20.0f, 0.5f, 1.0f) * 30.0f), ahead);

            MEVector2 legDirection = Unit(Leg(ahead));
            MEVector2 normal = Unit(MEVector2(-legDirection.m_y, legDirection.m_x));
            if (Cross(legDirection, normal) > 0.0f) {
                normal = -normal;
            }
            float room = max(0.0f, PathWidth(ahead) - margin);
            MEVector2 target = Offset(ahead.m_point, Shift(normal, room));
            MEVector2 toTarget;
            // Grouping both differences also schedules the hit setup below.
            toTarget.m_x = (target.m_x - position.m_x);
            toTarget.m_y = (target.m_y - position.m_y);
            direction = Unit(toTarget);
            MEVector2 unused = Unit(MEVector2(-direction.m_y, direction.m_x)); // computed but never used

            // The same hit layout and second vector constructor as in CFixedCamera.
            CCameraHit hit;
            MEVector3 end(target.m_x, 0.0f, target.m_y);
            MEVector3 start(position.m_x, 0.0f, position.m_y);
            if (!g_objectList.m_scenery->m_canalBounds->IntersectsLine(start, end, (MEHit*) &hit, NULL)) {
                break;
            }
        } while (--tries > 0);

        float angle = SpinAngle(physics->m_spin);
        float c = cos(angle);
        float s = sin(angle);
        MEVector2 turned(forward.m_y * s + forward.m_x * c, forward.m_y * c - forward.m_x * s);
        MEVector2 turnedSide(side.m_y * s + side.m_x * c, side.m_y * c - side.m_x * s);
        float across = (direction.m_x * turnedSide.m_x) + direction.m_y * turnedSide.m_y;
        if ((direction.m_x * turned.m_x) + direction.m_y * turned.m_y < 0.0f) {
            if (across > 0.0f) {
                p_result.m_right.m_value = 1.0f;
                p_result.m_right.m_weight = 1.0f;
            }
            else {
                p_result.m_left.m_value = 1.0f;
                p_result.m_left.m_weight = 1.0f;
            }
        }
        else if (across > 0.0f) {
            p_result.m_right.m_value = across * push * 3.0f;
            p_result.m_right.m_weight = push;
        }
        else {
            p_result.m_left.m_value = across * push * -3.0f;
            p_result.m_left.m_weight = push;
        }
        if (p_result.m_left.m_value < 0.0f) {
            p_result.m_left.m_value = 0.0f;
        }
        else if (p_result.m_left.m_value > 1.0f) {
            p_result.m_left.m_value = 1.0f;
        }
        if (p_result.m_right.m_value < 0.0f) {
            p_result.m_right.m_value = 0.0f;
        }
        else if (p_result.m_right.m_value > 1.0f) {
            p_result.m_right.m_value = 1.0f;
        }
    }
}
