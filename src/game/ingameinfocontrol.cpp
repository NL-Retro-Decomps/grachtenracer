#include "ingameinfocontrol.h"
#include "boatcontrol.h"
#include "level.h"
#include "waterarea.h"
#include "menu.h"
#include "sound.h"
#include "game.h"

#include <math.h>
#include <string.h>

extern MEColor g_colorYellow; // name guessed, defined in engine/mecolor.cpp
extern char g_unk0x520028[]; // an empty text, from game/module.cpp
void __fastcall KeepProjection(ME3DAPI* p_api); // 0x00479030, in engine/me3dapi.cpp
#include "hudstyle.h"
#include "engine/memath.h"
#include "engine/mematerial.h"
#include "engine/meutil.h"
#include "grachtenapp.h" // theApp
#include "engine/mevertexbuffer.h"
#include "engine/mevertexindexbuffer.h"
#include "objectlist.h"
#include "unknowns.h" // CRefHolder::AddRefHolder (0x00403f20)

DECOMP_SIZE_ASSERT(CInGameInfoControl, 0x1fc)

// Bounds of the level in the map's X/Z plane. names guessed
// GLOBAL: GRACHTEN 0x005217b0
static MESize2 g_mapMin = MESize2(-1500.0f, -1500.0f);

// GLOBAL: GRACHTEN 0x005217a8
static MESize2 g_mapMax = MESize2(1500.0f, 1500.0f);

// GLOBAL: GRACHTEN 0x00521788
static MESize2 g_unk0x521788[4] = {
    MESize2(0.0078125f, 0.4453125f),
    MESize2(0.99609375f, 0.4453125f),
    MESize2(0.99609375f, 0.9921875f),
    MESize2(0.0078125f, 0.9921875f),
};

// GLOBAL: GRACHTEN 0x00521780
static MESize2 g_unk0x521780 = MESize2(g_unk0x521788[2].m_x - g_unk0x521788[0].m_x, g_unk0x521788[2].m_y - g_unk0x521788[0].m_y);

// GLOBAL: GRACHTEN 0x00521768
static MESize2 g_unk0x521768[3] = {
    MESize2(0.6386719f, 0.19726562f),
    MESize2(0.5800781f, 0.41210938f),
    MESize2(0.5214844f, 0.19726562f),
};

// GLOBAL: GRACHTEN 0x00521748
static MESize2 g_unk0x521748[4] = {
    MESize2(0.6582031f, 0.20117188f),
    MESize2(0.7636719f, 0.20117188f),
    MESize2(0.7636719f, 0.30664062f),
    MESize2(0.6582031f, 0.30664062f),
};

// GLOBAL: GRACHTEN 0x00521728
static MESize2 g_unk0x521728[4] = {
    MESize2(0.77734375f, 0.25f),
    MESize2(0.8046875f, 0.25f),
    MESize2(0.8046875f, 0.40625f),
    MESize2(0.77734375f, 0.40625f),
};

// GLOBAL: GRACHTEN 0x00521708
static MESize2 g_unk0x521708[4] = {
    MESize2(0.00390625f, 0.00390625f),
    MESize2(0.171875f, 0.00390625f),
    MESize2(0.171875f, 0.171875f),
    MESize2(0.00390625f, 0.171875f),
};

// First digit, also used for the pickup count. The two loops in
// UpdateCountdown index from one element before this array, the last
// corner of g_mapFrameUV in the original. name guessed
// GLOBAL: GRACHTEN 0x005216e8
static MESize2 g_countdownUV[4] = {
    MESize2(0.0f, 0.19921875f),
    MESize2(0.08203125f, 0.19921875f),
    MESize2(0.08203125f, 0.29296875f),
    MESize2(0.0f, 0.29296875f),
};

// The texture coordinates of a 4 x 4 grid, in 256ths: the corners and edges
// of a frame. The last row divides where the others multiply. name guessed
// GLOBAL: GRACHTEN 0x00521668
static MEVector2 g_mapFrameUV[16] = {
    MEVector2(208.0f, 50.0f) * 0.00390625f,
    MEVector2(223.0f, 50.0f) * 0.00390625f,
    MEVector2(239.0f, 50.0f) * 0.00390625f,
    MEVector2(255.0f, 50.0f) * 0.00390625f,
    MEVector2(208.0f, 65.0f) * 0.00390625f,
    MEVector2(223.0f, 65.0f) * 0.00390625f,
    MEVector2(239.0f, 65.0f) * 0.00390625f,
    MEVector2(255.0f, 65.0f) * 0.00390625f,
    MEVector2(208.0f, 81.0f) * 0.00390625f,
    MEVector2(223.0f, 81.0f) * 0.00390625f,
    MEVector2(239.0f, 81.0f) * 0.00390625f,
    MEVector2(255.0f, 81.0f) * 0.00390625f,
    MEVector2(208.0f, 97.0f) / 256.0f,
    MEVector2(223.0f, 97.0f) / 256.0f,
    MEVector2(239.0f, 97.0f) / 256.0f,
    MEVector2(255.0f, 97.0f) / 256.0f
};

// GLOBAL: GRACHTEN 0x00521660
static MESize2 g_unk0x521660 = MESize2(0.17578125f, 0.0f);

// GLOBAL: GRACHTEN 0x00521658
static MESize2 g_unk0x521658 = MESize2(0.08203125f, 0.0f);

// GLOBAL: GRACHTEN 0x00521650
static MESize2 g_unk0x521650 = MESize2(0.33984375f, 0.71875f);

// GLOBAL: GRACHTEN 0x00521648
static MESize2 g_unk0x521648 = MESize2(0.03125f, 0.16015625f);

// GLOBAL: GRACHTEN 0x00521640
static MESize2 g_unk0x521640 = MESize2(0.0f, 0.056640625f);

// GLOBAL: GRACHTEN 0x00521638
static MESize2 g_unk0x521638 = MESize2(0.16015625f, 0.1640625f);

// GLOBAL: GRACHTEN 0x00521630
static MESize2 g_unk0x521630 = MESize2(0.7753906f, 0.8046875f);

// GLOBAL: GRACHTEN 0x00521628
static MESize2 g_unk0x521628 = MESize2(0.0390625f, 0.046875f);

// GLOBAL: GRACHTEN 0x00521620
static MESize2 g_unk0x521620 = MESize2(0.046875f, 0.046875f);

// GLOBAL: GRACHTEN 0x00521618
static MESize2 g_unk0x521618 = g_unk0x521630 + g_unk0x521638 * 0.2f;

// GLOBAL: GRACHTEN 0x00521610
static MESize2 g_unk0x521610 = MESize2(g_unk0x521638.m_x * 0.2f, g_unk0x521638.m_y * 0.2f);

// GLOBAL: GRACHTEN 0x00521608
static MESize2 g_unk0x521608 = MESize2(0.075f, 0.075f);

// GLOBAL: GRACHTEN 0x00521604
static float g_unk0x521604 = MEDegToRad(-135.0f);

// GLOBAL: GRACHTEN 0x00521600
static float g_unk0x521600 = MEDegToRad(135.0f);

// GLOBAL: GRACHTEN 0x005215f8
static MESize2 g_unk0x5215f8 = MESize2(0.546875f, 0.46289062f);

// GLOBAL: GRACHTEN 0x005215f0
static MESize2 g_unk0x5215f0 = MESize2(0.62109375f, 0.55859375f);

// GLOBAL: GRACHTEN 0x005215e8
static MESize2 g_unk0x5215e8 = MESize2(0.22265625f, 0.05859375f);

// GLOBAL: GRACHTEN 0x005215e0
static MESize2 g_unk0x5215e0 = MESize2(0.0f, 0.1171875f);

// The top and bottom colours of the countdown number, red and yellow.
// names guessed
// GLOBAL: GRACHTEN 0x005215d8
static MEColor g_unk0x5215d8[2] = { MEColor(0xff, 0x00, 0x00), MEColor(0xff, 0xff, 0x00) };

// Points p_ref at p_object like MERefPtr's assignment, but drops the old
// object through the out-of-line MEReferencable::ReleaseCount. The
// constructor's temporaries live until it is done. name guessed
template <class T>
inline void SetRefCounted(MERefPtr<T>& p_ref, T* p_object)
{
    if (p_ref.m_ptr != p_object) {
        if (p_ref.m_ptr) {
            p_ref.m_ptr->ReleaseCount();
            p_ref.m_ptr = NULL;
        }
        p_ref.m_ptr = p_object;
        if (p_object) {
            p_object->AddRef();
        }
    }
}

