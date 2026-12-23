#include <math.h>
#include <afxwin.h>
#include <algorithm>

#include "engine/me3dapi.h"
#include "engine/meutil.h"
#include "engine/mevertexbuffer.h" // MEFace::operator= needs the types it points to
#include "engine/mematerial.h"
#include "engine/mevertexindexbuffer.h"
#include "game/unknowns.h" // CRefHolder::AddRefHolder (0x00403f20)

DECOMP_SIZE_ASSERT(MERefEntry, 0x08)
DECOMP_SIZE_ASSERT(MERefEntry2, 0x08)
DECOMP_SIZE_ASSERT(ME3DMatrixSet, 0x14)

namespace std {
// As in VC6's copy. In the projection setters the loop calls the entry
// assignment (0x0047bf00). On a view change it calls the face assignment.
template <>
inline MEDrawEntry* copy(MEDrawEntry* p_first, MEDrawEntry* p_last, MEDrawEntry* p_dest)
{
    for (; p_first != p_last; ++p_dest, ++p_first) {
#pragma inline_depth(6)
        *p_dest = *p_first;
#pragma inline_depth()
    }
    return p_dest;
}

// VC6's clear is erase(begin(), end()). The tail to copy is empty, but
// the exe retains the loop and calls _Destroy in slots 0x08 and 0x3c.
// Names guessed.
template <>
inline void vector<MEDrawEntry>::clear()
{
    iterator first = begin();
    iterator last = end();
    iterator next = copy(last, end(), first);
#pragma inline_depth(0)
    _Destroy(next, _Last);
#pragma inline_depth()
    _Last = next;
}
}

// The level editor's picking converts 90 degrees with this helper (the call
// at 0x00427cc6 sits in the stubbed CLevelEditor::VTable0x14, too big to
// inline it); the literal is the constant the inline sites load at
// 0x004ecfe0. name guessed
// FUNCTION: GRACHTEN 0x0042c860
float FUN_degToRad(float p_degrees) // name guessed
{
    return p_degrees * 0.017453292f;
}

// Nothing decompiled calls the helper yet; taking its address keeps the
// build emitting it. name guessed
static float (*const g_degToRadFunc)(float) = &FUN_degToRad;

// The centre of the viewport, written to p_out and returned; the level
// editor's picking (0x0042ad20) unprojects around it.
// name guessed
// FUNCTION: GRACHTEN 0x0042c8a0
MEVector2* ME3DAPI::GetViewportCenter(MEVector2* p_out)
{
    float centerY = (m_viewport.bottom + m_viewport.top) / 2; // name guessed
    int centerX = (m_viewport.right + m_viewport.left) / 2;   // name guessed
    p_out->m_x = centerX;
    p_out->m_y = centerY;
    return p_out;
}

// FUNCTION: GRACHTEN 0x0042c8e0
METransform* ME3DAPI::GetCameraTransform() // name guessed
{
    return &m_unk0x300;
}

// FUNCTION: GRACHTEN 0x0042c8f0
MEWorldUnk0xb0* ME3DAPI::GetUnk0x3a4Ptr() // name guessed
{
    return &m_unk0x3a4;
}

// The camera's position: the translation of the inverted view matrix at 0x300.
// name guessed
// FUNCTION: GRACHTEN 0x004580f0
MEVector3 ME3DAPI::GetCameraPosition() // name guessed
{
    return m_unk0x300.GetPosition();
}

inline ME3DMatrixSet::ME3DMatrixSet()
    : m_allocator(std::allocator<void>()), m_arrays(NULL), m_count(0), m_unk0x0c(0), m_unk0x10(0)
{
}

// Drop the last transform or projection as in deque::pop_back. name guessed
static inline void PopBack(ME3DMatrixSet& p_set)
{
    if (p_set.m_unk0x10 != 0 && --p_set.m_unk0x10 == 0) {
        p_set.m_unk0x0c = 0;
    }
}

ME3DMatrixSet::~ME3DMatrixSet()
{
    while (m_unk0x10 != 0) {
        PopBack(*this);
    }
    FreeArrays();
}

// Keeps the window, its size and settings, takes the window's device
// context and becomes the current 3D API. With p_unk0x18 the size comes from
// the window itself. names guessed
// FUNCTION: GRACHTEN 0x004784a0
ME3DAPI::ME3DAPI(HWND p_hwnd, int p_width, int p_height, bool p_unk0x18, int p_depth)
    : m_unk0x04(true), m_hwnd(p_hwnd), m_width(p_width), m_height(p_height), m_unk0x14(p_depth),
      m_unk0x18(p_unk0x18), m_unk0x390(256), m_unk0x394(256), m_unk0x398(NULL), m_unk0x3a0(2),
      m_unk0x3a4(0), m_unk0x3b8(false), m_unk0x3f8(false)
{
    m_hdc = ::GetDC(m_hwnd);
    if (m_unk0x18) {
        RECT rect; // name guessed
        GetClientRect(m_hwnd, &rect);
        m_width = rect.right - rect.left;
        m_height = rect.bottom - rect.top;
    }
    g_unk0x522e6c = this;
}

// The overrides call SetView themselves. This one also inlines the draw
// list flush before replacing the camera transform.
// FUNCTION: GRACHTEN 0x004786c0
void ME3DAPI::VTable0x14(const METransform& p_view)
{
    SetView(p_view);
}

// FUNCTION: GRACHTEN 0x00478950
void ME3DAPI::VTable0x2c(HDC p_dc)
{
    m_unk0x398 = p_dc;
}

// Gives the device context back; the members free the draw list, the two
// entry lists and the three matrix sets.
// FUNCTION: GRACHTEN 0x00478980
ME3DAPI::~ME3DAPI()
{
    ::ReleaseDC(m_hwnd, m_hdc);
    g_unk0x522e6c = NULL;
}

// FUNCTION: GRACHTEN 0x00478b30
void ME3DAPI::VTable0x5c()
{
    if (m_unk0x18) {
        RECT rect;
        GetClientRect(m_hwnd, &rect);
        m_width = rect.right - rect.left;
        m_height = rect.bottom - rect.top;
    }
}

// name guessed
inline void Clamp(LONG& p_value, LONG p_min, LONG p_max)
{
    if (p_value < p_min) {
        p_value = p_min;
    }
    else if (p_value > p_max) {
        p_value = p_max;
    }
}

