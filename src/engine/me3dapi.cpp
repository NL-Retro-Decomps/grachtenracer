/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
#include <math.h>
#include <afxwin.h>
#include <algorithm>

#include "engine/me3dapi.h"
#include "engine/meround.h"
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
// the exe retains the loop and calls _Destroy in SetViewport and EndScene.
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
// 0x004ecfe0.
// FUNCTION: GRACHTEN 0x0042c860
float DegToRad(float p_degrees)
{
    return p_degrees * 0.017453292f;
}

// The centre of the viewport, written to p_out and returned; the level
// editor's picking (0x0042ad20) unprojects around it.
// FUNCTION: GRACHTEN 0x0042c8a0
MEVector2* ME3DAPI::GetViewportCenter(MEVector2* p_out)
{
    float centerY = (m_viewport.bottom + m_viewport.top) / 2;
    int centerX = (m_viewport.right + m_viewport.left) / 2;
    p_out->m_x = centerX;
    p_out->m_y = centerY;
    return p_out;
}

// FUNCTION: GRACHTEN 0x0042c8e0
METransform* ME3DAPI::GetCameraTransform()
{
    return &m_cameraTransform;
}

// FUNCTION: GRACHTEN 0x0042c8f0
MEFog* ME3DAPI::GetFog()
{
    return &m_fog;
}

// The camera's position: the translation of the inverted view matrix at 0x300.
// FUNCTION: GRACHTEN 0x004580f0
MEVector3 ME3DAPI::GetCameraPosition()
{
    return m_cameraTransform.GetPosition();
}

inline ME3DMatrixSet::ME3DMatrixSet()
    : m_allocator(std::allocator<void>()), m_arrays(NULL), m_count(0), m_first(0), m_size(0)
{
}

// Drop the last transform or projection as in deque::pop_back.
static inline void PopBack(ME3DMatrixSet& p_set)
{
    if (p_set.m_size != 0 && --p_set.m_size == 0) {
        p_set.m_first = 0;
    }
}

ME3DMatrixSet::~ME3DMatrixSet()
{
    while (m_size != 0) {
        PopBack(*this);
    }
    FreeArrays();
}

// Keeps the window, its size and settings, takes the window's device
// context and becomes the current 3D API. With p_unk0x18 the size comes from
// the window itself.
// FUNCTION: GRACHTEN 0x004784a0
ME3DAPI::ME3DAPI(HWND p_hwnd, int p_width, int p_height, bool p_windowed, int p_depth)
    : m_ok(true), m_hwnd(p_hwnd), m_width(p_width), m_height(p_height), m_bitDepth(p_depth),
      m_windowed(p_windowed), m_maxTextureWidth(256), m_maxTextureHeight(256), m_targetDC(NULL), m_drawMode(2),
      m_fog(0), m_noMipMapping(false), m_drawNormals(false)
{
    m_hdc = ::GetDC(m_hwnd);
    if (m_windowed) {
        RECT rect;
        GetClientRect(m_hwnd, &rect);
        m_width = rect.right - rect.left;
        m_height = rect.bottom - rect.top;
    }
    g_3dAPI = this;
}

// The overrides call SetView themselves. This one also inlines the draw
// list flush before replacing the camera transform.
// FUNCTION: GRACHTEN 0x004786c0
void ME3DAPI::SetViewTransform(const METransform& p_view)
{
    SetView(p_view);
}

// FUNCTION: GRACHTEN 0x00478950
void ME3DAPI::SetTargetDC(HDC p_dc)
{
    m_targetDC = p_dc;
}

// Gives the device context back; the members free the draw list, the two
// entry lists and the three matrix sets.
// FUNCTION: GRACHTEN 0x00478980
ME3DAPI::~ME3DAPI()
{
    ::ReleaseDC(m_hwnd, m_hdc);
    g_3dAPI = NULL;
}

// FUNCTION: GRACHTEN 0x00478b30
void ME3DAPI::UpdateSize()
{
    if (m_windowed) {
        RECT rect;
        GetClientRect(m_hwnd, &rect);
        m_width = rect.right - rect.left;
        m_height = rect.bottom - rect.top;
    }
}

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
void SwapDrawEntries(MEDrawEntry& p_a, MEDrawEntry& p_b);
typedef bool (*MEDrawCompare)(const MEDrawEntry&, const MEDrawEntry&);
void SortDrawEntries(MEDrawEntry* p_first, MEDrawEntry* p_last, MEDrawCompare p_compare);