extern const float g_initialCountdown; // name guessed, defined in ingameinfocontrol_setupinfo3.cpp

// The display's faces and texts, and the pointer model, whose materials get
// no light and (names guessed) neither of the flags at 0x39 and 0x3a.
// FUNCTION: GRACHTEN 0x00443c40
CInGameInfoControl::CInGameInfoControl()
    : m_unk0xa0(NULL), m_waypoint(0.0f, 0.0f), m_unk0x190(false), m_unk0x194(0), m_unk0x198(false),
      m_unk0x199(theApp.FUN_00405cc0()->m_unk0x0d), m_unk0x19c(0), m_unk0x1a0(0), m_unk0x1a4(false),
      m_unk0x1a8(0.0f), m_unk0x1ac(0), m_unk0x1b0(0), m_unk0x1b4(-1), m_unk0x1b8(g_initialCountdown), m_unk0x1bc(1),
      m_unk0x1c0(-1), m_unk0x1c4(1.0f), m_unk0x1c8(0), m_unk0x1cc(0)
{
    SetUpMap();
    SetUpInfo();
    SetUpInfo3();
    SetUpInfo2();
    SetUpTexts();

    SetRefCounted(m_unk0x174, (MEReferencable*) new MEModel("Media\\InGameInfo\\way_pointer.meo"));
    MEModel* model = (MEModel*) m_unk0x174.m_ptr; // name guessed
    model->Transform(METransform(0.5f, 0.75f, 0.75f));
    for (int i = 0; i < ((MEModel*) m_unk0x174.m_ptr)->GetPartCount(); i++) {
        ((MEMaterial*) ((MEModel*) m_unk0x174.m_ptr)->GetPart(i)->m_face.m_unk0x04.m_ptr)->m_unk0x1c = false;
        ((MEMaterial*) ((MEModel*) m_unk0x174.m_ptr)->GetPart(i)->m_face.m_unk0x04.m_ptr)->m_unk0x39 = false;
        ((MEMaterial*) ((MEModel*) m_unk0x174.m_ptr)->GetPart(i)->m_face.m_unk0x04.m_ptr)->m_unk0x3a = false;
    }
}

// FUNCTION: GRACHTEN 0x00443f10
CString CInGameInfoControl::GetName()
{
    return "InGameInfoControl";
}

// FUNCTION: GRACHTEN 0x00443f60
CInGameInfoControl::~CInGameInfoControl()
{
}

// FUNCTION: GRACHTEN 0x00444090
void CInGameInfoControl::SetTarget(MEControl* p_target) // name guessed
{
    m_unk0xa0 = p_target;
    m_unk0xa4 = dynamic_cast<CBoatControl*>(p_target);
    m_unk0x1b4 = -1;
}

// Updates HUD animations, waypoint smoothing, arrow scale, lap/position
// texts and the current canal sector name. names guessed
// FUNCTION: GRACHTEN 0x004440d0
void CInGameInfoControl::VTable0x08()
{
    float dt = g_game->m_frameTime * 0.001f; // name guessed
    if (m_unk0x1b8 < g_initialCountdown) {
        m_unk0x1b8 += dt;
    }
    if (m_unk0x190) {
        m_unk0x194 = min(1.0f, m_unk0x194 + dt * 2.0f);
    }
    else {
        m_unk0x194 = max(0.0f, m_unk0x194 - dt * 2.0f);
    }

    CObjectEntry* entry = m_unk0xa4 ? g_objectList.FindEntry((unsigned long) m_unk0xa4) : NULL; // name guessed
    if (entry && (int) entry->m_unk0x0c[4] >= 0 && (unsigned int) entry->m_unk0x0c[4] < g_objectList.m_unk0x04->m_waypoints.size()) {
        float t = min(1.0f, dt * 5.0f); // name guessed
        const MEVector2& target = g_objectList.m_unk0x04->m_waypoints[entry->m_unk0x0c[4]]->m_position; // name guessed
        MESize2 diff(target.m_x - m_waypoint.m_x, target.m_y - m_waypoint.m_y); // name guessed
        m_waypoint.m_x += diff.m_x * t;
        m_waypoint.m_y += diff.m_y * t;
    }
    else {
        m_waypoint = MESize2(0.0f, 0.0f);
    }

    if (entry && g_objectList.m_unk0x04->m_waypoints.size() >= 2 && m_unk0x190) {
        if (m_unk0x1c0 != (int) entry->m_unk0x0c[4]) {
            m_unk0x1c4 = 0.25f;
            m_unk0x1c0 = (int) entry->m_unk0x0c[4];
        }
        m_unk0x1c4 = min(1.0f, m_unk0x1c4 + dt * 0.75f);
    }
    else {
        m_unk0x1c0 = -1;
        m_unk0x1c4 = 0.0f;
    }

    if (m_unk0xa4 && m_unk0xa4->m_unk0xd0) {
        m_unk0x1a0 = min(1.5707964f, m_unk0x1a0 + dt * 5.0f);
    }
    else {
        m_unk0x1a0 = max(0.0f, m_unk0x1a0 - dt * 5.0f);
    }

    if (entry && g_objectList.m_unk0x04->m_waypoints.size() != 0) {
        CString text; // name guessed
        if (m_unk0x1a8 > 0.0f) {
            m_unk0x1a8 -= dt;
            ((METextControl*) ((CMenuControlHolder&) m_unk0x168).Get())->SetText(FormatTime(*(float*) &entry->m_unk0x0c[2]));
            if (*(float*) &entry->m_unk0x0c[2] == *(float*) &entry->m_unk0x0c[3] && (((int) (m_unk0x1a8 * 4.0f)) & 1) == 0) {
                MEColor flashColor = m_unk0x1a4 ? g_colorWhite : g_colorRed; // name guessed
                ((METextControl*) m_unk0x168.m_ptr)->SetColors(flashColor, flashColor);
            }
            else {
                ((METextControl*) m_unk0x168.m_ptr)->SetColors(g_colorBlack, g_colorBlack);
            }
            text.Format("%s: %d/%d", g_stringTable.GetString(10010), (int) entry->m_unk0x0c[0] + 1, g_objectList.m_unk0x04->m_unk0x04);
            ((METextControl*) ((CMenuControlHolder&) m_unk0x16c).Get())->SetText(text);
        }
        else {
            ((METextControl*) m_unk0x168.m_ptr)->SetColors(g_colorBlack, g_colorBlack);
            ((METextControl*) ((CMenuControlHolder&) m_unk0x168).Get())->SetText(FormatTime(*(float*) &entry->m_unk0x0c[6]));
            bool changed = false; // name guessed
            int place = g_objectList.IndexOfEntry(entry); // name guessed
            if (place != m_unk0x1b4) {
                m_unk0x1b4 = place;
                changed = true;
            }
            if (m_unk0x1ac <= 0.0f) {
                m_unk0x1b0++;
                if (m_unk0x1b0 > 1) {
                    m_unk0x1b0 = 0;
                }
                changed = true;
            }
            else {
                m_unk0x1ac -= dt;
            }
            if (changed) {
                switch (m_unk0x1b0) {
                case 0:
                    text.Format("%s: %d/%d", g_stringTable.GetString(10010), (int) entry->m_unk0x0c[0] + 1, g_objectList.m_unk0x04->m_unk0x04);
                    m_unk0x1ac = 1.0f;
                    break;
                case 1:
                    text.Format("%s: %d/%d", g_stringTable.GetString(10011), place + 1, g_objectList.GetEntryCount());
                    m_unk0x1ac = 3.0f;
                    break;
                }
                ((METextControl*) ((CMenuControlHolder&) m_unk0x16c).Get())->SetText(text);
            }
        }
    }

    if (m_unk0xa4 && m_unk0x170 && g_objectList.m_unk0x00 && g_objectList.m_unk0x00->m_unk0x08) {
        ((METextControl*) ((CMenuControlHolder&) m_unk0x170).Get())->SetText(
            ((CLevel*) ((CMenuControlHolder&) g_objectList.m_unk0x00->m_unk0x08).Get())->GetSectorName(
                ((MELightControl*) (MEControl*) m_unk0xa4)->VTable0x44()
            )
        );
    }
}