bool MEIsFarther(const MEDrawEntry& p_a, const MEDrawEntry& p_b);
void SwapDrawEntries(MEDrawEntry& p_a, MEDrawEntry& p_b); // name guessed
typedef bool (*MEDrawCompare)(const MEDrawEntry&, const MEDrawEntry&); // name guessed
void SortDrawEntries(MEDrawEntry* p_first, MEDrawEntry* p_last, MEDrawCompare p_compare); // name guessed

// Erasing the full range in a view or projection setter inlines the
// vector's destruction loop. name guessed
static inline void EraseDrawEntries(std::vector<MEDrawEntry>& p_list)
{
    p_list.erase(p_list.begin(), p_list.end());
}

// name guessed
static inline void DrawEntries(ME3DAPI* p_api)
{
    for (MEDrawEntry* entry = p_api->m_drawList.begin(); entry != p_api->m_drawList.end(); entry++) {
        p_api->VTable0x18(entry->m_transform);
        p_api->FUN_0047a410(&entry->m_face);
    }
}

// Draws the queued entries from far to near, empties the queue and sets the
// viewport: the whole screen without p_viewport, kept inside the screen.
// names guessed
// FUNCTION: GRACHTEN 0x00478b70
void ME3DAPI::VTable0x08(const RECT* p_viewport)
{
    SortDrawEntries(m_drawList.begin(), m_drawList.end(), MEIsFarther);
    DrawEntries(this);
    m_drawList.clear();

    if (p_viewport) {
        m_viewport = *p_viewport;
    }
    else {
        m_viewport.left = 0;
        m_viewport.top = 0;
        m_viewport.right = m_width;
        m_viewport.bottom = m_height;
    }
    Clamp(m_viewport.left, 0, m_width);
    Clamp(m_viewport.right, m_viewport.left, m_width);
    Clamp(m_viewport.top, 0, m_height);
    Clamp(m_viewport.bottom, m_viewport.top, m_height);
}

// FUNCTION: GRACHTEN 0x00478cb0
void ME3DAPI::VTable0x1c()
{
    for (int i = 0; i < 2; i++) {
        VTable0x38();
        VTable0x20(g_colorBlack);
        VTable0x3c();
        VTable0x40();
    }
}

// The position used to look up a matrix or a projection.
struct METransformQuery { // SIZE 0x08, name guessed
    const METransform& operator*() const
    {
        unsigned int array = m_index / 85;          // name guessed: 85 transforms per array
        unsigned int offset = m_index - array * 85; // name guessed: the transform in the array
        if (m_set->m_count <= array) {
            array -= m_set->m_count;
        }
        return m_set->m_arrays[array][offset];
    }

    const METransform* Get() const; // 0x0047b530, name guessed
    const char* GetEntry() const;   // 0x0047b570, name guessed

    unsigned int m_index; // 0x00, name guessed
    ME3DMatrixSet* m_set; // 0x04, name guessed
};

DECOMP_SIZE_ASSERT(METransformQuery, 0x08)

// Keeping the iterator arithmetic in a derived class makes VC6 inline
// just the last two subtractions in FUN_00479090, as in the original.
struct ME3DStackIterator : public METransformQuery { // SIZE 0x08, name guessed
    ME3DStackIterator(unsigned int p_index, ME3DMatrixSet* p_set) // names guessed
    {
        m_index = p_index;
        m_set = p_set;
    }

    ME3DStackIterator operator-(int p_count) const; // 0x0047b5a0, parameter name guessed
};

DECOMP_SIZE_ASSERT(ME3DStackIterator, 0x08)

// The last transform of the set, as the newer deque's back(): the end,
// one step back. name guessed
static inline ME3DStackIterator End(ME3DMatrixSet& p_set) // name guessed
{
    return ME3DStackIterator(p_set.m_unk0x10 + p_set.m_unk0x0c, &p_set);
}

static inline const METransform& Back(ME3DMatrixSet& p_set) // name guessed
{
    return *(End(p_set) - 1).Get();
}

static inline ME3DMatrixSet& ProjectionSet(ME3DAPI* p_api) // name guessed
{
    return p_api->m_unk0x3e4;
}

// The projection's floats are read through these: the exe copies them on
// the FPU. names guessed
static inline float GetNear(const ME3DAPI* p_api) { return p_api->m_near; }     // name guessed
static inline float GetFar(const ME3DAPI* p_api) { return p_api->m_far; }       // name guessed
static inline float GetFovX(const ME3DAPI* p_api) { return p_api->m_fovX; }     // name guessed
static inline float GetUnk0x40(const ME3DAPI* p_api) { return p_api->m_unk0x40; } // name guessed

void __fastcall KeepProjection(ME3DAPI* p_api); // defined at its address, below. name guessed

// FUNCTION: GRACHTEN 0x00478ce0
void ME3DAPI::FUN_00478ce0(bool p_on, bool p_aspect)
{
    if (p_on) {
        METransform view; // name guessed
        float y;          // name guessed
        if (p_aspect) {
            y = -((float) (m_viewport.bottom - m_viewport.top) / (m_viewport.right - m_viewport.left));
        }
        else {
            y = -1.0f;
        }
        view = METransform(1.0f, y, 1.0f);
        view.SetPosition(MEVector3(-0.5f, (float) (m_viewport.bottom - m_viewport.top) / (m_viewport.right - m_viewport.left) * 0.5f, 0.5f));

        KeepProjection(g_unk0x522e6c);
        g_unk0x522e6c->m_unk0x3d0.FUN_0047aee0(g_unk0x522e6c->m_unk0x2d0);
        g_unk0x522e6c->m_matrixSet.FUN_0047aee0(g_unk0x522e6c->m_unk0x330);
        g_unk0x522e6c->VTable0x10(0.0f, 1.0f, 0.5f);
        g_unk0x522e6c->VTable0x14(view);
        g_unk0x522e6c->VTable0x18(METransform());
    }
    else {
        g_unk0x522e6c->FUN_00479090();
        ME3DAPI* api = g_unk0x522e6c; // name guessed
        if (api->m_unk0x3d0.m_unk0x10 != 0) {
            api->VTable0x14(Back(api->m_unk0x3d0));
            PopBack(api->m_unk0x3d0);
        }
        api = g_unk0x522e6c;
        if (api->m_matrixSet.m_unk0x10 != 0) {
            api->VTable0x18(Back(api->m_matrixSet));
            PopBack(api->m_matrixSet);
        }
    }
}

// FUNCTION: GRACHTEN 0x00478f30
void ME3DAPI::FUN_00478f30()
{
    VTable0x08(0);
    VTable0x5c();
    VTable0x1c();
    FUN_00477510();
    FUN_004968b0();
}