// Erasing the full range in a view or projection setter inlines the
// vector's destruction loop.
static inline void EraseDrawEntries(std::vector<MEDrawEntry>& p_list)
{
    p_list.erase(p_list.begin(), p_list.end());
}

static inline void DrawEntries(ME3DAPI* p_api)
{
    for (MEDrawEntry* entry = p_api->m_drawList.begin(); entry != p_api->m_drawList.end(); entry++) {
        p_api->SetModelTransform(entry->m_transform);
        p_api->DrawFaceNow(&entry->m_face);
    }
}

// Draws the queued entries from far to near, empties the queue and sets the
// viewport: the whole screen without p_viewport, kept inside the screen.
// FUNCTION: GRACHTEN 0x00478b70
void ME3DAPI::SetViewport(const RECT* p_viewport)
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
void ME3DAPI::ClearBuffers()
{
    for (int i = 0; i < 2; i++) {
        BeginScene();
        Clear(g_colorBlack);
        EndScene();
        Flip();
    }
}

// The position used to look up a matrix or a projection.
struct METransformQuery { // SIZE 0x08
    const METransform& operator*() const
    {
        unsigned int array = m_index / 85;          // 85 transforms per array
        unsigned int offset = m_index - array * 85; // the transform in the array
        if (m_set->m_count <= array) {
            array -= m_set->m_count;
        }
        return m_set->m_arrays[array][offset];
    }

    const METransform* Get() const; // 0x0047b530
    const char* GetEntry() const;   // 0x0047b570

    unsigned int m_index; // 0x00
    ME3DMatrixSet* m_set; // 0x04
};

DECOMP_SIZE_ASSERT(METransformQuery, 0x08)

// Keeping the iterator arithmetic in a derived class makes VC6 inline
// just the last two subtractions in RestoreProjection, as in the original.
struct ME3DStackIterator : public METransformQuery { // SIZE 0x08
    ME3DStackIterator(unsigned int p_index, ME3DMatrixSet* p_set)
    {
        m_index = p_index;
        m_set = p_set;
    }

    ME3DStackIterator operator-(int p_count) const; // 0x0047b5a0
};

DECOMP_SIZE_ASSERT(ME3DStackIterator, 0x08)

// The last transform of the set, as the newer deque's back(): the end,
// one step back.
static inline ME3DStackIterator End(ME3DMatrixSet& p_set)
{
    return ME3DStackIterator(p_set.m_size + p_set.m_first, &p_set);
}

static inline const METransform& Back(ME3DMatrixSet& p_set)
{
    return *(End(p_set) - 1).Get();
}

static inline ME3DMatrixSet& ProjectionSet(ME3DAPI* p_api)
{
    return p_api->m_projectionStack;
}

// The projection's floats are read through these: the exe copies them on
// the FPU.
static inline float GetNear(const ME3DAPI* p_api) { return p_api->m_near; }
static inline float GetFar(const ME3DAPI* p_api) { return p_api->m_far; }
static inline float GetFovX(const ME3DAPI* p_api) { return p_api->m_fovX; }
static inline float GetHalfWidth(const ME3DAPI* p_api) { return p_api->m_halfWidth; }

void __fastcall KeepProjection(ME3DAPI* p_api); // defined at its address, below.

// FUNCTION: GRACHTEN 0x00478ce0
void ME3DAPI::SetScreenSpace(bool p_on, bool p_aspect)
{
    if (p_on) {
        METransform view;
        float y;
        if (p_aspect) {
            y = -((float) (m_viewport.bottom - m_viewport.top) / (m_viewport.right - m_viewport.left));
        }
        else {
            y = -1.0f;
        }
        view = METransform(1.0f, y, 1.0f);
        view.SetPosition(MEVector3(-0.5f, (float) (m_viewport.bottom - m_viewport.top) / (m_viewport.right - m_viewport.left) * 0.5f, 0.5f));

        KeepProjection(g_3dAPI);
        g_3dAPI->m_viewStack.AddTransform(g_3dAPI->m_viewTransform);
        g_3dAPI->m_modelStack.AddTransform(g_3dAPI->m_modelTransform);
        g_3dAPI->SetOrthographic(0.0f, 1.0f, 0.5f);
        g_3dAPI->SetViewTransform(view);
        g_3dAPI->SetModelTransform(METransform());
    }
    else {
        g_3dAPI->RestoreProjection();
        ME3DAPI* api = g_3dAPI;
        if (api->m_viewStack.m_size != 0) {
            api->SetViewTransform(Back(api->m_viewStack));
            PopBack(api->m_viewStack);
        }
        api = g_3dAPI;
        if (api->m_modelStack.m_size != 0) {
            api->SetModelTransform(Back(api->m_modelStack));
            PopBack(api->m_modelStack);
        }
    }
}