// Points p_ref at p_object the way this file's code does it: through the
// out-of-line MEReferencable::ReleaseCount and CRefHolder::AddRefHolder, as
// racemodule.cpp writes it out. name guessed
template <class T>
inline void SetRef(MERefPtr<T>& p_ref, T* p_object)
{
    if (p_ref.m_ptr != p_object) {
        if (p_ref.m_ptr) {
            p_ref.m_ptr->ReleaseCount();
            p_ref.m_ptr = NULL;
        }
        p_ref.m_ptr = p_object;
        ((CRefHolder*) &p_ref)->AddRefHolder();
    }
}

template <class T>
inline void SetRef(MERefPtr<T>& p_ref, const MERefPtr<T>& p_other)
{
    if (p_ref.m_ptr != p_other.m_ptr) {
        if (p_ref.m_ptr) {
            p_ref.m_ptr->ReleaseCount();
            p_ref.m_ptr = NULL;
        }
        p_ref.m_ptr = p_other.m_ptr;
        ((CRefHolder*) &p_ref)->AddRefHolder();
    }
}

static inline float ScreenAspect();

#pragma inline_depth(0)
static inline float CallLenSq(const MEVector2& p_v) // name guessed
{
    return p_v.LengthSquared();
}
#pragma inline_depth()

static inline void SetMatrixAxisX(METransform& p_m, const MEVector3& p_axis) // name guessed
{
    p_m.m_unk0x00[0] = p_axis.m_x;
    p_m.m_unk0x00[4] = p_axis.m_y;
    p_m.m_unk0x00[8] = p_axis.m_z;
}

static inline void SetMatrixAxisY(METransform& p_m, const MEVector3& p_axis) // name guessed
{
    p_m.m_unk0x00[1] = p_axis.m_x;
    p_m.m_unk0x00[5] = p_axis.m_y;
    p_m.m_unk0x00[9] = p_axis.m_z;
}

static inline void SetMatrixAxisZ(METransform& p_m, const MEVector3& p_axis) // name guessed
{
    p_m.m_unk0x00[2] = p_axis.m_x;
    p_m.m_unk0x00[6] = p_axis.m_y;
    p_m.m_unk0x00[10] = p_axis.m_z;
}

static inline void AddSize2(MESize2& p_dest, const MESize2& p_add) // name guessed
{
    p_dest.m_x += p_add.m_x;
    p_dest.m_y += p_add.m_y;
}

// Draws the map, gauges, countdown, HUD texts and (when racing) the 3D
// floating waypoint arrow. names guessed
// FUNCTION: GRACHTEN 0x00444770
void CInGameInfoControl::VTable0x0c()
{
    CObjectEntry* entry = m_unk0xa4 ? g_objectList.FindEntry((unsigned long) m_unk0xa4) : NULL; // name guessed
    MEControl* target = m_unk0xa0; // name guessed
    if (target) {
        bool rotate = m_unk0x198 ? false : m_unk0x199; // name guessed
        METransform& matrix = target->m_matrix; // name guessed
#pragma inline_depth(0)
        m_viewCenter = ToMap(matrix.GetTranslation());
#pragma inline_depth()
        m_viewTurn1 = rotate ? -MapHeading(matrix) : MESize2(0.0f, 1.0f);
    }
    else {
#pragma inline_depth(0)
        m_viewCenter = ToMap(METransform().GetTranslation());
#pragma inline_depth()
        m_viewTurn1 = MESize2(0.0f, 1.0f);
    }
#pragma inline_depth(0)
    m_viewTurn0 = -m_viewTurn1.Perpendicular();
#pragma inline_depth()

    m_mapSize = g_unk0x521780 * 0.35f;
    *(MESize2*) &m_unk0x1c8 = MESize2(0.02f, 0.02f);
    if (m_unk0x198) {
        m_mapPosition = m_mapSize * -2.0f;
        m_viewSize.m_x = ScreenAspect() - m_unk0x1c8 - 0.02f;
        m_viewSize.m_y = ScreenAspect() - m_unk0x1cc - 0.02f;
        m_viewPosition = MESize2((1.0f - m_viewSize.m_x) * 0.5f, (ScreenAspect() - m_viewSize.m_y) * 0.5f);
        m_viewCenter = MESize2(0.5f, 0.5f);
        m_viewRange = 1.0f;
    }
    else {
        m_mapPosition = MESize2(0.0f, m_mapSize.m_y - 0.01f) * (float) (1.0 - sin(m_unk0x194 * 1.5707964f));
        AddSize2(m_mapPosition, MESize2(-0.01f, ScreenAspect() - m_mapSize.m_y + 0.01f));
        m_viewSize = MESize2(0.17f, 0.17f);
        m_viewPosition = MESize2(0.0f, -m_viewSize.m_y - m_unk0x1cc - 0.02f) * (float) (1.0 - sin(m_unk0x194 * 1.5707964f));
        AddSize2(m_viewPosition, MESize2(
            1.0f - m_viewSize.m_x - m_unk0x1c8 * 0.5f - 0.01f,
            m_unk0x1cc * 0.5f + 0.01f
        ));
        m_viewRange = 0.35f;
    }

    g_unk0x522e6c->FUN_00478ce0(1, 0);
    UpdateMapQuad();
    g_unk0x522e6c->FUN_0047a410(&m_unk0xa8);
    UpdateMapMarkers();
    g_unk0x522e6c->FUN_0047a410(&m_unk0xd8);
    UpdateGauges();
    g_unk0x522e6c->FUN_0047a410(&m_unk0x108);
    UpdateCountdown();
    g_unk0x522e6c->FUN_0047a410(&m_unk0x138);
    g_unk0x522e6c->FUN_00478ce0(0, 1);

    if (!m_unk0x198) {
        PlaceTexts();
        ((MEControl*) (MEReferencable*) m_unk0x168)->VTable0x0c();
        ((MEControl*) (MEReferencable*) m_unk0x16c)->VTable0x0c();
        if (m_unk0x170 && m_unk0x190) {
            ((MEControl*) (MEReferencable*) m_unk0x170)->VTable0x0c();
        }
    }

    if (!m_unk0x198 && entry && g_objectList.m_unk0x04->m_waypoints.size() >= 2) {
        g_unk0x522e6c->FUN_00479850();
        MEVector2 toTarget; // name guessed
        {
            METransform& boatMat0 = ((MEControl*) entry->m_unk0x08)->m_matrix; // name guessed
#pragma inline_depth(0)
            MEVector3 boatPos(boatMat0.m_unk0x00[3], boatMat0.m_unk0x00[7], boatMat0.m_unk0x00[11]); // name guessed
#pragma inline_depth()
            float boatX = boatPos.m_x; // name guessed
            float boatZ = boatPos.m_z; // name guessed
            CWaterArea* waypoint = g_objectList.m_unk0x04->m_waypoints[entry->m_unk0x0c[4]]; // name guessed
            float proj = (boatX - waypoint->m_position.m_x) * (-waypoint->m_size.m_y) +
                         (boatZ - waypoint->m_position.m_y) * waypoint->m_size.m_x; // name guessed
            float halfWidth = waypoint->m_unk0x10 * 0.5f; // name guessed
            float negHalfWidth = waypoint->m_unk0x10 * -0.5f; // name guessed
            if (proj < negHalfWidth) {
                proj = negHalfWidth;
            }
            else if (proj > halfWidth) {
                proj = halfWidth;
            }
            float targetX = (-waypoint->m_size.m_y) * proj + waypoint->m_position.m_x; // name guessed
            float targetZ = waypoint->m_size.m_x * proj + waypoint->m_position.m_y; // name guessed
            toTarget = MEVector2(targetX - boatX, targetZ - boatZ);
        }

        METransform& boatMatrix = ((MEControl*) entry->m_unk0x08)->m_matrix; // name guessed
        MEVector2 forward; // name guessed
        forward = MEVector2(boatMatrix.m_unk0x00[2], boatMatrix.m_unk0x00[10]);
        if (MEExponent(CallLenSq(forward)) <= -15) {
            forward = MEVector2(boatMatrix.m_unk0x00[1], boatMatrix.m_unk0x00[9]);
        }
        float invForwardLen = 1.0f / (float) sqrt(CallLenSq(forward)); // name guessed
        forward.m_x *= invForwardLen;
        forward.m_y *= invForwardLen;
        forward.m_x = -forward.m_x;
        forward.m_y = -forward.m_y;

        float dist = (float) sqrt(toTarget.m_x * toTarget.m_x + toTarget.m_y * toTarget.m_y); // name guessed
        float scale = min(1.0f, dist * 0.05f); // name guessed
        float invDist = 1.0f / dist; // name guessed
        toTarget.m_x *= invDist;
        toTarget.m_y *= invDist;

        METransform boatRot; // name guessed
        SetMatrixAxisX(boatRot, MEVector3(forward.m_y, 0.0f, -forward.m_x));
        SetMatrixAxisY(boatRot, MEVector3(0.0f, 1.0f, 0.0f));
        SetMatrixAxisZ(boatRot, MEVector3(forward.m_x, 0.0f, forward.m_y));
        boatRot.Transpose();

        METransform arrowRot; // name guessed
        SetMatrixAxisX(arrowRot, MEVector3(toTarget.m_y, 0.0f, -toTarget.m_x));
        SetMatrixAxisY(arrowRot, MEVector3(0.0f, 1.0f, 0.0f));
        SetMatrixAxisZ(arrowRot, MEVector3(toTarget.m_x, 0.0f, toTarget.m_y));

        g_unk0x522e6c->VTable0x18(
            g_unk0x522e6c->m_unk0x300 * METransform(MEVector3(0.0f, 2.0f, 4.0f)) * boatRot * arrowRot *
            METransform(scale * m_unk0x1c4)
        );

        float limit = cos(0.7853981852531433); // name guessed: cos(pi / 4)
        float dot = toTarget.m_y * forward.m_y + toTarget.m_x * forward.m_x; // name guessed
        float blend = (min(limit, dot) - limit) / (-1.0f - limit); // name guessed
        MEColor color(0, 255, 0); // name guessed
        color.Lerp(MEColor(255, 0, 0), blend);
        SetModelColor(color);

        KeepProjection(g_unk0x522e6c);
        g_unk0x522e6c->VTable0x0c(1.0f, 100.0f, 1.5707964f);
        ((MEModel*) m_unk0x174.m_ptr)->FUN_00482420();
        g_unk0x522e6c->FUN_00479090();
        g_unk0x522e6c->FUN_00479870();
    }
}