// FUNCTION: GRACHTEN 0x00478f60
void ME3DAPI::FUN_00478f60()
{
    m_unk0x40c.clear();
    m_unk0x41c.clear();
    FUN_004967c0();
    FUN_00477550();
}

static inline const ME3DProjection& LastProjection(ME3DMatrixSet& p_set) // name guessed
{
    return *(const ME3DProjection*) (End(p_set) - 1).GetEntry();
}

// Keeps the projection in m_unk0x3e4, for FUN_00479090 to put it back.
// The original passes the API in ecx, as a member function would. name guessed
// FUNCTION: GRACHTEN 0x00479030
void __fastcall KeepProjection(ME3DAPI* p_api) // name guessed
{
    ME3DProjection projection; // name guessed
    projection.m_mode = p_api->m_projection;
    projection.m_near = GetNear(p_api);
    projection.m_far = GetFar(p_api);
    if (projection.m_mode == 1) {
        projection.m_fov = GetFovX(p_api);
        ProjectionSet(p_api).FUN_0047b100(projection);
    }
    else if (projection.m_mode == 0) {
        projection.m_fov = GetUnk0x40(p_api);
        ProjectionSet(p_api).FUN_0047b100(projection);
    }
}

// Restore the projection saved by KeepProjection and remove it from the
// stack. The original looks up the last entry for each field. Names guessed.
#pragma auto_inline(off)
// FUNCTION: GRACHTEN 0x00479090
void ME3DAPI::FUN_00479090()
{
    if (m_unk0x3e4.m_unk0x10 != 0) {
        if (LastProjection(ProjectionSet(this)).m_mode == 1) {
            VTable0x0c(LastProjection(ProjectionSet(this)).m_near,
                       LastProjection(ProjectionSet(this)).m_far,
                       LastProjection(ProjectionSet(this)).m_fov);
        }
        else if (LastProjection(ProjectionSet(this)).m_mode == 0) {
            VTable0x10(LastProjection(ProjectionSet(this)).m_near,
                       LastProjection(ProjectionSet(this)).m_far,
                       LastProjection(ProjectionSet(this)).m_fov);
        }
        PopBack(ProjectionSet(this));
    }
}
#pragma auto_inline(on)

// The forward pass during a view change expands MEIsFarther, keeping the
// first camera position in a local and calling the vector operations.
// Names guessed.
#pragma inline_depth(0)
static inline bool FartherFromView(const MEDrawEntry& p_a, const MEDrawEntry& p_b)
{
    MEVector3 position = g_unk0x522e6c->m_unk0x300.GetTranslation();
    float distance = p_a.m_position.Difference(position).LengthSquared();
    return distance > p_b.m_position.Difference(g_unk0x522e6c->GetCameraPosition()).LengthSquared();
}
#pragma inline_depth()

// Each pass stops at the last swap of the previous pass. Both comparisons
// order the entries from far to near. Only the forward one is expanded
// during a view change. Names guessed.
static inline void BubbleSortDrawEntries(MEDrawEntry* p_first, MEDrawEntry* p_last,
                                         MEDrawCompare p_forward, MEDrawCompare p_backward)
{
    if (p_last - p_first > 1) {
        MEDrawEntry* low = p_first;     // name guessed
        MEDrawEntry* last = p_last - 1; // name guessed
        MEDrawEntry* high = p_last - 1; // name guessed
        while (low < high) {
            MEDrawEntry* swapped = NULL; // name guessed
            MEDrawEntry* entry;          // name guessed
            for (entry = low; entry < high; entry++) {
                if (p_forward(entry[1], entry[0])) {
                    SwapDrawEntries(entry[0], entry[1]);
                    swapped = entry;
                }
            }
            high = swapped;
            swapped = last;
            for (entry = high; entry > low; entry--) {
                if (p_backward(entry[0], entry[-1])) {
                    SwapDrawEntries(entry[-1], entry[0]);
                    swapped = entry;
                }
            }
            low = swapped;
        }
    }
}

// At this depth erase() calls the scalar deleting destructor (0x0047c010)
// with a zero flag in both projection setters. name guessed
static inline void ClearDrawList(ME3DAPI* p_api)
{
    EraseDrawEntries(p_api->m_drawList);
}

// name guessed
static inline void DrawSortedEntries(ME3DAPI* p_api)
{
    DrawEntries(p_api);
    ClearDrawList(p_api);
}

// name guessed
static inline void FlushDrawList(ME3DAPI* p_api)
{
    BubbleSortDrawEntries(p_api->m_drawList.begin(), p_api->m_drawList.end(), MEIsFarther, MEIsFarther);
    DrawSortedEntries(p_api);
}

// Sets a perspective projection: draws the queued entries from far to near
// (sorted here by a bubble sort that runs both ways), empties the queue,
// keeps the distances and the horizontal angle p_fovX, works out the
// vertical angle from the viewport, and updates the clip planes.
// names guessed
// FUNCTION: GRACHTEN 0x00479240
void ME3DAPI::VTable0x0c(float p_near, float p_far, float p_fovX)
{
    FlushDrawList(this);

    m_near = p_near;
    m_far = p_far;
    m_projection = 1;
    m_fovX = p_fovX;
    m_fovY = 2.0f * atan(tan(p_fovX * 0.5f) * ((float) (m_viewport.bottom - m_viewport.top) / (m_viewport.right - m_viewport.left)));
    UpdateClipPlanes();
}

// Sets an orthographic projection: draws the queue as slot 0x0c does, keeps
// the distances and p_c, and the height of the view at 0x44. names guessed
// FUNCTION: GRACHTEN 0x004793f0
void ME3DAPI::VTable0x10(float p_near, float p_far, float p_c)
{
    FlushDrawList(this);

    m_near = p_near;
    m_far = p_far;
    m_projection = 0;
    m_unk0x40 = p_c;
    m_unk0x44 = (float) (m_viewport.bottom - m_viewport.top) / (m_viewport.right - m_viewport.left) * p_c;
    UpdateClipPlanes();
}

// Project a camera-space point onto the viewport. Names guessed.
// FUNCTION: GRACHTEN 0x00479590
MEVector2 ME3DAPI::Project(const MEVector3& p_point)
{
    if (m_projection == 0) {
        float halfWidth = (m_viewport.right - m_viewport.left) * 0.5f;
        float halfHeight = (m_viewport.bottom - m_viewport.top) * 0.5f;
        const float& x = halfWidth + halfWidth * p_point.m_x / m_unk0x40;
        float y = halfHeight - halfHeight * p_point.m_y / m_unk0x44;
        return MEVector2(x, y);
    }
    float halfWidth = (m_viewport.right - m_viewport.left) * 0.5f;
    float focal = halfWidth / tan(m_fovX * 0.5f);
    const float& x = halfWidth + focal * p_point.m_x / p_point.m_z;
    float y = (m_viewport.bottom - m_viewport.top) * 0.5f - focal * p_point.m_y / p_point.m_z;
    return MEVector2(x, y);
}