// FUNCTION: GRACHTEN 0x00478f30
void ME3DAPI::Initialize()
{
    SetViewport(0);
    UpdateSize();
    ClearBuffers();
    MELoadAllTextures();
    MERestoreVertexBuffers();
}

// FUNCTION: GRACHTEN 0x00478f60
void ME3DAPI::Shutdown()
{
    m_vertexPool.clear();
    m_indexPool.clear();
    MESaveVertexBuffers();
    MEReleaseAllTextures();
}

static inline const ME3DProjection& LastProjection(ME3DMatrixSet& p_set)
{
    return *(const ME3DProjection*) (End(p_set) - 1).GetEntry();
}

// Keeps the projection in m_projectionStack, for RestoreProjection to put it back.
// The original passes the API in ecx, as a member function would.
// FUNCTION: GRACHTEN 0x00479030
void __fastcall KeepProjection(ME3DAPI* p_api)
{
    ME3DProjection projection;
    projection.m_mode = p_api->m_projection;
    projection.m_near = GetNear(p_api);
    projection.m_far = GetFar(p_api);
    if (projection.m_mode == 1) {
        projection.m_fov = GetFovX(p_api);
        ProjectionSet(p_api).AddProjection(projection);
    }
    else if (projection.m_mode == 0) {
        projection.m_fov = GetHalfWidth(p_api);
        ProjectionSet(p_api).AddProjection(projection);
    }
}

// Restore the projection saved by KeepProjection and remove it from the
// stack. The original looks up the last entry for each field.
#pragma auto_inline(off)
// FUNCTION: GRACHTEN 0x00479090
void ME3DAPI::RestoreProjection()
{
    if (m_projectionStack.m_size != 0) {
        if (LastProjection(ProjectionSet(this)).m_mode == 1) {
            SetPerspective(LastProjection(ProjectionSet(this)).m_near,
                       LastProjection(ProjectionSet(this)).m_far,
                       LastProjection(ProjectionSet(this)).m_fov);
        }
        else if (LastProjection(ProjectionSet(this)).m_mode == 0) {
            SetOrthographic(LastProjection(ProjectionSet(this)).m_near,
                       LastProjection(ProjectionSet(this)).m_far,
                       LastProjection(ProjectionSet(this)).m_fov);
        }
        PopBack(ProjectionSet(this));
    }
}
#pragma auto_inline(on)

// The forward pass during a view change expands MEIsFarther, keeping the
// first camera position in a local and calling the vector operations.
#pragma inline_depth(0)
static inline bool FartherFromView(const MEDrawEntry& p_a, const MEDrawEntry& p_b)
{
    MEVector3 position = g_3dAPI->m_cameraTransform.GetTranslation();
    float distance = p_a.m_position.Difference(position).LengthSquared();
    return distance > p_b.m_position.Difference(g_3dAPI->GetCameraPosition()).LengthSquared();
}
#pragma inline_depth()