// The name of the sector that holds p_position, or an empty string when no
// sector holds it. Defined here rather than in level.cpp because that is
// where the exe puts it (between the CInGameInfoControl functions). name guessed
// FUNCTION: GRACHTEN 0x00444680
CString CLevel::GetSectorName(const MEVector3& p_position)
{
    int index = FindSector(MEVector2(p_position.m_x, p_position.m_z));
    MEControl* sector = index < 0 ? NULL : (MEControl*) m_unk0xa4[index]; // name guessed
    return sector != NULL ? sector->GetName() : CString(g_unk0x520028);
}

// The map in the corner: a square face with the level's in_game_kaart.bmp.
// Textures then come from the level's folder. names guessed
// Initialize the two material flags before setting m_unk0x28.
// VC6 keeps these stores in that order while setting up the
// MELoadTexture call.
// FUNCTION: GRACHTEN 0x004450b0
void CInGameInfoControl::SetUpMap()
{
    CString folder; // name guessed
    if (g_objectList.m_unk0x04) {
        folder = MEGetFolder(g_objectList.m_unk0x04->m_unk0x00);
    }
    else if (g_objectList.m_unk0x00) {
        folder = MEGetFolder(g_objectList.m_unk0x00->m_unk0x00);
    }
    else {
        folder = "Media\\Locations\\Amsterdam\\";
    }
    g_unk0x522d48 = (const char*) MEGetFolder(folder);

    MEMaterial material; // name guessed
    material.m_unk0x20 = "in_game_kaart.bmp";
    material.m_unk0x39 = false;
    material.m_unk0x3a = false;
    material.m_unk0x28 = 1;
    material.m_unk0x34 = 0;
    material.m_unk0x40 = true;
    SetRef(m_unk0xa8.m_unk0x04, (MERefPtr<MEModelPartUnk0x10>&) MELoadTexture(material));
    SetRef(m_unk0xa8.m_vertices, MECreateVertexBuffer(4, true));
    SetRef(m_unk0xa8.m_indices, MECreateIndexBuffer(6));
    m_unk0xa8.m_indices->m_indices[0] = 0;
    m_unk0xa8.m_indices->m_indices[1] = 1;
    m_unk0xa8.m_indices->m_indices[2] = 2;
    m_unk0xa8.m_indices->m_indices[3] = 0;
    m_unk0xa8.m_indices->m_indices[4] = 2;
    m_unk0xa8.m_indices->m_indices[5] = 3;
}

// The three texts the display draws with: two in the normal font, one in the
// shadow font. names guessed
// FUNCTION: GRACHTEN 0x00445a70
void CInGameInfoControl::SetUpTexts()
{
    m_unk0x168 = new METextControl(
        0.0f, 0.0f, 1.0f, 1.0f, 0.2f, g_unk0x520028, g_colorBlack, "media\\textures\\Font_Normal.bmp", true, false, 0
    );
    m_unk0x16c = new METextControl(
        0.0f, 0.0f, 1.0f, 1.0f, 0.2f, g_unk0x520028, g_colorBlack, "media\\textures\\Font_Normal.bmp", true, false, 0
    );
    m_unk0x170 = new METextControl(
        0.0f, 0.0f, 1.0f, 1.0f, 0.1f, g_unk0x520028, g_colorWhite, "media\\textures\\Font_Shadow.bmp", true, false, 4
    );
}

// The first corner calls the zeroing vector constructor at 0x00404520.
struct CMapNormal { // SIZE 0x0c, name guessed
    CMapNormal() : m_x(0.0f), m_y(0.0f), m_z(0.0f) {}

    float m_x; // 0x00, name guessed
    float m_y; // 0x04, name guessed
    float m_z; // 0x08, name guessed
};

// Same layout as MEVertex. The first corner inlines the vertex constructor
// and calls the three vector constructors separately. names guessed
struct CMapVertex { // SIZE 0x24, name guessed
    CMapVertex(const MEVector3& p_point, const MESize2& p_texCoord);
    CMapVertex(const MEVector3& p_point, const MESize2& p_texCoord, const MEColor& p_color);
    CMapVertex(const MEVector3& p_position, const MEColor& p_color, const MESize2& p_texCoord)
        : m_position(p_position), m_color(p_color), m_texCoord(p_texCoord)
    {
    }

    MEVector3 m_position; // 0x00
    CMapNormal m_normal;  // 0x0c
    MEColor m_color;      // 0x18
    MEVector2 m_texCoord; // 0x1c
};

DECOMP_SIZE_ASSERT(CMapNormal, 0x0c)
DECOMP_SIZE_ASSERT(CMapVertex, 0x24)

#pragma inline_depth(0)
// Both overloads call all three vector constructors. A default colour
// argument changes which constructors VC6 inlines later in UpdateGauges.
inline CMapVertex::CMapVertex(const MEVector3& p_point, const MESize2& p_texCoord)
    : m_position(p_point), m_normal(), m_color(g_colorWhite), m_texCoord(p_texCoord)
{
}

inline CMapVertex::CMapVertex(const MEVector3& p_point, const MESize2& p_texCoord, const MEColor& p_color)
    : m_position(p_point), m_normal(), m_color(p_color), m_texCoord(p_texCoord)
{
}
#pragma inline_depth()

// name guessed
static inline MEVertex& MapVertex(MEVertexBuffer* p_buffer, int p_index)
{
    return p_buffer->m_vertices[p_index];
}