// The way back from the screen: the point is kept inside the viewport and
// becomes a line from the camera, or a straight-ahead line in the
// orthographic projection.
// The direction is scaled through Scale with the inverse length as its
// argument; Normalize multiplies x the other way round (98.64%).
// FUNCTION: GRACHTEN 0x00479660
MELine ME3DAPI::Unproject(int p_x, int p_y)
{
    int halfWidth = (m_viewport.right - m_viewport.left) / 2;   // name guessed
    int halfHeight = (m_viewport.bottom - m_viewport.top) / 2;  // name guessed
    p_x -= (m_viewport.right + m_viewport.left) / 2;
    p_y = (m_viewport.bottom + m_viewport.top) / 2 - p_y;
    if (p_x < -halfWidth) {
        p_x = -halfWidth;
    }
    else if (p_x > halfWidth) {
        p_x = halfWidth;
    }
    if (p_y < -halfHeight) {
        p_y = -halfHeight;
    }
    else if (p_y > halfHeight) {
        p_y = halfHeight;
    }

    MELine line; // name guessed
    if (m_projection == 0) {
        line.m_origin = MEVector3(p_x * m_unk0x40 / halfWidth, p_y * m_unk0x44 / halfHeight, 0.0f);
        line.m_direction = MEVector3(0.0f, 0.0f, 1.0f);
    }
    else {
        line.m_origin = MEVector3(0.0f, 0.0f, 0.0f);
        line.m_direction = MEVector3(p_x, p_y, halfWidth / tan(m_fovX * 0.5f));
        line.m_direction.Scale(1.0f / line.m_direction.Length());
    }
    return line;
}

// FUNCTION: GRACHTEN 0x00479850
void ME3DAPI::FUN_00479850()
{
    m_matrixSet.FUN_0047aee0(m_unk0x330);
}

// Restore the last model transform saved by FUN_00479850 and pop it.
// FUNCTION: GRACHTEN 0x00479870
void ME3DAPI::FUN_00479870()
{
    if (m_matrixSet.m_unk0x10 != 0) {
        VTable0x18(*(End(m_matrixSet) - 1));
        PopBack(m_matrixSet);
    }
}

// The planes of the view volume: the sides through the corners of the
// viewport, seen from the eye in a perspective projection and straight on in
// an orthographic one, then the near and the far plane. m_unk0x18c gets them
// turned by the camera. names guessed
// The corner vectors are built in the original's one class: an inline zeroing
// default constructor, used as the view corner's normal. The unused locals
// are inline-budget ballast: they vanish, but VC6 counts their IL, and they
// leave the exe's inlined/called constructor cut-off where it is. name guessed
struct CViewVector { // SIZE 0x0c
    CViewVector()
    {
        int unusedDefault = 0;
        m_x = 0.0f;
        m_y = 0.0f;
        m_z = 0.0f;
    }
    CViewVector(float p_x, float p_y, float p_z) : m_x(p_x), m_y(p_y), m_z(p_z)
    {
        int unusedThreeA = 0;
        int unusedThreeB = 0;
    }
    CViewVector(const CViewVector& p_other) : m_x(p_other.m_x), m_y(p_other.m_y), m_z(p_other.m_z) {}

    float m_x; // 0x00
    float m_y; // 0x04
    float m_z; // 0x08
};

// A corner of the view volume, with MEVertex's layout. The casts rely on the
// vector types being plain floats. names guessed
struct CViewCorner { // SIZE 0x24
    CViewCorner(const CViewVector& p_position) : m_position(p_position)
    {
        m_texCoord[0] = 0.0f;
        m_texCoord[1] = 0.0f;
    }

    CViewVector m_position; // 0x00
    CViewVector m_normal;   // 0x0c
    MEColor m_color;        // 0x18
    float m_texCoord[2];    // 0x1c
};
DECOMP_SIZE_ASSERT(CViewVector, 0x0c)
DECOMP_SIZE_ASSERT(CViewCorner, 0x24)
// The exe inlines only one level deep here: the corner's constructor goes
// through the `vector constructor iterator' and the vectors' and colour's
// constructors stay calls.
#pragma inline_depth(1)
// FUNCTION: GRACHTEN 0x004798f0
void ME3DAPI::UpdateClipPlanes()
{
    float halfWidth = (m_viewport.right - m_viewport.left) * 0.5f;   // name guessed
    float halfHeight = (m_viewport.bottom - m_viewport.top) * 0.5f;  // name guessed
    float distance = halfWidth / tan(m_fovX * 0.5f);                 // name guessed
    if (m_projection == 1) {
        MEPolygon corners; // name guessed
        corners.m_count = 0;
        corners.AddVertex((const MEVertex&) CViewCorner(CViewVector(-halfWidth, -halfHeight, distance)));
        corners.AddVertex((const MEVertex&) CViewCorner(CViewVector(-halfWidth, halfHeight, distance)));
        corners.AddVertex((const MEVertex&) CViewCorner(CViewVector(halfWidth, halfHeight, distance)));
        corners.AddVertex((const MEVertex&) CViewCorner(CViewVector(halfWidth, -halfHeight, distance)));
        m_unk0x48 = MEPlaneList(corners, true);
    }
    else {
        MEPolygon corners; // name guessed
        corners.m_count = 0;
        corners.AddVertex((const MEVertex&) CViewCorner(CViewVector(-m_unk0x40, -m_unk0x44, 0.0f)));
        corners.AddVertex((const MEVertex&) CViewCorner(CViewVector(-m_unk0x40, m_unk0x44, 0.0f)));
        corners.AddVertex((const MEVertex&) CViewCorner(CViewVector(m_unk0x40, m_unk0x44, 0.0f)));
        corners.AddVertex((const MEVertex&) CViewCorner(CViewVector(m_unk0x40, -m_unk0x44, 0.0f)));
        m_unk0x48 = MEPlaneList(corners, false);
    }
    m_unk0x48.Add(MEPlane((const MEVector3&) CThreeDwords(0.0f, 0.0f, m_near), MEVector3(0.0f, 0.0f, 1.0f)));
    m_unk0x48.Add(MEPlane(MEVector3(0.0f, 0.0f, m_far), (const MEVector3&) CThreeDwords(0.0f, 0.0f, -1.0f)));
    m_unk0x18c = m_unk0x48;
    m_unk0x18c.Transform(m_unk0x300);
}
#pragma inline_depth()

