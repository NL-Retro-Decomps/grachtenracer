#include <afxwin.h>
#include <algorithm>

#include "engine/me3dapi.h"
#include "engine/meutil.h"
#include "engine/mevertexbuffer.h" // MEFace::operator= needs the types it points to
#include "engine/mematerial.h"
#include "engine/mevertexindexbuffer.h"

DECOMP_SIZE_ASSERT(MERefEntry, 0x08)
DECOMP_SIZE_ASSERT(MERefEntry2, 0x08)
DECOMP_SIZE_ASSERT(ME3DMatrixSet, 0x14)
DECOMP_SIZE_ASSERT(METransformQuery, 0x08)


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

// Drop the last transform as in deque::pop_back. name guessed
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

// 52.2%: the budget of FUN_0047a7d0 inlined into it. Takes the inverted
// camera matrix; the overrides call SetView themselves.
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

// Draws the queued entries from far to near, empties the queue and sets the
// viewport: the whole screen without p_viewport, kept inside the screen.
// names guessed
// 82.01%: the original calls a three-argument sort (0x0047bc70) and an
// out-of-line vector::_Destroy (0x0047b300), both from a newer STL than VC6
// SP4's; ours calls std::_Sort_0 and inlines _Destroy.
// FUNCTION: GRACHTEN 0x00478b70
void ME3DAPI::VTable0x08(const RECT* p_viewport)
{
    std::sort(m_drawList.begin(), m_drawList.end(), MEIsFarther);
    for (MEDrawEntry* entry = m_drawList.begin(); entry != m_drawList.end(); entry++) { // name guessed
        VTable0x18(entry->m_transform);
        FUN_0047a410(&entry->m_face);
    }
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

// The last transform of the set, as the newer deque's back(): the end,
// one step back. name guessed
static inline METransformQuery End(ME3DMatrixSet& p_set) // name guessed
{
    METransformQuery it; // name guessed
    it.m_index = p_set.m_unk0x0c + p_set.m_unk0x10;
    it.m_set = &p_set;
    return it;
}

static inline const METransform& Back(ME3DMatrixSet& p_set) // name guessed
{
    METransformQuery it = End(p_set); // name guessed
    it.m_index--;
    return *it.Get();
}

// A projection as FUN_00478ce0 keeps it: the mode of m_projection, the near
// and far planes and the field of view (m_fovX in mode 1, m_unk0x40 in mode
// 0). names guessed
struct ME3DProjection { // SIZE 0x10, name guessed
    int m_mode;   // 0x00, name guessed
    float m_near; // 0x04, name guessed
    float m_far;  // 0x08, name guessed
    float m_fov;  // 0x0c, name guessed
};

DECOMP_SIZE_ASSERT(ME3DProjection, 0x10)

// The third set, m_unk0x3e4, is a deque of projections: the same layout as
// ME3DMatrixSet, 256 projections to a block (see METransformQuery::GetEntry).
// Declared here, not in me3dapi.h, where any new name shifts the menus'
// register choices (docs/COMPILER.md). name guessed
struct ME3DProjectionSet : public ME3DMatrixSet { // SIZE 0x14, name guessed
    // Adds p_projection at the end, as the newer deque's push_back. Not
    // decompiled yet. name guessed
    void FUN_0047b100(const ME3DProjection& p_projection); // 0x0047b100, name guessed
};

// The projection's floats are read through these: the exe copies them on
// the FPU. names guessed
static inline float GetNear(const ME3DAPI* p_api) { return p_api->m_near; }     // name guessed
static inline float GetFar(const ME3DAPI* p_api) { return p_api->m_far; }       // name guessed
static inline float GetFovX(const ME3DAPI* p_api) { return p_api->m_fovX; }     // name guessed
static inline float GetUnk0x40(const ME3DAPI* p_api) { return p_api->m_unk0x40; } // name guessed

// Keeps the projection in m_unk0x3e4, for FUN_00479090 to put it back.
// name guessed
static inline void KeepProjection(ME3DAPI* p_api) // name guessed
{
    ME3DProjection projection; // name guessed
    projection.m_mode = p_api->m_projection;
    projection.m_near = GetNear(p_api);
    projection.m_far = GetFar(p_api);
    if (projection.m_mode == 1) {
        projection.m_fov = GetFovX(p_api);
        ((ME3DProjectionSet&) p_api->m_unk0x3e4).FUN_0047b100(projection);
    }
    else if (projection.m_mode == 0) {
        projection.m_fov = GetUnk0x40(p_api);
        ((ME3DProjectionSet&) p_api->m_unk0x3e4).FUN_0047b100(projection);
    }
}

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

// The newer deque's iterator over the projections in m_unk0x3e4. Declared
// here for the same reason as ME3DProjectionSet. name guessed
struct ME3DProjectionIterator : public METransformQuery { // SIZE 0x08, name guessed
    ME3DProjectionIterator() {}
    ME3DProjectionIterator(unsigned int p_index, ME3DMatrixSet* p_set) // name guessed
    {
        m_index = p_index;
        m_set = p_set;
    }
    ME3DProjectionIterator operator-(int p_count) const;
};

DECOMP_SIZE_ASSERT(ME3DProjectionIterator, 0x08)

#pragma auto_inline(off) // FUN_00479090 calls it
// FUNCTION: GRACHTEN 0x0047b5a0
ME3DProjectionIterator ME3DProjectionIterator::operator-(int p_count) const
{
    ME3DProjectionIterator it = *this; // name guessed
    it.m_index -= p_count;
    return it;
}
#pragma auto_inline(on)

static inline ME3DProjectionIterator EndProjection(ME3DMatrixSet& p_set) // name guessed
{
    return ME3DProjectionIterator(p_set.m_unk0x0c + p_set.m_unk0x10, &p_set);
}

// The last projection kept, as the deque's back(). name guessed
static inline const ME3DProjection& LastProjection(ME3DMatrixSet& p_set) // name guessed
{
    return *(const ME3DProjection*) (EndProjection(p_set) - 1).GetEntry();
}

// The same, one step back from the end as Back does for the transforms.
// name guessed
static inline const ME3DProjection& BackProjection(ME3DMatrixSet& p_set) // name guessed
{
    ME3DProjectionIterator it = EndProjection(p_set); // name guessed
    it.m_index--;
    return *(const ME3DProjection*) it.GetEntry();
}

// Puts back the projection FUN_00478ce0 kept in m_unk0x3e4 and drops it.
// 90.39%: in the mode 0 branch the exe reads the near and far planes with
// operator- inlined (the end index stored, then one less); ours steps back
// by hand and stores it once. An inline operator- gets inlined everywhere
// here; the exe's mix looks like VC6's inline budget, but the shares do not
// fit this function's sites. names guessed
// FUNCTION: GRACHTEN 0x00479090
void ME3DAPI::FUN_00479090()
{
    if (m_unk0x3e4.m_unk0x10 != 0) {
        ME3DMatrixSet& projections = m_unk0x3e4; // name guessed
        if (LastProjection(projections).m_mode == 1) {
            VTable0x0c(LastProjection(projections).m_near, LastProjection(projections).m_far, LastProjection(projections).m_fov);
        }
        else if (LastProjection(projections).m_mode == 0) {
            VTable0x10(BackProjection(projections).m_near, BackProjection(projections).m_far, LastProjection(projections).m_fov);
        }
        PopBack(projections);
    }
}

#pragma auto_inline(off) // stubs: the originals are calls

// STUB: GRACHTEN 0x0047b100
void ME3DProjectionSet::FUN_0047b100(const ME3DProjection& p_projection) // name guessed
{
    // TODO
}
#pragma auto_inline(on)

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

// Sorts the entries from far to near with a bubble sort that runs both
// ways. name guessed
inline void BubbleSortDrawEntries(MEDrawEntry* p_first, MEDrawEntry* p_last)
{
    if (p_last - p_first > 1) {
        MEDrawEntry* low = p_first;   // name guessed
        MEDrawEntry* last = p_last - 1; // name guessed
        MEDrawEntry* high = last;                 // name guessed
        while (low < high) {
            MEDrawEntry* swapped = NULL; // name guessed
            MEDrawEntry* entry;          // name guessed
            for (entry = low; entry < high; entry++) {
                if (MEIsFarther(entry[1], entry[0])) {
                    SwapDrawEntries(entry[0], entry[1]);
                    swapped = entry;
                }
            }
            high = swapped;
            swapped = last;
            for (entry = high; entry > low; entry--) {
                if (MEIsFarther(entry[0], entry[-1])) {
                    SwapDrawEntries(entry[-1], entry[0]);
                    swapped = entry;
                }
            }
            low = swapped;
        }
    }
}

// 48.1%: in the original the inline budget runs out inside clear(), so it
// calls the entries' assignment (0x0047bf00) and destructor (0x0047c010) out
// of line; here both are inlined. Keeping the assignment out of line
// everywhere costs the draw list's insert (0x0047b5c0), which inlines it. The
// budget may close once FUN_0047a410 and the clip planes (0x004798f0) have
// bodies here: they are inline candidates after clear() in the original.
// Sets a perspective projection: draws the queued entries from far to near
// (sorted here by a bubble sort that runs both ways), empties the queue,
// keeps the distances and the horizontal angle p_fovX, works out the
// vertical angle from the viewport, and updates the clip planes.
// names guessed
// FUNCTION: GRACHTEN 0x00479240
void ME3DAPI::VTable0x0c(float p_near, float p_far, float p_fovX)
{
    BubbleSortDrawEntries(m_drawList.begin(), m_drawList.end()); // name guessed
    for (MEDrawEntry* entry = m_drawList.begin(); entry != m_drawList.end(); entry++) { // name guessed
        VTable0x18(entry->m_transform);
        FUN_0047a410(&entry->m_face);
    }
    m_drawList.clear();

    m_near = p_near;
    m_far = p_far;
    m_fovX = p_fovX;
    m_projection = 1;
    m_fovY = 2.0f * atan(tan(p_fovX * 0.5f) * ((float) (m_viewport.bottom - m_viewport.top) / (m_viewport.right - m_viewport.left)));
    UpdateClipPlanes();
}

// 47.7%: the same budget difference as slot 0x0c.
// Sets an orthographic projection: draws the queue as slot 0x0c does, keeps
// the distances and p_c, and the height of the view at 0x44. names guessed
// FUNCTION: GRACHTEN 0x004793f0
void ME3DAPI::VTable0x10(float p_near, float p_far, float p_c)
{
    BubbleSortDrawEntries(m_drawList.begin(), m_drawList.end()); // name guessed
    for (MEDrawEntry* entry = m_drawList.begin(); entry != m_drawList.end(); entry++) { // name guessed
        VTable0x18(entry->m_transform);
        FUN_0047a410(&entry->m_face);
    }
    m_drawList.clear();

    m_near = p_near;
    m_far = p_far;
    m_projection = 0;
    m_unk0x40 = p_c;
    m_unk0x44 = (float) (m_viewport.bottom - m_viewport.top) / (m_viewport.right - m_viewport.left) * p_c;
    UpdateClipPlanes();
}

// 75%: the original works out x before y and keeps half the height (and in
// the second branch the focal length) in a stack slot; ours does y first.
// FUNCTION: GRACHTEN 0x00479590
MEVector2 ME3DAPI::Project(const MEVector3& p_point)
{
    if (m_projection == 0) {
        float halfWidth = (m_viewport.right - m_viewport.left) * 0.5f;
        float halfHeight = (m_viewport.bottom - m_viewport.top) * 0.5f;
        float x = halfWidth + halfWidth * p_point.m_x / m_unk0x40;
        float y = halfHeight - halfHeight * p_point.m_y / m_unk0x44;
        return MEVector2(x, y);
    }
    float halfWidth = (m_viewport.right - m_viewport.left) * 0.5f;
    float focal = halfWidth / (float) tan(m_fovX * 0.5f);
    float x = halfWidth + focal * p_point.m_x / p_point.m_z;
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

// Draws with the transform of the next entry: it counts m_unk0x0c and
// m_unk0x10 of m_matrixSet up, takes transform number (count - 1) % 85 of
// array (count - 1) / 85, and hands it to slot 0x18. Then it counts
// m_unk0x10 down and forgets m_unk0x0c when it reaches zero. names guessed
// FUNCTION: GRACHTEN 0x00479870
void ME3DAPI::FUN_00479870()
{
    ME3DMatrixSet* set = &m_matrixSet;
    if (set->m_unk0x10 != 0) {
        unsigned int total = set->m_unk0x0c + set->m_unk0x10;
        unsigned int array = (total - 1) / 85;
        unsigned int index = (total - 1) - array * 85;
        if (set->m_count <= array) {
            array -= set->m_count;
        }
        VTable0x18(set->m_arrays[array][index]);
        if (set->m_unk0x10 != 0) {
            set->m_unk0x10 = set->m_unk0x10 - 1;
            if (set->m_unk0x10 == 0) {
                set->m_unk0x0c = set->m_unk0x10;
            }
        }
    }
}

// FUNCTION: GRACHTEN 0x00479d40
bool ME3DAPI::VTable0x38()
{
    return true;
}

// The far-to-near draw of slot 0x08 (0x00478b70) without the viewport: it
// empties the draw list, zeroes the 0x04 field of every entry in the two
// lists at 0x40c and 0x41c, and returns true. The three-argument sort and the
// out-of-line element destroy come from the newer STL the original was built
// with, the mismatch that caps VTable0x08 too.
// FUNCTION: GRACHTEN 0x00479d50
bool ME3DAPI::VTable0x3c()
{
    std::sort(m_drawList.begin(), m_drawList.end(), MEIsFarther);
    for (MEDrawEntry* entry = m_drawList.begin(); entry != m_drawList.end(); entry++) {
        VTable0x18(entry->m_transform);
        FUN_0047a410(&entry->m_face);
    }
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

// A face whose material blends is kept for later: slot 0x08 draws the list
// far to near. Every other face is drawn now. names guessed
// FUNCTION: GRACHTEN 0x0047a170
void ME3DAPI::DrawFace(MEFace* p_face)
{
    if (FaceMaterial(p_face) != NULL && FaceMaterial(p_face)->GetUnk0x28Kind()) {
        m_drawList.push_back(MEDrawEntry());
        m_drawList.back().m_face = *p_face;
        m_drawList.back().m_transform = m_unk0x330;
        m_drawList.back().m_position = m_unk0x330.TransformPoint(p_face->GetCenter());
    }
    else {
        FUN_0047a410(p_face);
    }
}

// The draw list's out-of-line destroy (0x0047b300) and the vector's own
// destructor call this; auto_inline keeps those calls calls, as the exe has
// them. name guessed
#pragma auto_inline(off)
// FUNCTION: GRACHTEN 0x0047a310
MEDrawEntry::~MEDrawEntry()
{
}
#pragma auto_inline(on)

// FUNCTION: GRACHTEN 0x0047a320
MEFace& MEFace::operator=(const MEFace& p_other)
{
    m_unk0x00 = p_other.m_unk0x00;
    m_unk0x04 = p_other.m_unk0x04;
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
        DrawLines(normals.m_vertices, (MEIndexList*) (MEVertexIndexBuffer*) normals.m_indices, normals.m_vertexStart, normals.GetVertexCount(), normals.m_start, normals.GetIndexCount());
    }
    if (m_unk0x3a0 == 0 && !p_face->m_unk0x00) {
        MEFace wire = p_face->GetWireLines(); // name guessed
        DrawLines(wire.m_vertices, (MEIndexList*) (MEVertexIndexBuffer*) wire.m_indices, wire.m_vertexStart, wire.GetVertexCount(), wire.m_start, wire.GetIndexCount());
    }
    else if (p_face->m_unk0x00) {
        DrawLines(p_face->m_vertices, (MEIndexList*) (MEVertexIndexBuffer*) p_face->m_indices, p_face->m_vertexStart, p_face->GetVertexCount(), p_face->m_start, p_face->GetIndexCount());
    }
    else {
        DrawTriangles(p_face->m_vertices, (MEIndexList*) (MEVertexIndexBuffer*) p_face->m_indices, p_face->m_vertexStart, p_face->GetVertexCount(), p_face->m_start, p_face->GetIndexCount());
    }
}

// The order of slot 0x08's std::sort: the entry farther from the camera comes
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

// 49.0%: draws the queued entries from far to near and empties the queue; the
// overrides of slot 0x14 start with it. The original inlines the first
// MEIsFarther of the sort and calls the second, and calls the entries'
// assignment and destructor in clear(): inline budget, as in slot 0x0c.
// name guessed
// FUNCTION: GRACHTEN 0x0047a7d0
void ME3DAPI::FUN_0047a7d0()
{
    BubbleSortDrawEntries(m_drawList.begin(), m_drawList.end());
    for (MEDrawEntry* entry = m_drawList.begin(); entry != m_drawList.end(); entry++) { // name guessed
        VTable0x18(entry->m_transform);
        FUN_0047a410(&entry->m_face);
    }
    m_drawList.clear();
}

#pragma auto_inline(off) // a stub: the original's body is too big to inline
// STUB: GRACHTEN 0x0047a9d0
void ME3DAPI::FUN_0047a9d0(MEFace* p_face, int p_vertexCount, int p_indexCount, undefined4 p_unk) // name guessed
{
    // TODO
}
#pragma auto_inline(on)

// FUNCTION: GRACHTEN 0x0047ad60
void ME3DAPI::DrawFaceOnce(MEFace* p_face)
{
    p_face->m_vertices->VTable0x10();
    DrawFace(p_face);
    p_face->m_vertices = NULL;
    p_face->m_indices = NULL;
}

int* CopyInts(int* p_first, int* p_last, int* p_dest); // 0x0047bd20, name guessed

// Moves the blocks to a map with p_count more entries, keeping them in place
// around the first one. name guessed
static inline void GrowMap(ME3DMatrixSet& p_set, unsigned int p_count) // name guessed
{
    if (0x101010 - p_set.m_count < p_count) {
        // The game throws length_error("deque<T> too long") here; as in
        // library/deque.h, the library's string _Xlen stands in.
        std::_Xlen();
    }
    unsigned int inc = p_set.m_count / 2; // name guessed
    if (inc < 8) {
        inc = 8;
    }
    if (p_count < inc && p_set.m_count <= 0x101010 - inc) {
        p_count = inc;
    }
    unsigned int first = p_set.m_unk0x0c / 85; // name guessed: the block of the first transform
    METransform** map = std::_Allocate((ptrdiff_t) (p_set.m_count + p_count), (METransform**) NULL); // name guessed
    int* it = CopyInts((int*) (p_set.m_arrays + first), (int*) (p_set.m_arrays + p_set.m_count), (int*) (map + first)); // name guessed
    if (first <= p_count) {
        it = CopyInts((int*) p_set.m_arrays, (int*) (p_set.m_arrays + first), it);
        std::fill_n(it, p_count - first, 0);
        std::fill_n((int*) map, first, 0);
    }
    else {
        CopyInts((int*) p_set.m_arrays, (int*) (p_set.m_arrays + p_count), it);
        it = CopyInts((int*) (p_set.m_arrays + p_count), (int*) (p_set.m_arrays + first), (int*) map);
        std::fill_n(it, p_count, 0);
    }
    delete p_set.m_arrays;
    p_set.m_arrays = map;
    p_set.m_count += p_count;
}

// The array that holds transform number p_offset of the set, and its place
// in that array: 85 transforms to an array, the array number wrapping once
// by the set's count. names guessed
static inline unsigned int ArrayOf(const ME3DMatrixSet& p_set, unsigned int p_offset) // name guessed
{
    unsigned int array = p_offset / 85; // name guessed
    if (p_set.m_count <= array) {
        array -= p_set.m_count;
    }
    return array;
}

static inline unsigned int EntryOf(unsigned int p_offset) // name guessed
{
    return p_offset % 85;
}

// Adds p_transform at the end, as the game's newer std::deque does it (see
// library/deque.h): 85 transforms to a block. The map grows inside, by half
// the map and at least 8 blocks, keeping the blocks in place around the
// first one. The two small helpers above give GrowMap the share at which VC6
// inlines the first copy and the first fill and calls the rest, as the exe
// does. 62.5%: the _Xlen stand-in for the throw (the offset is then read
// again after it) and the sign check of the map allocation, which the exe
// makes on the byte count. The exe keeps the function out of line, so
// FUN_00479850 calls it. names guessed
#pragma auto_inline(off)
// FUNCTION: GRACHTEN 0x0047aee0
void ME3DMatrixSet::FUN_0047aee0(METransform& p_transform) // name guessed
{
    if ((m_unk0x0c + m_unk0x10) % 85 == 0 && m_count <= (m_unk0x10 + 85) / 85) {
        GrowMap(*this, 1);
    }
    unsigned int offset = m_unk0x0c + m_unk0x10; // name guessed
    unsigned int array = ArrayOf(*this, offset); // name guessed
    if (m_arrays[array] == NULL) {
        m_arrays[array] = std::_Allocate((ptrdiff_t) 85, (METransform*) NULL);
    }
    ++m_unk0x10;
    std::_Construct(m_arrays[array] + EntryOf(offset), p_transform);
}
#pragma auto_inline(on)

// The draw list's out-of-line element destroy: the original exe's newer STL
// keeps this loop out of line (its callers pass the list in ecx), where VC6
// SP4's inlines it into clear() and ~vector(). Unused here; the destructor's
// auto_inline(off) above is what keeps the call a call. name guessed
// FUNCTION: GRACHTEN 0x0047b300
void ME3DAPI::DestroyDrawEntries(MEDrawEntry* p_first, MEDrawEntry* p_last) // name guessed
{
    for (; p_first != p_last; p_first++) {
        p_first->~MEDrawEntry();
    }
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
        delete m_arrays[count];
    }
    delete m_arrays;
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
    unsigned int array = m_index / 85;          // name guessed: 85 transforms per array
    unsigned int offset = m_index - array * 85; // name guessed: the transform in the array
    if (m_set->m_count <= array) {
        array -= m_set->m_count;
    }
    return m_set->m_arrays[array] + offset;
}
#pragma auto_inline(on)

// The same query as Get for sets whose arrays hold 256 entries of 16 bytes
// each: the newer deque iterator's operator* for the projections in
// m_unk0x3e4 (FUN_00479090). name guessed
#pragma auto_inline(off) // FUN_00479090 calls it
// FUNCTION: GRACHTEN 0x0047b570
const char* METransformQuery::GetEntry() const // name guessed
{
    unsigned int array = m_index >> 8;          // name guessed: 256 entries per array
    unsigned int entry = m_index - (array << 8); // name guessed: the entry in the array
    if (m_set->m_count <= array) {
        array -= m_set->m_count;
    }
    return (const char*)m_set->m_arrays[array] + entry * 16; // name guessed: 16 bytes per entry
}
#pragma auto_inline(on)

// Sorts the queued entries from far to near: bubble passes forward and back,
// each only as far as the last swap of the pass before. names guessed
// FUNCTION: GRACHTEN 0x0047bc70
void SortDrawEntries(MEDrawEntry* p_first, MEDrawEntry* p_last, bool (*p_compare)(const MEDrawEntry&, const MEDrawEntry&)) // name guessed
{
    if (p_last - p_first <= 1) {
        return;
    }
    MEDrawEntry* last = p_last - 1; // name guessed
    MEDrawEntry* high = p_last - 1; // name guessed
    while (p_first < high) {
        MEDrawEntry* swap = NULL; // name guessed
        MEDrawEntry* it;          // name guessed
        for (it = p_first; it < high; it++) {
            if (p_compare(it[1], it[0])) {
                SwapDrawEntries(it[0], it[1]);
                swap = it;
            }
        }
        high = swap;
        swap = last;
        for (it = high; it > p_first; it--) {
            if (p_compare(it[0], it[-1])) {
                SwapDrawEntries(it[-1], it[0]);
                swap = it;
            }
        }
        p_first = swap;
    }
}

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

// std::fill_n over dwords, out of line after CopyInts: the matrix set's
// code (0x0047aee0, 0x0047b100) and the deque's map growth call it. This
// pointer makes VC6 emit the copy here until they are decompiled. The
// element type is a guess, as for CopyInts. name guessed
static void (*g_fillInts)(int*, unsigned int, const int&) = &std::fill_n<int*, unsigned int, int>;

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

// 21.21%: the original is the compiler's, with MEFace's assignment inlined;
// ours calls MEFace::operator= (0x0047a320). Declaring it out of line is what
// makes ME3DAPI::VTable0x08 call it instead of inlining it, as the original
// does.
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
// 49.8%: the exe inlines the copy's destructor (it calls ~MEFace at the end),
// ours calls ~MEDrawEntry, which auto_inline(off) keeps out of line for the
// draw list. That inline site is the fourth one in the exe's budget: with it,
// MEFace's members are copied and assigned through calls (0x0047c280,
// 0x00477870) and the position through 0x00419e20, as in the exe.
#pragma auto_inline(off) // the sort calls it
// FUNCTION: GRACHTEN 0x0047c050
void SwapDrawEntries(MEDrawEntry& p_a, MEDrawEntry& p_b) // name guessed
{
    MEDrawEntry entry = p_a; // name guessed
    p_a = p_b;
    p_b = entry;
}
#pragma auto_inline(on)

// FUNCTION: GRACHTEN 0x0047c4c0
MEPlane::MEPlane(const MEVector3& p_point, const MEVector3& p_normal) : m_normal(0.0f, 0.0f, 0.0f)
{
    m_normal = p_normal;
    m_distance = p_point.m_z * p_normal.m_z + p_point.m_y * p_normal.m_y + p_point.m_x * p_normal.m_x;
}

// DrawFace (0x0047a170, a stub so far) adds its entry to m_drawList; the exe
// keeps that list's insert (0x0047b5c0) and the entry's copy (0x0047be40)
// out of line. This unused function inserts into the list, so that the build
// emits them; remove it once DrawFace
// is decompiled. name guessed
#pragma inline_depth(0)
void FUN_draw_list_holder(std::vector<MEDrawEntry>& p_list, const MEDrawEntry& p_entry) // name guessed
{
    p_list.insert(p_list.end(), 2, p_entry);
}
#pragma inline_depth()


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