// The texture coordinates are the corners of the view, turned back into the
// map and scaled by the range around its centre; on the screen the quad
// covers the view's rectangle. names guessed
// FUNCTION: GRACHTEN 0x00445c70
void CInGameInfoControl::UpdateMapQuad()
{
    std::vector<MESize2> corners; // name guessed
    corners.resize(4);
    // The rows of the turn: corner (x, y) of the view is x * row 0 + y * row 1.
    const MESize2& row0 = m_viewTurn0; // name guessed
    const MESize2& row1 = m_viewTurn1; // name guessed
    const MESize2& center = m_viewCenter; // name guessed
    corners[0] = (-row0 - row1) * m_viewRange * 0.5f + center;
    corners[1] = (row0 - row1) * m_viewRange * 0.5f + center;
    corners[2] = (row0 + row1) * m_viewRange * 0.5f + center;
    corners[3] = (-row0 + row1) * m_viewRange * 0.5f + center;

    m_unk0xa8.m_vertices->VTable0x0c(6);
    const float& left = m_viewPosition.m_x; // name guessed
    const float& top = m_viewPosition.m_y; // name guessed
    memcpy(
        &MapVertex(m_unk0xa8.m_vertices, 0),
        &CMapVertex(MEVector3(left, top, 0.0f), g_colorWhite, corners[0]),
        sizeof(CMapVertex)
    );
    MapVertex(m_unk0xa8.m_vertices, 1) = MEVertex(
        MEVector3(left + m_viewSize.m_x, top, 0.0f), g_colorWhite, (const MEVector2&) corners[1]
    );
    MapVertex(m_unk0xa8.m_vertices, 2) = MEVertex(
        MEVector3(left + m_viewSize.m_x, m_viewSize.m_y + top, 0.0f),
        g_colorWhite, (const MEVector2&) corners[2]
    );
    MapVertex(m_unk0xa8.m_vertices, 3) = MEVertex(
        MEVector3(left, m_viewSize.m_y + top, 0.0f),
        g_colorWhite, (const MEVector2&) corners[3]
    );
    m_unk0xa8.m_vertices->VTable0x10();
}

// The pickup icons in texture order and the range of the speedometer.
// names guessed
// GLOBAL: GRACHTEN 0x004ed718
static const int g_pickupIcons[5] = { 0, 1, 2, 4, 3 };

// GLOBAL: GRACHTEN 0x004ed72c
static const float g_minSpeed = 0.0f;

// GLOBAL: GRACHTEN 0x004ed730
static const float g_maxSpeed = 35.71389f;

// Access the components separately before the two out-of-line products.
// names guessed
static inline float PointX(const MESize2& p_point) { return p_point.m_x; }
static inline float PointY(const MESize2& p_point) { return p_point.m_y; }

// Rotate the points so the positive Y axis follows the heading. names guessed
static inline void TurnPoints(std::vector<MESize2>& p_points, const MESize2& p_heading)
{
#pragma inline_depth(0)
    MESize2 across = -p_heading.Perpendicular();
#pragma inline_depth()
    const MEVector2& x = (const MEVector2&) across;
    const MEVector2& y = (const MEVector2&) p_heading;
    for (std::vector<MESize2>::iterator it = p_points.begin(); it != p_points.end(); ++it) {
        MEVector2 dy = y * PointY(*it);
        MEVector2 dx = x * PointX(*it);
        (MEVector2&) *it = dx + dy;
    }
}

// names guessed
static inline void OffsetPoints(std::vector<MESize2>& p_points, const MESize2& p_origin)
{
    for (std::vector<MESize2>::iterator it = p_points.begin(); it != p_points.end(); ++it) {
        it->m_x += p_origin.m_x;
        it->m_y += p_origin.m_y;
    }
}

// names guessed
#pragma inline_depth(0)
static inline bool InMapView(const CInGameInfoControl& p_info, const MESize2& p_point)
{
    MEVector2 delta = ((const MEVector2&) p_point).Difference((const MEVector2&) p_info.m_viewCenter);
    float x = p_info.m_viewTurn0.Dot((const MESize2&) delta) * 2.0f;
    if (x < -p_info.m_viewRange || x > p_info.m_viewRange) {
        return false;
    }
    float y = p_info.m_viewTurn1.Dot((const MESize2&) delta) * 2.0f;
    if (y < -p_info.m_viewRange || y > p_info.m_viewRange) {
        return false;
    }
    return true;
}
#pragma inline_depth()

// As in MapHeading, with the length and negation called out of line.
// names guessed
static inline MESize2 ArrowHeading(const METransform& p_matrix)
{
    MEVector2 heading;
    heading = MEVector2(p_matrix.m_unk0x00[2], -p_matrix.m_unk0x00[10]);
    if (MEExponent(heading.LengthSquared()) <= -15) {
        heading = MEVector2(p_matrix.m_unk0x00[1], -p_matrix.m_unk0x00[9]);
    }
    float scale = 1.0f / (float) sqrt(heading.LengthSquared());
    // As in MapHeading, the folded zero fixes the order of the x87 operands.
    heading.m_x = (scale + 0.0f) * heading.m_x;
    heading.m_y = scale * heading.m_y;
#pragma inline_depth(0)
    return -(const MESize2&) heading;
#pragma inline_depth()
}

// names guessed
static inline void SetArrowCorners(std::vector<MESize2>& p_points)
{
    const MESize2& size = g_unk0x521628;
    int n = 0;
    p_points[n++] = MESize2(size.m_x * 0.5f, size.m_y * -0.5f);
    p_points[n++] = MESize2(0.0f, size.m_y * 0.5f);
    p_points[n++] = MESize2(size.m_x * -0.5f, size.m_y * -0.5f);
    p_points[n++] = MESize2();
}

// name guessed
static inline CObjectEntry* EntryAt(unsigned long p_offset)
{
    return (CObjectEntry*) ((char*) g_objectList.m_block.m_first + p_offset);
}