// FUNCTION: GRACHTEN 0x00479d40
bool ME3DAPI::VTable0x38()
{
    return true;
}

// The far-to-near draw of slot 0x08 (0x00478b70) without the viewport: it
// empties the draw list, zeroes the 0x04 field of every entry in the two
// lists at 0x40c and 0x41c, and returns true.
// FUNCTION: GRACHTEN 0x00479d50
bool ME3DAPI::VTable0x3c()
{
    SortDrawEntries(m_drawList.begin(), m_drawList.end(), MEIsFarther);
    DrawEntries(this);
    m_drawList.clear();
    for (MERefEntry* ref = m_unk0x40c.begin(); ref != m_unk0x40c.end(); ref++) {
        ref->m_unk0x04 = 0;
    }
    for (MERefEntry2* ref2 = m_unk0x41c.begin(); ref2 != m_unk0x41c.end(); ref2++) {
        ref2->m_unk0x04 = 0;
    }
    return true;
}

// FUNCTION: GRACHTEN 0x00479e30
void ME3DAPI::VTable0x30(const MEWorldUnk0xb0& p_value)
{
    m_unk0x3a4 = p_value;
    if (m_unk0x3a4.m_end < m_unk0x3a4.m_start) {
        std::swap(m_unk0x3a4.m_start, m_unk0x3a4.m_end);
    }
    if (m_unk0x3a4.m_start < 0.01f) {
        m_unk0x3a4.m_start = 0.01f;
    }
    else if (m_unk0x3a4.m_start > 0.99f) {
        m_unk0x3a4.m_start = 0.99f;
    }
    if (m_unk0x3a4.m_end < 0.01f) {
        m_unk0x3a4.m_end = 0.01f;
    }
    else if (m_unk0x3a4.m_end > 0.99f) {
        m_unk0x3a4.m_end = 0.99f;
    }
}

// FUNCTION: GRACHTEN 0x00479ef0
void ME3DAPI::VTable0x50(const MEVector2& p_min, const MEVector2& p_max, const MEColor& p_color)
{
    HDC dc = GetDC();
    RECT rect;
    rect.left = p_min.m_x;
    rect.top = p_min.m_y;
    rect.right = p_max.m_x;
    rect.bottom = p_max.m_y;
    CBrush brush(RGB(p_color.m_red, p_color.m_green, p_color.m_blue));
    FillRect(dc, &rect, brush);
    ReleaseDC(dc);
}

// FUNCTION: GRACHTEN 0x00479fd0
void ME3DAPI::DrawLine(const MEVector2& p_from, const MEVector2& p_to, const MEColor& p_color)
{
    HDC dc = GetDC();
    HPEN pen = CreatePen(PS_SOLID, 1, RGB(p_color.m_red, p_color.m_green, p_color.m_blue));
    HGDIOBJ old = SelectObject(dc, pen);
    MoveToEx(dc, (int) p_from.m_x, (int) p_from.m_y, NULL);
    LineTo(dc, (int) p_to.m_x, (int) p_to.m_y);
    SelectObject(dc, old);
    DeleteObject(pen);
    ReleaseDC(dc);
}

// FUNCTION: GRACHTEN 0x0047a070
void ME3DAPI::SetPixel(const MEVector2& p_pos, const MEColor& p_color)
{
    HDC dc = GetDC();
    ::SetPixel(dc, (int) p_pos.m_x, (int) p_pos.m_y, RGB(p_color.m_red, p_color.m_green, p_color.m_blue));
    ReleaseDC(dc);
}

// FUNCTION: GRACHTEN 0x0047a0c0
MEColor ME3DAPI::GetPixel(int p_x, int p_y)
{
    COLORREF color = ::GetPixel(m_hdc, p_x, p_y);
    return MEColor(GetRValue(color), GetGValue(color), GetBValue(color));
}

// FUNCTION: GRACHTEN 0x0047a100
void ME3DAPI::DrawString(const MEVector2& p_pos, const char* p_text, const MEColor& p_color)
{
    HDC dc = GetDC();
    SetTextColor(dc, RGB(p_color.m_red, p_color.m_green, p_color.m_blue));
    SetBkMode(dc, TRANSPARENT);
    TextOut(dc, (int) p_pos.m_x, (int) p_pos.m_y, p_text, strlen(p_text));
    ReleaseDC(dc);
}

// MEFace keeps its material at 0x04 under the part type; ours casts it.
// name guessed
inline MEMaterial* FaceMaterial(MEFace* p_face)
{
    return (MEMaterial*) (MEModelPartUnk0x10*) p_face->m_unk0x04;
}

// name guessed
static inline const METransform& GetUnk0x330(const ME3DAPI* p_api)
{
    return p_api->m_unk0x330;
}

// A face whose material blends is kept for later: slot 0x08 draws the list
// far to near. Every other face is drawn now. names guessed
// FUNCTION: GRACHTEN 0x0047a170
void ME3DAPI::DrawFace(MEFace* p_face)
{
    if (FaceMaterial(p_face) != NULL && FaceMaterial(p_face)->GetUnk0x28Kind()) {
        m_drawList.push_back(MEDrawEntry());
        m_drawList.back().m_face = *p_face;
        m_drawList.back().m_transform = GetUnk0x330(this);
        m_drawList.back().m_position = GetUnk0x330(this).TransformPoint(p_face->GetCenter());
    }
    else {
        FUN_0047a410(p_face);
    }
}

// vector::_Destroy and the vector destructor call this copy. DrawFace
// and SwapDrawEntries inline it and call the face destructor directly.
// FUNCTION: GRACHTEN 0x0047a310
MEDrawEntry::~MEDrawEntry()
{
}

// FUNCTION: GRACHTEN 0x0047a320
MEFace& MEFace::operator=(const MEFace& p_other)
{
    m_unk0x00 = p_other.m_unk0x00;
#pragma inline_depth(2) // SwapDrawEntries calls the assignment. DrawFace expands it.
    m_unk0x04.Assign(p_other.m_unk0x04);
#pragma inline_depth()
    m_vertices = p_other.m_vertices;
    m_vertexStart = p_other.m_vertexStart;
    m_vertexCount = p_other.m_vertexCount;
    m_indices = p_other.m_indices;
    m_start = p_other.m_start;
    m_count = p_other.m_count;
    m_unk0x20 = p_other.m_unk0x20;
    m_unk0x24 = p_other.m_unk0x24;
    return *this;
}