// Each pass stops at the last swap of the previous pass. Both comparisons
// order the entries from far to near. Only the forward one is expanded
// during a view change.
static inline void BubbleSortDrawEntries(MEDrawEntry* p_first, MEDrawEntry* p_last,
                                         MEDrawCompare p_forward, MEDrawCompare p_backward)
{
    if (p_last - p_first > 1) {
        MEDrawEntry* low = p_first;
        MEDrawEntry* last = p_last - 1;
        MEDrawEntry* high = p_last - 1;
        while (low < high) {
            MEDrawEntry* swapped = NULL;
            MEDrawEntry* entry;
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
// with a zero flag in both projection setters.
static inline void ClearDrawList(ME3DAPI* p_api)
{
    EraseDrawEntries(p_api->m_drawList);
}

static inline void DrawSortedEntries(ME3DAPI* p_api)
{
    DrawEntries(p_api);
    ClearDrawList(p_api);
}

static inline void FlushDrawList(ME3DAPI* p_api)
{
    BubbleSortDrawEntries(p_api->m_drawList.begin(), p_api->m_drawList.end(), MEIsFarther, MEIsFarther);
    DrawSortedEntries(p_api);
}

// Sets a perspective projection: draws the queued entries from far to near
// (sorted here by a bubble sort that runs both ways), empties the queue,
// keeps the distances and the horizontal angle p_fovX, works out the
// vertical angle from the viewport, and updates the clip planes.
// FUNCTION: GRACHTEN 0x00479240
void ME3DAPI::SetPerspective(float p_near, float p_far, float p_fovX)
{
    FlushDrawList(this);

    m_near = p_near;
    m_far = p_far;
    m_projection = 1;
    m_fovX = p_fovX;
    m_fovY = 2.0f * atan(tan(p_fovX * 0.5f) * ((float) (m_viewport.bottom - m_viewport.top) / (m_viewport.right - m_viewport.left)));
    UpdateClipPlanes();
}

// Sets an orthographic projection: draws the queue as SetPerspective does, keeps
// the distances, half the width of the view and half its height.
// FUNCTION: GRACHTEN 0x004793f0
void ME3DAPI::SetOrthographic(float p_near, float p_far, float p_halfWidth)
{
    FlushDrawList(this);

    m_near = p_near;
    m_far = p_far;
    m_projection = 0;
    m_halfWidth = p_halfWidth;
    m_halfHeight = (float) (m_viewport.bottom - m_viewport.top) / (m_viewport.right - m_viewport.left) * p_halfWidth;
    UpdateClipPlanes();
}

// Project a camera-space point onto the viewport.
// FUNCTION: GRACHTEN 0x00479590
MEVector2 ME3DAPI::Project(const MEVector3& p_point)
{
    if (m_projection == 0) {
        float halfWidth = (m_viewport.right - m_viewport.left) * 0.5f;
        float halfHeight = (m_viewport.bottom - m_viewport.top) * 0.5f;
        const float& x = halfWidth + halfWidth * p_point.m_x / m_halfWidth;
        float y = halfHeight - halfHeight * p_point.m_y / m_halfHeight;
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
    int halfWidth = (m_viewport.right - m_viewport.left) / 2;
    int halfHeight = (m_viewport.bottom - m_viewport.top) / 2;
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

    MELine line;
    if (m_projection == 0) {
        line.m_origin = MEVector3(p_x * m_halfWidth / halfWidth, p_y * m_halfHeight / halfHeight, 0.0f);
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
void ME3DAPI::PushModelTransform()
{
    m_modelStack.AddTransform(m_modelTransform);
}

// Restore the last model transform saved by PushModelTransform and pop it.
// FUNCTION: GRACHTEN 0x00479870
void ME3DAPI::PopModelTransform()
{
    if (m_modelStack.m_size != 0) {
        SetModelTransform(*(End(m_modelStack) - 1));
        PopBack(m_modelStack);
    }
}

// The planes of the view volume: the sides through the corners of the
// viewport, seen from the eye in a perspective projection and straight on in
// an orthographic one, then the near and the far plane. m_worldClipPlanes gets them
// turned by the camera.
// The corner vectors are built in the original's one class: an inline zeroing
// default constructor, used as the view corner's normal. The unused locals
// are inline-budget ballast: they vanish, but VC6 counts their IL, and they
// leave the exe's inlined/called constructor cut-off where it is.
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
// vector types being plain floats.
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
    float halfWidth = (m_viewport.right - m_viewport.left) * 0.5f;
    float halfHeight = (m_viewport.bottom - m_viewport.top) * 0.5f;
    float distance = halfWidth / tan(m_fovX * 0.5f);
    if (m_projection == 1) {
        MEPolygon corners;
        corners.m_count = 0;
        corners.AddVertex((const MEVertex&) (const CViewCorner&) CViewCorner(CViewVector(-halfWidth, -halfHeight, distance)));
        corners.AddVertex((const MEVertex&) (const CViewCorner&) CViewCorner(CViewVector(-halfWidth, halfHeight, distance)));
        corners.AddVertex((const MEVertex&) (const CViewCorner&) CViewCorner(CViewVector(halfWidth, halfHeight, distance)));
        corners.AddVertex((const MEVertex&) (const CViewCorner&) CViewCorner(CViewVector(halfWidth, -halfHeight, distance)));
        m_clipPlanes = MEPlaneList(corners, true);
    }
    else {
        MEPolygon corners;
        corners.m_count = 0;
        corners.AddVertex((const MEVertex&) (const CViewCorner&) CViewCorner(CViewVector(-m_halfWidth, -m_halfHeight, 0.0f)));
        corners.AddVertex((const MEVertex&) (const CViewCorner&) CViewCorner(CViewVector(-m_halfWidth, m_halfHeight, 0.0f)));
        corners.AddVertex((const MEVertex&) (const CViewCorner&) CViewCorner(CViewVector(m_halfWidth, m_halfHeight, 0.0f)));
        corners.AddVertex((const MEVertex&) (const CViewCorner&) CViewCorner(CViewVector(m_halfWidth, -m_halfHeight, 0.0f)));
        m_clipPlanes = MEPlaneList(corners, false);
    }
    m_clipPlanes.Add(MEPlane((const MEVector3&) (const CThreeDwords&) CThreeDwords(0.0f, 0.0f, m_near), MEVector3(0.0f, 0.0f, 1.0f)));
    m_clipPlanes.Add(MEPlane(MEVector3(0.0f, 0.0f, m_far), (const MEVector3&) (const CThreeDwords&) CThreeDwords(0.0f, 0.0f, -1.0f)));
    m_worldClipPlanes = m_clipPlanes;
    m_worldClipPlanes.Transform(m_cameraTransform);
}
#pragma inline_depth()

// FUNCTION: GRACHTEN 0x00479d40
bool ME3DAPI::BeginScene()
{
    return true;
}

// The far-to-near draw of SetViewport (0x00478b70) without the viewport: it
// empties the draw list, zeroes the 0x04 field of every entry in the two
// lists at 0x40c and 0x41c, and returns true.
// FUNCTION: GRACHTEN 0x00479d50
bool ME3DAPI::EndScene()
{
    SortDrawEntries(m_drawList.begin(), m_drawList.end(), MEIsFarther);
    DrawEntries(this);
    m_drawList.clear();
    for (MERefEntry* ref = m_vertexPool.begin(); ref != m_vertexPool.end(); ref++) {
        ref->m_used = 0;
    }
    for (MERefEntry2* ref2 = m_indexPool.begin(); ref2 != m_indexPool.end(); ref2++) {
        ref2->m_used = 0;
    }
    return true;
}

// FUNCTION: GRACHTEN 0x00479e30
void ME3DAPI::SetFog(const MEFog& p_fog)
{
    m_fog = p_fog;
    if (m_fog.m_end < m_fog.m_start) {
        std::swap(m_fog.m_start, m_fog.m_end);
    }
    if (m_fog.m_start < 0.01f) {
        m_fog.m_start = 0.01f;
    }
    else if (m_fog.m_start > 0.99f) {
        m_fog.m_start = 0.99f;
    }
    if (m_fog.m_end < 0.01f) {
        m_fog.m_end = 0.01f;
    }
    else if (m_fog.m_end > 0.99f) {
        m_fog.m_end = 0.99f;
    }
}

// FUNCTION: GRACHTEN 0x00479ef0
void ME3DAPI::FillRectangle(const MEVector2& p_min, const MEVector2& p_max, const MEColor& p_color)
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
inline MEMaterial* FaceMaterial(MEFace* p_face)
{
    return (MEMaterial*) (MEFaceMaterial*) p_face->m_material;
}

static inline const METransform& GetModelTransform(const ME3DAPI* p_api)
{
    return p_api->m_modelTransform;
}

// A face whose material blends is kept for later: SetViewport draws the list
// far to near. Every other face is drawn now.
// FUNCTION: GRACHTEN 0x0047a170
void ME3DAPI::DrawFace(MEFace* p_face)
{
    if (FaceMaterial(p_face) != NULL && FaceMaterial(p_face)->GetBlendMode()) {
        m_drawList.push_back(MEDrawEntry());
        m_drawList.back().m_face = *p_face;
        m_drawList.back().m_transform = GetModelTransform(this);
        m_drawList.back().m_position = GetModelTransform(this).TransformPoint(p_face->GetCenter());
    }
    else {
        DrawFaceNow(p_face);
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
    m_isLines = p_other.m_isLines;
#pragma inline_depth(2) // SwapDrawEntries calls the assignment. DrawFace expands it.
    m_material.Assign(p_other.m_material);
#pragma inline_depth()
    m_vertices = p_other.m_vertices;
    m_vertexStart = p_other.m_vertexStart;
    m_vertexCount = p_other.m_vertexCount;
    m_indices = p_other.m_indices;
    m_start = p_other.m_start;
    m_count = p_other.m_count;
    m_hasCenter = p_other.m_hasCenter;
    m_center = p_other.m_center;
    return *this;
}

// The part of a buffer from its first entry up to its end. The original's
// source is not known, but its code works the index count out through two
// members like these: with plain ints VC6 picks other registers.
struct MEBufferRange {
    MEBufferRange(int p_start, int p_end) : m_start(p_start), m_end(p_end) {}
    int GetCount() const { return m_end - m_start; }

    int m_start; // 0x00
    int m_end;   // 0x04
};

// Draws a temporary face of lines.
static inline void DrawFaceLines(ME3DAPI* p_api, const MEFace& p_face)
{
    p_api->DrawLines(
        p_face.m_vertices, (MEIndexList*) (MEVertexIndexBuffer*) p_face.m_indices, p_face.m_vertexStart, p_face.GetVertexCount(), p_face.m_start,
        p_face.m_count > 0 ? p_face.m_count : MEBufferRange(p_face.m_start, p_face.m_indices->m_count).GetCount()
    );
}

// Sets the render state from the face's material, or the defaults without
// one, and draws the face: its normals too when m_drawNormals is set, as lines in
// wire mode (m_drawMode is 0), else as lines or triangles.
// FUNCTION: GRACHTEN 0x0047a410
void ME3DAPI::DrawFaceNow(MEFace* p_face)
{
    if (p_face->m_vertices == NULL || p_face->m_vertices->m_count <= 0 || p_face->m_indices == NULL || p_face->m_indices->m_count <= 0) {
        return;
    }
    if (FaceMaterial(p_face) != NULL) {
        SetCullMode(FaceMaterial(p_face)->m_winding);
        SetTexture(m_drawMode == 2 ? (METexture*) (MEReferencable*) FaceMaterial(p_face)->m_texture : NULL);
        SetDepthMode(FaceMaterial(p_face)->m_depthTest, FaceMaterial(p_face)->m_depthWrite);
        SetBlendMode(FaceMaterial(p_face)->GetBlendMode());
        SetAlphaTest(FaceMaterial(p_face)->m_alphaTest && FaceMaterial(p_face)->GetBlendMode() == 3, FaceMaterial(p_face)->m_alphaTestReference);
        ApplyFog(FaceMaterial(p_face)->m_disableFog ? MEFog(0) : m_fog);
    }
    else {
        SetCullMode(1);
        SetTexture(NULL);
        SetDepthMode(true, true);
        SetBlendMode(0);
        SetAlphaTest(false, 0);
        ApplyFog(m_fog);
    }

    if (m_drawNormals && !p_face->m_isLines) {
        MEFace normals = p_face->GetNormalLines();
        DrawFaceLines(this, normals);
    }
    if (m_drawMode == 0 && !p_face->m_isLines) {
        MEFace wire = p_face->GetWireLines();
        DrawFaceLines(this, wire);
    }
    else if (p_face->m_isLines) {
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

// The order of SetViewport's sort: the entry farther from the camera comes
// first. SetPerspective's bubble sort calls it out of line.
#pragma auto_inline(off)
// FUNCTION: GRACHTEN 0x0047a720
bool MEIsFarther(const MEDrawEntry& p_a, const MEDrawEntry& p_b)
{
    MEVector3 a = p_a.m_position - g_3dAPI->m_cameraTransform.GetPosition();
    MEVector3 b = p_b.m_position - g_3dAPI->m_cameraTransform.GetPosition();
    return a.LengthSquared() > b.LengthSquared();
}
#pragma auto_inline(on)

// Draws the queue before changing the view. Here erase() calls MEFace's
// assignment and MEDrawEntry's plain destructor.
// FUNCTION: GRACHTEN 0x0047a7d0
void ME3DAPI::DrawQueue()
{
    BubbleSortDrawEntries(m_drawList.begin(), m_drawList.end(), FartherFromView, MEIsFarther);
    DrawEntries(this);
    EraseDrawEntries(m_drawList);
}

inline MERefEntry::MERefEntry(MEVertexBuffer* p_buffer, int p_used) : m_buffer(p_buffer), m_used(p_used)
{
}

inline MERefEntry2::MERefEntry2(MEVertexIndexBuffer* p_buffer, int p_used) : m_buffer(p_buffer), m_used(p_used)
{
}

// How many vertices or indices the buffer of an entry holds.
static inline int GetCount(const MERefEntry& p_entry)
{
    return ((MEVertexBuffer*) (MEReferencable*) p_entry.m_buffer)->m_count;
}

static inline int GetCount(const MERefEntry2& p_entry)
{
    return ((MEVertexIndexBuffer*) (MEReferencable*) p_entry.m_buffer)->m_count;
}

// How many of them are still free.
template <class T>
static inline int GetFree(const T& p_entry)
{
    return GetCount(p_entry) - p_entry.m_used;
}

// Puts the buffers with the least room first: the bubble sort of
// BubbleSortDrawEntries, with std::swap.
template <class T>
static inline void BubbleSortBuffers(T* p_first, T* p_last)
{
    if (p_last - p_first > 1) {
        T* low = p_first;
        T* last = p_last - 1;
        T* high = p_last - 1;
        while (low < high) {
            T* swapped = NULL;
            T* p;
            for (p = low; p < high; p++) {
                if (GetFree(p[1]) < GetFree(p[0])) {
                    std::swap(p[0], p[1]);
                    swapped = p;
                }
            }
            high = swapped;
            swapped = last;
            for (p = high; p > low; p--) {
                if (GetFree(p[0]) < GetFree(p[-1])) {
                    std::swap(p[-1], p[0]);
                    swapped = p;
                }
            }
            low = swapped;
        }
    }
}

// The size of a new buffer: a tenth more than asked for.
static inline int GetBufferSize(int p_count)
{
    return MERound(p_count * 1.1f);
}

// Allocates room for p_vertexCount vertices and p_indexCount indices in the
// shared vertex/index buffer pools (sorted by remaining space) and locks the
// vertex buffer for writing.
// FUNCTION: GRACHTEN 0x0047a9d0
void ME3DAPI::AllocateFace(MEFace* p_face, int p_vertexCount, int p_indexCount, bool p_read)
{
    BubbleSortBuffers(m_indexPool.begin(), m_indexPool.end());
    BubbleSortBuffers(m_vertexPool.begin(), m_vertexPool.end());

    MERefEntry* vertices = m_vertexPool.begin();
    while (vertices != m_vertexPool.end()) {
        if (GetFree(*vertices) >= p_vertexCount) {
            break;
        }
        vertices++;
    }
    if (vertices == m_vertexPool.end()) {
        int size = GetBufferSize(p_vertexCount);
        if (size > 0xffff) {
            size = 0xffff;
        }
        else if (size < 200) {
            size = 200;
        }
        m_vertexPool.push_back(MERefEntry(MECreateVertexBuffer(size, true), 0));
        vertices = m_vertexPool.end() - 1;
    }
    p_face->m_vertices.Assign((MERefPtr<MEVertexBuffer>&) vertices->m_buffer);
    p_face->m_vertexStart = vertices->m_used;
    p_face->m_vertexCount = p_vertexCount;
    vertices->m_used += p_vertexCount;

    MERefEntry2* indices = m_indexPool.begin();
    while (indices != m_indexPool.end()) {
        if (GetFree(*indices) >= p_indexCount) {
            break;
        }
        indices++;
    }
    if (indices == m_indexPool.end()) {
        int size = GetBufferSize(p_indexCount);
        if (size > 0xffff) {
            size = 0xffff;
        }
        else if (size < 200) {
            size = 200;
        }
        m_indexPool.push_back(MERefEntry2(MECreateIndexBuffer(size), 0));
        indices = m_indexPool.end() - 1;
    }
    p_face->m_indices.Assign((MERefPtr<MEVertexIndexBuffer>&) indices->m_buffer);
    p_face->m_start = indices->m_used;
    p_face->m_count = p_indexCount;
    indices->m_used += p_indexCount;

    p_face->m_vertices->Lock((p_face->m_vertexStart != 0 ? 10 : 6) | (p_read ? 1 : 0));
}

// FUNCTION: GRACHTEN 0x0047ad60
void ME3DAPI::DrawFaceOnce(MEFace* p_face)
{
    p_face->m_vertices->Unlock();
    DrawFace(p_face);
    p_face->m_vertices = NULL;
    p_face->m_indices = NULL;
}

// Frees every transform array and the pointer array itself. ~ME3DAPI
// calls it out of line for each of its three sets.
#pragma auto_inline(off)
// FUNCTION: GRACHTEN 0x0047b4f0
void ME3DMatrixSet::FreeArrays()
{
    unsigned int count = m_count;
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
// set's count once: the newer deque iterator's operator*. SetScreenSpace
// calls it out of line.
#pragma auto_inline(off)
// FUNCTION: GRACHTEN 0x0047b530
const METransform* METransformQuery::Get() const
{
    return &operator*();
}

// The same query as Get for sets whose arrays hold 256 projections
// of 16 bytes each.
// FUNCTION: GRACHTEN 0x0047b570
const char* METransformQuery::GetEntry() const
{
    unsigned int array = m_index >> 8;          // 256 entries per array
    unsigned int entry = m_index - (array << 8); // the entry in the array
    if (m_set->m_count <= array) {
        array -= m_set->m_count;
    }
    return (const char*) m_set->m_arrays[array] + entry * sizeof(ME3DProjection);
}
#pragma auto_inline(on)

// FUNCTION: GRACHTEN 0x0047b5a0
ME3DStackIterator ME3DStackIterator::operator-(int p_count) const
{
    ME3DStackIterator it = *this;
    it.m_index -= p_count;
    return it;
}

// Sorts the queued entries from far to near: bubble passes forward and back,
// each only as far as the last swap of the pass before.
#pragma auto_inline(off)
// FUNCTION: GRACHTEN 0x0047bc70
void SortDrawEntries(MEDrawEntry* p_first, MEDrawEntry* p_last, MEDrawCompare p_compare)
{
    BubbleSortDrawEntries(p_first, p_last, p_compare, p_compare);
}
#pragma auto_inline(on)

// Copies [p_first, p_last) to p_dest and returns where the copy ends; the
// callers (ten of them, e.g. 0x00401b6f and 0x004193c2) shift and fill arrays
// of dwords with it. The element type is a guess.
// FUNCTION: GRACHTEN 0x0047bd20
int* CopyInts(int* p_first, int* p_last, int* p_dest)
{
    if (p_first != p_last) {
        int* it = p_dest;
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
// p_value; the reference's count drops or rises by one. 0x0047b330 uses it to
// fill a vector of entries.
// FUNCTION: GRACHTEN 0x0047bd70
void AssignRefEntries(MERefEntry* p_first, MERefEntry* p_last, const MERefEntry& p_value)
{
    for (; p_first != p_last; p_first++) {
        p_first->m_buffer = p_value.m_buffer;
        p_first->m_used = p_value.m_used;
    }
}

// Copies [p_first, p_last) backwards so the last entry ends at p_result - 1,
// and returns where the copy started; the entries keep their references.
// 0x0047b330 shifts a vector of entries down by one with it.
// FUNCTION: GRACHTEN 0x0047bdd0
MERefEntry* AssignRefEntriesBackward(MERefEntry* p_first, MERefEntry* p_last, MERefEntry* p_result)
{
    while (p_first != p_last) {
        --p_last;
        p_result--;
        p_result->m_buffer = p_last->m_buffer;
        p_result->m_used = p_last->m_used;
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
// (0x00403300).
// FUNCTION: GRACHTEN 0x0047c030
void* MERefEntry::Delete(int p_flags)
{
#pragma inline_depth(0)
    m_buffer.Clear();
#pragma inline_depth()
    if (p_flags & 1) {
        operator delete(this);
    }
    return this;
}

// The swap SortDrawEntries uses: a copy and two assignments.
#pragma auto_inline(off) // the sort calls it
// FUNCTION: GRACHTEN 0x0047c050
void SwapDrawEntries(MEDrawEntry& p_a, MEDrawEntry& p_b)
{
    MEDrawEntry entry = p_a;
    p_a = p_b;
    p_b = entry;
}
#pragma auto_inline(on)

// The MERefEntry list's inserts (0x0047b950 and its family), which call the element's
// construct 0x0047bed0 (claimed in the header) per element; the holder below
// keeps that out of line.
#pragma inline_depth(0)
void FUN_ref_entry_list_holder(std::vector<MERefEntry>& p_list, const MERefEntry& p_entry)
{
    p_list.insert(p_list.end(), p_entry);
    p_list.insert(p_list.end(), 2, p_entry);
}
#pragma inline_depth()

// The base renderer's trivial slots. The exe folds each with another
// function that has the same code.
METexture* ME3DAPI::CreateTexture()
{
    return NULL;
}

bool ME3DAPI::SetDialogMode(bool p_on)
{
    return false;
}

bool ME3DAPI::HasAlphaTest()
{
    return true;
}

void ME3DAPI::Disable8BitTextures()
{
}

void ME3DAPI::ReleaseDC(HDC p_dc)
{
}