// The map background, one triangle per entry and a yellow quad for the
// next waypoint. Keep the vertex slots of hidden markers. names guessed
// The explicit byte offset gives VC6 the exe's base and index order in the
// two entry address calculations.
// FUNCTION: GRACHTEN 0x004460a0
void CInGameInfoControl::UpdateMapMarkers()
{
    m_unk0xd8.m_vertices->VTable0x0c(6);
    const float& left = m_mapPosition.m_x;
    const float& top = m_mapPosition.m_y;
    memcpy(&MapVertex(m_unk0xd8.m_vertices, 0),
        &CMapVertex(MEVector3(left, top, 0.0f), g_unk0x521788[0], g_colorWhite), sizeof(CMapVertex));
    memcpy(&MapVertex(m_unk0xd8.m_vertices, 1),
        &CMapVertex(MEVector3(left + m_mapSize.m_x, top, 0.0f), g_unk0x521788[1], g_colorWhite), sizeof(CMapVertex));
    memcpy(&MapVertex(m_unk0xd8.m_vertices, 2),
        &CMapVertex(MEVector3(left + m_mapSize.m_x, top + m_mapSize.m_y, 0.0f), g_unk0x521788[2], g_colorWhite), sizeof(CMapVertex));
    memcpy(&MapVertex(m_unk0xd8.m_vertices, 3),
        &CMapVertex(MEVector3(left, top + m_mapSize.m_y, 0.0f), g_unk0x521788[3], g_colorWhite), sizeof(CMapVertex));

    std::vector<MESize2> points;
    points.resize(4);
    int vertex = 4;
    CObjectEntry* player = m_unk0xa4 ? g_objectList.FindEntry((unsigned long) m_unk0xa4) : NULL;
    unsigned int i = 0;
    unsigned long offset = 0;
    for (; i < g_objectList.GetEntryCount(); i++, offset += sizeof(CObjectEntry)) {
        MESize2 position;
        bool visible = false;
        if (EntryAt(offset) != player && EntryAt(offset)->m_unk0x08.m_ptr) {
            MEVector3 world = EntryAt(offset)->m_unk0x08.m_ptr->m_matrix.GetTranslation();
            position = ToMap(world);
            visible = InMapView(*this, position);
        }
        if (visible) {
            SetArrowCorners(points);
            TurnPoints(points, ArrowHeading(EntryAt(offset)->m_unk0x08.m_ptr->m_matrix));
            OffsetPoints(points, position);
            for (std::vector<MESize2>::iterator it = points.begin(); it != points.end(); ++it) {
                ToView(*it);
            }
            memcpy(&MapVertex(m_unk0xd8.m_vertices, vertex++),
                &CMapVertex(MEVector3(points[0].m_x, points[0].m_y, 0.0f), g_unk0x521768[0], MEColor(0x45, 0xd0, 0x32)),
                sizeof(CMapVertex));
            memcpy(&MapVertex(m_unk0xd8.m_vertices, vertex++),
                &CMapVertex(MEVector3(points[1].m_x, points[1].m_y, 0.0f), g_unk0x521768[1], MEColor(0x38, 0xb8, 0x5f)),
                sizeof(CMapVertex));
            memcpy(&MapVertex(m_unk0xd8.m_vertices, vertex++),
                &CMapVertex(MEVector3(points[2].m_x, points[2].m_y, 0.0f), g_unk0x521768[2], MEColor(0x57, 0xf9, 0x41)),
                sizeof(CMapVertex));
        }
        else {
            memcpy(&MapVertex(m_unk0xd8.m_vertices, vertex++),
                &CMapVertex(MEVector3(0.0001f, -0.0001f, 0.0f), MESize2(), g_colorWhite), sizeof(CMapVertex));
            memcpy(&MapVertex(m_unk0xd8.m_vertices, vertex++),
                &CMapVertex(MEVector3(-0.0001f, -0.0001f, 0.0f), MESize2(), g_colorWhite), sizeof(CMapVertex));
            memcpy(&MapVertex(m_unk0xd8.m_vertices, vertex++),
                &CMapVertex(MEVector3(0.0001f, 0.0001f, 0.0f), MESize2(), g_colorWhite), sizeof(CMapVertex));
        }
    }

    MESize2 waypoint;
    bool show = false;
#pragma inline_depth(0)
    if (g_objectList.m_unk0x04->m_waypoints.size()) {
#pragma inline_depth()
        // Same mapping as ToMap, with the two world coordinates already paired.
        waypoint = MESize2(
            (m_waypoint.m_x - g_mapMin.m_x) / (g_mapMax.m_x - g_mapMin.m_x),
            (g_mapMax.m_y - m_waypoint.m_y) / (g_mapMax.m_y - g_mapMin.m_y)
        );
        show = InMapView(*this, waypoint);
    }
    if (show) {
        const MESize2& size = g_unk0x521620;
        points[0] = MESize2(size.m_x * -0.5f, size.m_y * -0.5f);
        points[1] = MESize2(size.m_x * 0.5f, size.m_y * -0.5f);
        points[2] = MESize2(size.m_x * 0.5f, size.m_y * 0.5f);
        points[3] = MESize2(size.m_x * -0.5f, size.m_y * 0.5f);
        OffsetPoints(points, waypoint);
        for (std::vector<MESize2>::iterator it = points.begin(); it != points.end(); ++it) {
            ToView(*it);
        }
        MEColor color = g_colorYellow;
        memcpy(&MapVertex(m_unk0xd8.m_vertices, vertex++),
            &CMapVertex(MEVector3(points[0].m_x, points[0].m_y, 0.0f), g_unk0x521748[0], color), sizeof(CMapVertex));
        memcpy(&MapVertex(m_unk0xd8.m_vertices, vertex++),
            &CMapVertex(MEVector3(points[1].m_x, points[1].m_y, 0.0f), g_unk0x521748[1], color), sizeof(CMapVertex));
        memcpy(&MapVertex(m_unk0xd8.m_vertices, vertex++),
            &CMapVertex(MEVector3(points[2].m_x, points[2].m_y, 0.0f), g_unk0x521748[2], color), sizeof(CMapVertex));
        memcpy(&MapVertex(m_unk0xd8.m_vertices, vertex++),
            &CMapVertex(MEVector3(points[3].m_x, points[3].m_y, 0.0f), g_unk0x521748[3], color), sizeof(CMapVertex));
    }
    else {
        memcpy(&MapVertex(m_unk0xd8.m_vertices, vertex++),
            &CMapVertex(MEVector3(0.0001f, -0.0001f, 0.0f), MESize2(), g_colorWhite), sizeof(CMapVertex));
        memcpy(&MapVertex(m_unk0xd8.m_vertices, vertex++),
            &CMapVertex(MEVector3(-0.0001f, -0.0001f, 0.0f), MESize2(), g_colorWhite), sizeof(CMapVertex));
        memcpy(&MapVertex(m_unk0xd8.m_vertices, vertex++),
            &CMapVertex(MEVector3(-0.0001f, 0.0001f, 0.0f), MESize2(), g_colorWhite), sizeof(CMapVertex));
        memcpy(&MapVertex(m_unk0xd8.m_vertices, vertex++),
            &CMapVertex(MEVector3(0.0001f, 0.0001f, 0.0f), MESize2(), g_colorWhite), sizeof(CMapVertex));
    }
    m_unk0xd8.m_vertices->VTable0x10();
}

// The speedometer needle, the pickup icon and the player's map arrow.
// names guessed
// FUNCTION: GRACHTEN 0x00447100
void CInGameInfoControl::UpdateGauges()
{
    m_unk0x108.m_vertices->VTable0x0c(6);
    std::vector<MESize2> points;
    points.resize(4);
    float angle = 0.0f;
    if (m_unk0xa4) {
        g_objectList.FindEntry((unsigned long) m_unk0xa4);
    }
    if (m_unk0xa0) {
        float speed = ((float) sqrt(MEVector2(
            m_unk0xa0->m_unk0x94.m_x, m_unk0xa0->m_unk0x94.m_z
        ).LengthSquared()) - g_minSpeed) / (g_maxSpeed - g_minSpeed);
        float needleSpeed;
        if (0.0f > speed) {
            needleSpeed = 0.0f;
        }
        else {
            needleSpeed = speed;
            if (speed >= 1.0f) {
                needleSpeed = MERandomFloat(0.025f) + 1.0f;
            }
        }
        angle = (g_unk0x521600 - g_unk0x521604) * needleSpeed + g_unk0x521604;
    }

    // The needle turns about a point below its centre.
    const MESize2& pivot = g_unk0x521640;
    const MESize2& needle = g_unk0x521648;
    points[0] = MESize2(-pivot.m_x - needle.m_x * 0.5f, -pivot.m_y - needle.m_y * 0.5f);
    points[1] = MESize2(needle.m_x * 0.5f - pivot.m_x, -pivot.m_y - needle.m_y * 0.5f);
    points[2] = MESize2(needle.m_x * 0.5f - pivot.m_x, needle.m_y * 0.5f - pivot.m_y);
    points[3] = MESize2(-pivot.m_x - needle.m_x * 0.5f, needle.m_y * 0.5f - pivot.m_y);
    TurnPoints(points, MESize2(-sin(angle), cos(angle)));
    OffsetPoints(points, g_unk0x521650);
    ToScreen(points);
    int vertex = 0;
    for (int i = 0; i < 4; i++) {
        memcpy(&MapVertex(m_unk0x108.m_vertices, vertex++),
            &CMapVertex(MEVector3(points[i].m_x, points[i].m_y, 0.0f), g_unk0x521728[i]),
            sizeof(CMapVertex));
    }

    if (m_unk0xa4) {
        if (m_unk0xa4->m_unk0xd0) {
            int kind = m_unk0xa4->m_unk0xd0->m_unk0x08;
            if (kind < 0) {
                kind = 0;
            }
            else if (kind > 4) {
                kind = 4;
            }
            m_unk0x19c = g_pickupIcons[kind];
        }
    }
    else {
        m_unk0x19c = 0.0f;
    }
    float scale = sin(m_unk0x1a0);
    const MESize2& icon = g_unk0x521638;
    points[0] = MESize2(icon.m_x * -0.5f, icon.m_y * scale * -0.5f);
    points[1] = MESize2(icon.m_x * 0.5f, icon.m_y * scale * -0.5f);
    points[2] = MESize2(icon.m_x * 0.5f, icon.m_y * scale * 0.5f);
    points[3] = MESize2(icon.m_x * -0.5f, icon.m_y * scale * 0.5f);
    OffsetPoints(points, g_unk0x521630);
    ToScreen(points);
    // Each pickup occupies one step along the icon strip.
    for (int j = 0; j < 4; j++) {
        memcpy(&MapVertex(m_unk0x108.m_vertices, vertex++),
            &CMapVertex(MEVector3(points[j].m_x, points[j].m_y, 0.0f),
                g_unk0x521708[j] + MESize2(g_unk0x521660) * m_unk0x19c), sizeof(CMapVertex));
    }

    MESize2 position;
    bool visible = false;
    if (m_unk0xa0) {
        MEVector3 world = m_unk0xa0->m_matrix.GetTranslation();
        position = ToMap(world);
        visible = InMapView(*this, position);
    }
    if (visible) {
        SetArrowCorners(points);
        TurnPoints(points, ArrowHeading(m_unk0xa0->m_matrix));
        OffsetPoints(points, position);
        for (std::vector<MESize2>::iterator it = points.begin(); it != points.end(); ++it) {
            ToView(*it);
        }
        memcpy(&MapVertex(m_unk0x108.m_vertices, 8),
            &CMapVertex(MEVector3(points[0].m_x, points[0].m_y, 0.0f), MEColor(0xc8, 0xd2, 0xdc), g_unk0x521768[0]),
            sizeof(CMapVertex));
        memcpy(&MapVertex(m_unk0x108.m_vertices, 9),
            &CMapVertex(MEVector3(points[1].m_x, points[1].m_y, 0.0f), MEColor(0xff, 0xff, 0xff), g_unk0x521768[1]),
            sizeof(CMapVertex));
        memcpy(&MapVertex(m_unk0x108.m_vertices, 10),
            &CMapVertex(MEVector3(points[2].m_x, points[2].m_y, 0.0f), MEColor(0xd0, 0xe4, 0xf4), g_unk0x521768[2]),
            sizeof(CMapVertex));
    }
    else {
        memcpy(&MapVertex(m_unk0x108.m_vertices, 8),
            &CMapVertex(MEVector3(0.0001f, -0.0001f, 0.0f), g_colorWhite, MESize2()), sizeof(CMapVertex));
        memcpy(&MapVertex(m_unk0x108.m_vertices, 9),
            &CMapVertex(MEVector3(-0.0001f, -0.0001f, 0.0f), g_colorWhite, MESize2()), sizeof(CMapVertex));
        memcpy(&MapVertex(m_unk0x108.m_vertices, 10),
            &CMapVertex(MEVector3(0.0001f, 0.0001f, 0.0f), g_colorWhite, MESize2()), sizeof(CMapVertex));
    }
    m_unk0x108.m_vertices->VTable0x10();
}