// The part of a buffer from its first entry up to its end. The original's
// source is not known, but its code works the index count out through two
// members like these: with plain ints VC6 picks other registers.
// Names guessed.
struct MEBufferRange {
    MEBufferRange(int p_start, int p_end) : m_start(p_start), m_end(p_end) {}
    int GetCount() const { return m_end - m_start; }

    int m_start; // 0x00
    int m_end;   // 0x04
};

// Draws a temporary face of lines. name guessed
static inline void DrawFaceLines(ME3DAPI* p_api, const MEFace& p_face)
{
    p_api->DrawLines(
        p_face.m_vertices, (MEIndexList*) (MEVertexIndexBuffer*) p_face.m_indices, p_face.m_vertexStart, p_face.GetVertexCount(), p_face.m_start,
        p_face.m_count > 0 ? p_face.m_count : MEBufferRange(p_face.m_start, p_face.m_indices->m_count).GetCount()
    );
}

// Sets the render state from the face's material, or the defaults without
// one, and draws the face: its normals too when 0x3f8 is set, as lines in
// wire mode (0x3a0 is 0), else as lines or triangles. names guessed
// FUNCTION: GRACHTEN 0x0047a410
void ME3DAPI::FUN_0047a410(MEFace* p_face)
{
    if (p_face->m_vertices == NULL || p_face->m_vertices->m_count <= 0 || p_face->m_indices == NULL || p_face->m_indices->m_count <= 0) {
        return;
    }
    if (FaceMaterial(p_face) != NULL) {
        VTable0x80(FaceMaterial(p_face)->m_unk0x44);
        SetTexture(m_unk0x3a0 == 2 ? (METexture*) (MEReferencable*) FaceMaterial(p_face)->m_unk0x50 : NULL);
        VTable0x74(FaceMaterial(p_face)->m_unk0x39, FaceMaterial(p_face)->m_unk0x3a);
        VTable0x78(FaceMaterial(p_face)->GetUnk0x28Kind());
        VTable0x7c(FaceMaterial(p_face)->m_unk0x3b && FaceMaterial(p_face)->GetUnk0x28Kind() == 3, FaceMaterial(p_face)->m_unk0x3c);
        VTable0x88(FaceMaterial(p_face)->m_unk0x40 ? MEWorldUnk0xb0(0) : m_unk0x3a4);
    }
    else {
        VTable0x80(1);
        SetTexture(NULL);
        VTable0x74(true, true);
        VTable0x78(0);
        VTable0x7c(false, 0);
        VTable0x88(m_unk0x3a4);
    }

    if (m_unk0x3f8 && !p_face->m_unk0x00) {
        MEFace normals = p_face->GetNormalLines(); // name guessed
        DrawFaceLines(this, normals);
    }
    if (m_unk0x3a0 == 0 && !p_face->m_unk0x00) {
        MEFace wire = p_face->GetWireLines(); // name guessed
        DrawFaceLines(this, wire);
    }
    else if (p_face->m_unk0x00) {
        int indexCount = p_face->GetIndexCount();
        int indexStart = p_face->m_start;
        int vertexCount = p_face->GetVertexCount();
        DrawLines(p_face->m_vertices, (MEIndexList*) (MEVertexIndexBuffer*) p_face->m_indices, p_face->m_vertexStart, vertexCount, indexStart, indexCount);
    }
    else {
        int indexCount = p_face->GetIndexCount();
        int indexStart = p_face->m_start;
        int vertexCount = p_face->GetVertexCount();
        DrawTriangles(p_face->m_vertices, (MEIndexList*) (MEVertexIndexBuffer*) p_face->m_indices, p_face->m_vertexStart, vertexCount, indexStart, indexCount);
    }
}

// The order of slot 0x08's sort: the entry farther from the camera comes
// first. Slot 0x0c's bubble sort calls it out of line. name guessed
#pragma auto_inline(off)
// FUNCTION: GRACHTEN 0x0047a720
bool MEIsFarther(const MEDrawEntry& p_a, const MEDrawEntry& p_b)
{
    MEVector3 a = p_a.m_position - g_unk0x522e6c->m_unk0x300.GetPosition(); // name guessed
    MEVector3 b = p_b.m_position - g_unk0x522e6c->m_unk0x300.GetPosition(); // name guessed
    return a.LengthSquared() > b.LengthSquared();
}
#pragma auto_inline(on)

// Draws the queue before changing the view. Here erase() calls MEFace's
// assignment and MEDrawEntry's plain destructor. name guessed
// FUNCTION: GRACHTEN 0x0047a7d0
void ME3DAPI::FUN_0047a7d0()
{
    BubbleSortDrawEntries(m_drawList.begin(), m_drawList.end(), FartherFromView, MEIsFarther);
    DrawEntries(this);
    EraseDrawEntries(m_drawList);
}

// Allocates room for p_vertexCount vertices and p_indexCount indices in the
// shared vertex/index buffer pools (sorted by remaining space) and locks the
// vertex buffer for writing. names guessed
// FUNCTION: GRACHTEN 0x0047a9d0
void ME3DAPI::FUN_0047a9d0(MEFace* p_face, int p_vertexCount, int p_indexCount, bool p_unk) // name guessed
{
    if (m_unk0x41c.end() - m_unk0x41c.begin() > 1) {
        MERefEntry2* low = m_unk0x41c.begin();    // name guessed
        MERefEntry2* last = m_unk0x41c.end() - 1; // name guessed
        MERefEntry2* high = last;                 // name guessed
        while (low < high) {
            MERefEntry2* swapped = NULL; // name guessed
            MERefEntry2* p;
            for (p = low; p < high; p++) {
                if (((MEVertexIndexBuffer*) p[1].m_unk0x00.m_ptr)->m_count - p[1].m_unk0x04 <
                    ((MEVertexIndexBuffer*) p[0].m_unk0x00.m_ptr)->m_count - p[0].m_unk0x04) {
#pragma inline_depth(0)
                    std::swap(p[0], p[1]);
#pragma inline_depth()
                    swapped = p;
                }
            }
            high = swapped;
            swapped = last;
            for (p = high; p > low; p--) {
                if (((MEVertexIndexBuffer*) p[0].m_unk0x00.m_ptr)->m_count - p[0].m_unk0x04 <
                    ((MEVertexIndexBuffer*) p[-1].m_unk0x00.m_ptr)->m_count - p[-1].m_unk0x04) {
#pragma inline_depth(0)
                    std::swap(p[-1], p[0]);
#pragma inline_depth()
                    swapped = p;
                }
            }
            low = swapped;
        }
    }

    if (m_unk0x40c.end() - m_unk0x40c.begin() > 1) {
        MERefEntry* low = m_unk0x40c.begin();    // name guessed
        MERefEntry* last = m_unk0x40c.end() - 1; // name guessed
        MERefEntry* high = last;                 // name guessed
        while (low < high) {
            MERefEntry* swapped = NULL; // name guessed
            MERefEntry* p;
            for (p = low; p < high; p++) {
                if (((MEVertexBuffer*) p[1].m_unk0x00.m_ptr)->m_count - p[1].m_unk0x04 <
                    ((MEVertexBuffer*) p[0].m_unk0x00.m_ptr)->m_count - p[0].m_unk0x04) {
#pragma inline_depth(0)
                    std::swap(p[0], p[1]);
#pragma inline_depth()
                    swapped = p;
                }
            }
            high = swapped;
            swapped = last;
            for (p = high; p > low; p--) {
                if (((MEVertexBuffer*) p[0].m_unk0x00.m_ptr)->m_count - p[0].m_unk0x04 <
                    ((MEVertexBuffer*) p[-1].m_unk0x00.m_ptr)->m_count - p[-1].m_unk0x04) {
#pragma inline_depth(0)
                    std::swap(p[-1], p[0]);
#pragma inline_depth()
                    swapped = p;
                }
            }
            low = swapped;
        }
    }

    MERefEntry* vbIt = m_unk0x40c.begin(); // name guessed
    while (vbIt != m_unk0x40c.end()) {
        if (((MEVertexBuffer*) vbIt->m_unk0x00.m_ptr)->m_count - vbIt->m_unk0x04 >= p_vertexCount) {
            break;
        }
        vbIt++;
    }
    if (vbIt == m_unk0x40c.end()) {
        int size = (int) (p_vertexCount * 1.1f); // name guessed
        if (size > 0xffff) {
            size = 0xffff;
        }
        else if (size < 200) {
            size = 200;
        }
        MERefEntry entry; // name guessed
        entry.m_unk0x00 = (MEReferencable*) MECreateVertexBuffer(size, true);
        entry.m_unk0x04 = 0;
#pragma inline_depth(0)
        m_unk0x40c.insert(m_unk0x40c.end(), entry);
#pragma inline_depth()
        vbIt = m_unk0x40c.end() - 1;
    }

    if ((MEReferencable*) p_face->m_vertices.m_ptr != vbIt->m_unk0x00.m_ptr) {
#pragma inline_depth(0)
        ((MERefPtr<MEReferencable>&) p_face->m_vertices).Clear();
#pragma inline_depth()
        p_face->m_vertices.m_ptr = (MEVertexBuffer*) vbIt->m_unk0x00.m_ptr;
        ((CRefHolder*) &p_face->m_vertices)->AddRefHolder();
    }
    p_face->m_vertexStart = vbIt->m_unk0x04;
    p_face->m_vertexCount = p_vertexCount;
    vbIt->m_unk0x04 += p_vertexCount;

    MERefEntry2* ibIt = m_unk0x41c.begin(); // name guessed
    while (ibIt != m_unk0x41c.end()) {
        if (((MEVertexIndexBuffer*) ibIt->m_unk0x00.m_ptr)->m_count - ibIt->m_unk0x04 >= p_indexCount) {
            break;
        }
        ibIt++;
    }
    if (ibIt == m_unk0x41c.end()) {
        int size = (int) (p_indexCount * 1.1f); // name guessed
        if (size > 0xffff) {
            size = 0xffff;
        }
        else if (size < 200) {
            size = 200;
        }
        MERefEntry2 entry; // name guessed
        entry.m_unk0x00.m_ptr = (MEReferencable*) MECreateIndexBuffer(size);
        ((CRefHolder*) &entry.m_unk0x00)->AddRefHolder();
        entry.m_unk0x04 = 0;
        m_unk0x41c.push_back(entry);
        ibIt = m_unk0x41c.end() - 1;
    }

    if ((MEReferencable*) p_face->m_indices.m_ptr != ibIt->m_unk0x00.m_ptr) {
        if (p_face->m_indices.m_ptr) {
            p_face->m_indices.m_ptr->ReleaseCount();
            p_face->m_indices.m_ptr = NULL;
        }
        p_face->m_indices.m_ptr = (MEVertexIndexBuffer*) ibIt->m_unk0x00.m_ptr;
        if (p_face->m_indices.m_ptr) {
            p_face->m_indices.m_ptr->AddRef();
        }
    }
    p_face->m_start = ibIt->m_unk0x04;
    p_face->m_count = p_indexCount;
    ibIt->m_unk0x04 += p_indexCount;

    p_face->m_vertices->VTable0x0c((p_face->m_vertexStart != 0 ? 10 : 6) | (p_unk ? 1 : 0));
}

// FUNCTION: GRACHTEN 0x0047ad60
void ME3DAPI::DrawFaceOnce(MEFace* p_face)
{
    p_face->m_vertices->VTable0x10();
    DrawFace(p_face);
    p_face->m_vertices = NULL;
    p_face->m_indices = NULL;
}

// Frees every transform array and the pointer array itself. ~ME3DAPI
// calls it out of line for each of its three sets. name guessed
#pragma auto_inline(off)
// FUNCTION: GRACHTEN 0x0047b4f0
void ME3DMatrixSet::FreeArrays() // name guessed
{
    unsigned int count = m_count; // name guessed
    while (count > 0) {
        --count;
        ::operator delete(m_arrays[count]);
    }
    ::operator delete(m_arrays);
    m_count = 0;
    m_arrays = NULL;
}
#pragma auto_inline(on)

// The transform of m_index in the set, wrapping the array number by the
// set's count once: the newer deque iterator's operator*. FUN_00478ce0
// calls it out of line. name guessed
#pragma auto_inline(off)
// FUNCTION: GRACHTEN 0x0047b530
const METransform* METransformQuery::Get() const
{
    return &operator*();
}

// The same query as Get for sets whose arrays hold 256 projections
// of 16 bytes each. Name guessed.
// FUNCTION: GRACHTEN 0x0047b570
const char* METransformQuery::GetEntry() const // name guessed
{
    unsigned int array = m_index >> 8;          // name guessed: 256 entries per array
    unsigned int entry = m_index - (array << 8); // name guessed: the entry in the array
    if (m_set->m_count <= array) {
        array -= m_set->m_count;
    }
    return (const char*) m_set->m_arrays[array] + entry * sizeof(ME3DProjection);
}
#pragma auto_inline(on)