// The text sizes' aspect: the heights divided by it give the widths. The exe
// has the 1.3 twice, as two constants. names guessed
// GLOBAL: GRACHTEN 0x004ed734
static const float g_unk0x4ed734 = 1.3f;

// GLOBAL: GRACHTEN 0x004ed738
static const float g_unk0x4ed738 = 1.3f;

// Times at which the countdown number reaches the centre and starts to
// leave the screen. names guessed
// GLOBAL: GRACHTEN 0x004ed73c
static const float g_countdownIn = 0.2f;

// GLOBAL: GRACHTEN 0x004ed740
static const float g_countdownOut = 0.6f;

// Fetching the origin for each corner keeps the first two position
// copies out of line. name guessed
static inline const MESize2& PickupOrigin()
{
    return g_unk0x521618;
}

// name guessed
static inline float ScreenAspect()
{
    const RECT& viewport = g_unk0x522e6c->m_viewport;
    return (float) (viewport.bottom - viewport.top) / (viewport.right - viewport.left);
}

// The number of uses left on the pickup and the moving countdown share the
// six digits in the texture. A 4 by 4 grid frames the map view. names guessed
// FUNCTION: GRACHTEN 0x00447cf0
void CInGameInfoControl::UpdateCountdown()
{
    m_unk0x138.m_vertices->VTable0x0c(6);

    std::vector<MESize2> corners;
    corners.resize(4);
    g_objectList.FindActive(); // The original discards the result.
    if (m_unk0xa4 && m_unk0xa4->m_unk0xd0 && m_unk0xa4->m_unk0xd0->m_count >= 1) {
        float digit = min(5, m_unk0xa4->m_unk0xd0->m_count - 1);
        for (int i = 0; i < 4; i++) {
            corners[i] = g_countdownUV[i] + g_unk0x521658 * digit;
        }
    }
    else {
        for (int j = 0; j < 4; j++) {
            corners[j] = g_countdownUV[0];
        }
    }

    const MESize2& size = g_unk0x521610;
    memcpy(&MapVertex(m_unk0x138.m_vertices, 0),
        &CMapVertex(ToScreen(PickupOrigin() + MESize2(0.0f, 0.0f), true), g_colorRed, corners[0]), sizeof(CMapVertex));
    memcpy(&MapVertex(m_unk0x138.m_vertices, 1),
        &CMapVertex(ToScreen(PickupOrigin() + MESize2(size.m_x, 0.0f), true), g_colorRed, corners[1]), sizeof(CMapVertex));
    memcpy(&MapVertex(m_unk0x138.m_vertices, 2),
        &CMapVertex(ToScreen(PickupOrigin() + MESize2(size.m_x, size.m_y), true), g_colorRed, corners[2]), sizeof(CMapVertex));
    memcpy(&MapVertex(m_unk0x138.m_vertices, 3),
        &CMapVertex(ToScreen(PickupOrigin() + MESize2(0.0f, size.m_y), true), g_colorRed, corners[3]), sizeof(CMapVertex));

    const float& width = g_unk0x521608.m_x;
    const float& height = g_unk0x521608.m_y;
    float x;
    if (m_unk0x1b8 < g_countdownIn) {
        x = (g_countdownIn - m_unk0x1b8) / g_countdownIn * (width + 0.5f) + 0.5f;
    }
    else if (m_unk0x1b8 < g_countdownOut) {
        float fraction = (g_countdownOut - m_unk0x1b8) / (g_countdownOut - g_countdownIn);
        float amplitude = 0.0f;
        if (fraction > 0.75f) {
            amplitude = width * 0.5f;
        }
        else if (fraction > 0.5f) {
            amplitude = width * 0.25f;
        }
        else if (fraction > 0.25f) {
            amplitude = width * 0.125f;
        }
        else if (fraction > 0.0f) {
            amplitude = width * 0.0625f;
        }
        x = 0.5 + amplitude * sin((1.0f - fraction) * 12.566371f + 3.1415927f);
    }
    else if (m_unk0x1b8 < g_initialCountdown) {
        x = (g_initialCountdown - m_unk0x1b8) / (g_initialCountdown - g_countdownOut) * (width + 0.5f) - width;
    }
    else {
        x = -width;
    }
    if (m_unk0x1bc < 1) {
        m_unk0x1bc = 1;
    }
    else if (m_unk0x1bc > 6) {
        m_unk0x1bc = 6;
    }
    for (int k = 0; k < 4; k++) {
        corners[k] = g_countdownUV[k] + g_unk0x521658 * (m_unk0x1bc - 1);
    }
    // The cast keeps the two half-height products separate at the bottom.
    memcpy(&MapVertex(m_unk0x138.m_vertices, 4),
        &CMapVertex(MEVector3(x - width * 0.5f, (float) (ScreenAspect() * 0.5f) - height * 0.5f, 0.0f),
            g_unk0x5215d8[0], corners[0]), sizeof(CMapVertex));
    memcpy(&MapVertex(m_unk0x138.m_vertices, 5),
        &CMapVertex(MEVector3(x + width * 0.5f, (float) (ScreenAspect() * 0.5f) - height * 0.5f, 0.0f),
            g_unk0x5215d8[0], corners[1]), sizeof(CMapVertex));
    memcpy(&MapVertex(m_unk0x138.m_vertices, 6),
        &CMapVertex(MEVector3(x + width * 0.5f, (float) (ScreenAspect() * 0.5f) + height * 0.5f, 0.0f),
            g_unk0x5215d8[1], corners[2]), sizeof(CMapVertex));
    int n = 8; // first vertex of the map frame, name guessed
    memcpy(&MapVertex(m_unk0x138.m_vertices, 7),
        &CMapVertex(MEVector3(x - width * 0.5f, (float) (ScreenAspect() * 0.5f) + height * 0.5f, 0.0f),
            g_unk0x5215d8[1], corners[3]), sizeof(CMapVertex));

    float frameX;
    float frameY;
    for (int row = 0; row < 4; row++) {
        switch (row) {
        case 0:
            frameY = m_viewPosition.m_y - m_unk0x1cc * 0.5f;
            break;
        case 1:
            frameY = m_unk0x1cc * 0.5f + m_viewPosition.m_y;
            break;
        case 2:
            frameY = m_viewSize.m_y + m_viewPosition.m_y - m_unk0x1cc * 0.5f;
            break;
        case 3:
            frameY = m_unk0x1cc * 0.5f + m_viewSize.m_y + m_viewPosition.m_y;
            break;
        }
        for (int column = 0; column < 4; column++) {
            switch (column) {
            case 0:
                frameX = m_viewPosition.m_x - m_unk0x1c8 * 0.5f;
                break;
            case 1:
                frameX = m_unk0x1c8 * 0.5f + m_viewPosition.m_x;
                break;
            case 2:
                frameX = m_viewSize.m_x + m_viewPosition.m_x - m_unk0x1c8 * 0.5f;
                break;
            case 3:
                frameX = m_unk0x1c8 * 0.5f + m_viewSize.m_x + m_viewPosition.m_x;
                break;
            }
            MapVertex(m_unk0x138.m_vertices, n++) =
                MEVertex(MEVector3(frameX, frameY, 0.0f), g_colorWhite, g_mapFrameUV[row * 4 + column]);
        }
    }
    m_unk0x138.m_vertices->VTable0x10();
}