// FUNCTION: GRACHTEN 0x0047b5a0
ME3DStackIterator ME3DStackIterator::operator-(int p_count) const
{
    ME3DStackIterator it = *this; // name guessed
    it.m_index -= p_count;
    return it;
}

// Sorts the queued entries from far to near: bubble passes forward and back,
// each only as far as the last swap of the pass before. names guessed
#pragma auto_inline(off)
// FUNCTION: GRACHTEN 0x0047bc70
void SortDrawEntries(MEDrawEntry* p_first, MEDrawEntry* p_last, MEDrawCompare p_compare) // name guessed
{
    BubbleSortDrawEntries(p_first, p_last, p_compare, p_compare);
}
#pragma auto_inline(on)

// Copies [p_first, p_last) to p_dest and returns where the copy ends; the
// callers (ten of them, e.g. 0x00401b6f and 0x004193c2) shift and fill arrays
// of dwords with it. The element type is a guess. name guessed
// FUNCTION: GRACHTEN 0x0047bd20
int* CopyInts(int* p_first, int* p_last, int* p_dest) // name guessed
{
    if (p_first != p_last) {
        int* it = p_dest; // name guessed
        do {
            *it = *p_first;
            p_first++;
            it++;
        } while (p_first != p_last);
        return it;
    }
    return p_dest;
}

// Gives every entry in [p_first, p_last) the reference and number of
// p_value; the reference's count drops or rises by one. The caller
// (0x0047b330, not decompiled yet) uses it to fill a vector of entries.
// name guessed
// FUNCTION: GRACHTEN 0x0047bd70
void AssignRefEntries(MERefEntry* p_first, MERefEntry* p_last, const MERefEntry& p_value) // name guessed
{
    for (; p_first != p_last; p_first++) {
        p_first->m_unk0x00 = p_value.m_unk0x00;
        p_first->m_unk0x04 = p_value.m_unk0x04;
    }
}

// Copies [p_first, p_last) backwards so the last entry ends at p_result - 1,
// and returns where the copy started; the entries keep their references.
// The caller (0x0047b330, not decompiled yet) shifts a vector of entries down
// by one. name guessed
// FUNCTION: GRACHTEN 0x0047bdd0
MERefEntry* AssignRefEntriesBackward(MERefEntry* p_first, MERefEntry* p_last, MERefEntry* p_result) // name guessed
{
    while (p_first != p_last) {
        --p_last;
        p_result--;
        p_result->m_unk0x00 = p_last->m_unk0x00;
        p_result->m_unk0x04 = p_last->m_unk0x04;
    }
    return p_result;
}

// The face assignment expands here, as it does in the swap below.
// FUNCTION: GRACHTEN 0x0047bf00
MEDrawEntry& MEDrawEntry::operator=(const MEDrawEntry& p_other)
{
    m_face = p_other.m_face;
    m_transform = p_other.m_transform;
    m_position = p_other.m_position;
    return *this;
}

// Looks like the compiler's `scalar deleting destructor', but the class has
// no vtable and the exe keeps the function out of every vtable, so the
// destructor's code calls this helper instead; every caller in the exe passes
// 0. The shape is the one MEAudioSetting::Delete (0x0041c420) has, and the
// pragma keeps the Clear call out of line as in CObjectList::DropEntries
// (0x00403300). name guessed
// FUNCTION: GRACHTEN 0x0047c030
void* MERefEntry::Delete(int p_flags) // name guessed
{
#pragma inline_depth(0)
    m_unk0x00.Clear();
#pragma inline_depth()
    if (p_flags & 1) {
        operator delete(this);
    }
    return this;
}

// The swap SortDrawEntries uses: a copy and two assignments. name guessed
#pragma auto_inline(off) // the sort calls it
// FUNCTION: GRACHTEN 0x0047c050
void SwapDrawEntries(MEDrawEntry& p_a, MEDrawEntry& p_b) // name guessed
{
    MEDrawEntry entry = p_a; // name guessed
    p_a = p_b;
    p_b = entry;
}
#pragma auto_inline(on)

// The MERefEntry list's inserts (0x0047b950 and its family), which call the element's
// construct 0x0047bed0 (claimed in the header) per element; the holder at the
// end keeps that out of line. name guessed
#pragma inline_depth(0)
void FUN_ref_entry_list_holder(std::vector<MERefEntry>& p_list, const MERefEntry& p_entry) // name guessed
{
    p_list.insert(p_list.end(), p_entry);
    p_list.insert(p_list.end(), 2, p_entry);
}
#pragma inline_depth()

// The same list's _Ucopy (0x0047bc00, claimed in the header), which the
// insert and the erase call per range; depth 0 keeps it out of line. The
// derived class is only there so the protected _Ucopy can be named.
// name guessed
struct CMERefEntryVectorHolder : std::vector<MERefEntry> {
    static void Keep(const MERefEntry& p_entry); // name guessed
};

#pragma inline_depth(0)
void CMERefEntryVectorHolder::Keep(const MERefEntry& p_entry) // name guessed
{
    CMERefEntryVectorHolder v;
    if (v.size() == 0) {
        v._Ucopy(v.begin(), v.end(), v.begin());
    }
}
#pragma inline_depth()

// std::swap for MERefEntry (0x0047c380, claimed in the header), which the
// draw sort (0x0047a9d0, a stub) calls out of line; depth 0 keeps the call.
// name guessed
#pragma inline_depth(0)
void FUN_ref_entry_swap_holder(MERefEntry& p_a, MERefEntry& p_b) // name guessed
{
    std::swap(p_a, p_b);
}
#pragma inline_depth()

// The same for the list at 0x41c (0x0047c2a0). name guessed
#pragma inline_depth(0)
void FUN_ref_entry2_swap_holder(MERefEntry2& p_a, MERefEntry2& p_b) // name guessed
{
    std::swap(p_a, p_b);
}
#pragma inline_depth()

// The base renderer's trivial slots. The exe folds each with another
// function that has the same code.
METexture* ME3DAPI::CreateTexture()
{
    return NULL;
}

bool ME3DAPI::VTable0x44(bool p_unk)
{
    return false;
}

bool ME3DAPI::VTable0x60()
{
    return true;
}

void ME3DAPI::VTable0x68()
{
}

void ME3DAPI::ReleaseDC(HDC p_dc)
{
}