// As in shuttercontrol.cpp, pass the control last so VC6 keeps it in EDI
// while building the matrix.
static inline void SetTextMatrix(const METransform& p_matrix, MEControl* p_control) // name guessed
{
    p_control->m_matrix = p_matrix;
}

// Places the three texts: each one's matrix is the screen's aspect, times its
// position, times its size. names guessed
// FUNCTION: GRACHTEN 0x00448650
void CInGameInfoControl::PlaceTexts()
{
    const RECT& viewport = g_unk0x522e6c->m_viewport; // name guessed
    METransform aspect( // name guessed
        1.0f, 1.0f / ((float) (viewport.bottom - viewport.top) / (viewport.right - viewport.left)), 1.0f
    );

    MEVector3 scale = ToScreen(MESize2(g_unk0x5215e8.m_y / g_unk0x4ed734, g_unk0x5215e8.m_y), false); // name guessed
    SetTextMatrix(
        aspect * METransform(ToScreen(g_unk0x5215f8, true)) * METransform(scale.m_x, scale.m_y, 0.0f),
        (MEControl*) m_unk0x168.m_ptr
    );
    SetTextMatrix(
        aspect * METransform(ToScreen(g_unk0x5215f0, true)) * METransform(scale.m_x, scale.m_y, 0.0f),
        (MEControl*) m_unk0x16c.m_ptr
    );

    if (m_unk0x170) {
        MEVector3 scale = ToScreen(MESize2(g_unk0x5215e0.m_y / g_unk0x4ed738, g_unk0x5215e0.m_y), false);
        MEVector3 position( // name guessed
            m_unk0x1c8 * 0.5f + m_viewSize.m_x + m_viewPosition.m_x,
            m_unk0x1cc * 0.5f + m_viewSize.m_y + m_viewPosition.m_y,
            0.0f
        );
        ((MEControl*) (MEReferencable*) m_unk0x170)->m_matrix =
            aspect * METransform(position) * METransform(scale.m_x, scale.m_y, 0.0f);
    }
}

// FUNCTION: GRACHTEN 0x00448880
void CInGameInfoControl::SetModelColor(const MEColor& p_color)
{
    for (int i = 0; i < ((MEModel*) m_unk0x174.m_ptr)->GetPartCount(); i++) {
        MEFace& face = ((MEModel*) m_unk0x174.m_ptr)->GetPart(i)->m_face; // name guessed
        face.m_vertices->VTable0x0c(3);
        for (int j = 0; j < face.m_vertices->m_count; j++) {
            if (face.m_vertices->m_vertices[j].m_position.m_z > 0.0f) {
                face.m_vertices->m_vertices[j].m_color = p_color;
            }
            else {
                face.m_vertices->m_vertices[j].m_color = MEColor(p_color.m_red * 0.5f, p_color.m_green * 0.5f, p_color.m_blue * 0.5f);
            }
        }
        face.m_vertices->VTable0x10();
    }
}

// The way a transform faces, seen from above as on the map, length 1: the
// third axis, or the second when the third points straight up or down.
// name guessed
// FUNCTION: GRACHTEN 0x004489a0
MESize2 CInGameInfoControl::MapHeading(const METransform& p_matrix)
{
    MEVector2 heading; // name guessed
    heading = MEVector2(p_matrix.m_unk0x00[2], -p_matrix.m_unk0x00[10]);
    if (MEExponent(heading.m_x * (heading.m_x + 0.0f) + heading.m_y * heading.m_y) <= -15) {
        heading = MEVector2(p_matrix.m_unk0x00[1], -p_matrix.m_unk0x00[9]);
    }
    float scale = 1.0f / heading.Length(); // name guessed
    heading.m_x = scale * heading.m_x;
    heading.m_y = scale * heading.m_y;
    return MESize2(-heading.m_x, -heading.m_y);
}

// FUNCTION: GRACHTEN 0x00448a60
MESize2 CInGameInfoControl::ToMap(const MEVector3& p_position)
{
    return MESize2(
        (p_position.m_x - g_mapMin.m_x) / (g_mapMax.m_x - g_mapMin.m_x),
        (g_mapMax.m_y - p_position.m_z) / (g_mapMax.m_y - g_mapMin.m_y)
    );
}

// Moves p_point from around the view's centre into the view: turned,
// scaled to the view's size over the range and placed from its middle.
// name guessed
// The y term of each row is in parentheses: without them VC6 multiplies the
// x term first (93.07%).
// FUNCTION: GRACHTEN 0x00448aa0
void CInGameInfoControl::ToView(MESize2& p_point)
{
    p_point.m_x -= m_viewCenter.m_x;
    p_point.m_y -= m_viewCenter.m_y;
    MESize2 turned( // name guessed
        (m_viewTurn0.m_x * p_point.m_x + (m_viewTurn0.m_y * p_point.m_y)) * m_viewSize.m_x,
        (m_viewTurn1.m_x * p_point.m_x + (m_viewTurn1.m_y * p_point.m_y)) * m_viewSize.m_y
    );
    turned = turned / m_viewRange;
    p_point = m_viewSize * 0.5f + m_viewPosition + turned;
}

// FUNCTION: GRACHTEN 0x00448b70
MEVector3 CInGameInfoControl::ToScreen(const MESize2& p_point, bool p_place)
{
    MESize2 scale(m_mapSize.m_x / g_unk0x521780.m_x, m_mapSize.m_y / g_unk0x521780.m_y); // name guessed
    MESize2 corner(g_unk0x521788[0].m_x * scale.m_x, g_unk0x521788[0].m_y * scale.m_y); // name guessed
    MESize2 offset = m_mapPosition - corner; // name guessed
    if (p_place) {
        return MEVector3(scale.m_x * p_point.m_x + offset.m_x, scale.m_y * p_point.m_y + offset.m_y, 0.0f);
    }
    return MEVector3(scale.m_x * p_point.m_x, scale.m_y * p_point.m_y, 0.0f);
}

// FUNCTION: GRACHTEN 0x00448c20
void CInGameInfoControl::ToScreen(std::vector<MESize2>& p_points)
{
    MESize2 scale(m_mapSize.m_x / g_unk0x521780.m_x, m_mapSize.m_y / g_unk0x521780.m_y); // name guessed
    MESize2 corner(g_unk0x521788[0].m_x * scale.m_x, g_unk0x521788[0].m_y * scale.m_y); // name guessed
    MESize2 offset = m_mapPosition - corner; // name guessed
    for (std::vector<MESize2>::iterator it = p_points.begin(); it != p_points.end(); it++) {
        MESize2 point(scale.m_x * it->m_x, scale.m_y * it->m_y); // name guessed
        *it = point + offset;
    }
}

// A time in seconds as minutes, seconds and hundredths. names guessed
// 39.02%: the original keeps an ebp frame and converts each floor to int with
// frndint/fistp; ours uses esp and __ftol.
// FUNCTION: GRACHTEN 0x00448cd0
CString CInGameInfoControl::FormatTime(float p_seconds)
{
    int minutes = (int) (float) floor(p_seconds / 60.0);              // name guessed
    int seconds = (int) (float) floor(fmod(p_seconds, 60.0));         // name guessed
    int hundredths = (int) (float) (fmod(p_seconds, 0.99) * 100.0); // name guessed
    CString text; // name guessed
    text.Format("%.2d:%.2d.%.2d", minutes, seconds, hundredths);
    return text;
}
