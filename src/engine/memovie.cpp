/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
#include "engine/memovie.h"
#include "engine/me3dapi.h"

DECOMP_SIZE_ASSERT(MEMovie, 0x34)

// The build links neither uuid.lib nor amstrmid.lib, and DDRAW.H of Visual
// C++ 6.0 is DirectX 5's, so the GUIDs Open and Update use are written out.
// Update only calls Blt and Restore on the IDirectDrawSurface4, which sit in
// the same slots of the older interface it is declared as.

// GLOBAL: GRACHTEN 0x004f2968
extern "C" const CLSID CLSID_AMMultiMediaStream = {0x49c47ce5, 0x9ba4, 0x11d0, {0x82, 0x12, 0x00, 0xc0, 0x4f, 0xc3, 0x2c, 0x45}};

// GLOBAL: GRACHTEN 0x004f28e8
extern "C" const IID IID_IAMMultiMediaStream = {0xbebe595c, 0x9a6f, 0x11d0, {0x8f, 0xde, 0x00, 0xc0, 0x4f, 0xd9, 0x18, 0x9d}};

// GLOBAL: GRACHTEN 0x004f29a8
extern "C" const IID IID_IDirectDrawMediaStream = {0xf4104fce, 0x9a70, 0x11d0, {0x8f, 0xde, 0x00, 0xc0, 0x4f, 0xd9, 0x18, 0x9d}};

// GLOBAL: GRACHTEN 0x004f2a08
extern "C" const GUID MSPID_PrimaryVideo = {0xa35ff56a, 0x9fda, 0x11d0, {0x8f, 0xdf, 0x00, 0xc0, 0x4f, 0xd9, 0x18, 0x9d}};

// GLOBAL: GRACHTEN 0x004f2a18
extern "C" const GUID MSPID_PrimaryAudio = {0xa35ff56b, 0x9fda, 0x11d0, {0x8f, 0xdf, 0x00, 0xc0, 0x4f, 0xd9, 0x18, 0x9d}};

// GLOBAL: GRACHTEN 0x004ef1e0
extern "C" const IID IID_IDirectDraw4 = {0x9c59509a, 0x39bd, 0x11d1, {0x8c, 0x4a, 0x00, 0xc0, 0x4f, 0xd9, 0x30, 0xc5}};

// GLOBAL: GRACHTEN 0x004ef230
extern "C" const IID IID_IDirectDrawSurface4 = {0x0b2b8630, 0xad35, 0x11d0, {0x8e, 0xa6, 0x00, 0x60, 0x97, 0x97, 0xea, 0x5b}};

// GLOBAL: GRACHTEN 0x0050dba0
// ??_R0?AVME3DAPI@@@8

// GLOBAL: GRACHTEN 0x0050dbb8
// ??_R0?AVMED3D@@@8

// FUNCTION: GRACHTEN 0x0048f850
MEMovie::MEMovie()
{
    m_open = FALSE;
    m_playing = FALSE;
    m_unk0x18 = NULL;
    m_stream = NULL;
    m_mediaStream = NULL;
    m_videoStream = NULL;
    m_sample = NULL;
    m_sampleSurface = NULL;
    m_surface = NULL;
}

// FUNCTION: GRACHTEN 0x0048f870
MEMovie::~MEMovie()
{
    Close();
}

// FUNCTION: GRACHTEN 0x0048f880
BOOL MEMovie::Open(const char* p_file)
{
    CString file = MENormalizeName(p_file);

    MED3D* d3d = dynamic_cast<MED3D*>(g_3dAPI);
    if (d3d == NULL) {
        return FALSE;
    }

    if (FAILED(CoCreateInstance(
            CLSID_AMMultiMediaStream, NULL, CLSCTX_INPROC_SERVER, IID_IAMMultiMediaStream, (LPVOID*) &m_stream
        ))) {
        MEDebugPrint("MEMovie2: Could not get IAMMultimedia interface!");
        return FALSE;
    }
    if (FAILED(m_stream->Initialize(STREAMTYPE_READ, 0, NULL))) {
        MEDebugPrint("MEMovie2: Could not setup stream for read!");
        return FALSE;
    }

    IUnknown* directDraw = NULL;
    if (FAILED(d3d->m_ddraw->QueryInterface(IID_IDirectDraw4, (LPVOID*) &directDraw))) {
        MEDebugPrint("MEMovie2: Unable to get DirectDraw4 interface\n");
        return FALSE;
    }
    if (FAILED(m_stream->AddMediaStream(directDraw, &MSPID_PrimaryVideo, 0, NULL))) {
        MEDebugPrint("MEMovie2: Could add primary video stream!");
        return FALSE;
    }
    if (FAILED(m_stream->AddMediaStream(NULL, &MSPID_PrimaryAudio, AMMSF_ADDDEFAULTRENDERER, NULL))) {
        MEDebugPrint("MEMovie2: Could not add default sound render!");
    }

    WCHAR path[MAX_PATH];
    MultiByteToWideChar(CP_ACP, 0, file, -1, path, MAX_PATH);
    if (FAILED(m_stream->OpenFile(path, 0))) {
        MEDebugPrint("MEMovie2: Could not open %s!\n", (const char*) file);
        return FALSE;
    }

    if (FAILED(m_stream->GetMediaStream(MSPID_PrimaryVideo, &m_mediaStream))) {
        MEDebugPrint("MEMovie2: Could not get Primary Video Stream interface!");
        return FALSE;
    }
    if (FAILED(m_mediaStream->QueryInterface(IID_IDirectDrawMediaStream, (LPVOID*) &m_videoStream))) {
        MEDebugPrint("MEMovie2: Could not get DirectDraw media stream interface!");
        return FALSE;
    }
    if (FAILED(m_videoStream->CreateSample(NULL, NULL, 0, &m_sample))) {
        MEDebugPrint("MEMovie2: Could not create stream sample!");
        return FALSE;
    }
    if (FAILED(m_sample->GetSurface(&m_sampleSurface, &m_rect))) {
        MEDebugPrint("MEMovie2: Could not get IDirectDrawSurface interface from stream sample!");
        return FALSE;
    }
    if (FAILED(m_sampleSurface->QueryInterface(IID_IDirectDrawSurface4, (LPVOID*) &m_surface))) {
        MEDebugPrint("MEMovie2: Could not get IDirectDrawSurface4 interface!");
        return FALSE;
    }

    m_open = TRUE;
    return TRUE;
}

// FUNCTION: GRACHTEN 0x0048fad0
void MEMovie::Close()
{
    if (m_open) {
        m_stream->SetState(STREAMSTATE_STOP);
        m_playing = FALSE;
    }
    m_open = FALSE;
    m_playing = FALSE;

    if (m_mediaStream) {
        m_mediaStream->Release();
        m_mediaStream = NULL;
    }
    if (m_videoStream) {
        m_videoStream->Release();
        m_videoStream = NULL;
    }
    if (m_sample) {
        m_sample->Release();
        m_sample = NULL;
    }
    if (m_sampleSurface) {
        m_sampleSurface->Release();
        m_sampleSurface = NULL;
    }
    if (m_surface) {
        m_surface->Release();
        m_surface = NULL;
    }
    if (m_stream) {
        m_stream->Release();
        m_stream = NULL;
    }
    if (m_unk0x18) {
        m_unk0x18->Release();
        m_unk0x18 = NULL;
    }
}

// FUNCTION: GRACHTEN 0x0048fb60
BOOL MEMovie::Update()
{
    if (!m_open) {
        return FALSE;
    }

    if (m_sample->Update(0, NULL, NULL, 0) != S_OK) {
        m_playing = FALSE;
        return FALSE;
    }

    RECT screen = {0, 0, g_3dAPI->m_width, g_3dAPI->m_height};
    LPDIRECTDRAWSURFACE backBuffer = NULL;
    if (FAILED(((MED3D*) g_3dAPI)->m_surface->QueryInterface(IID_IDirectDrawSurface4, (LPVOID*) &backBuffer))) {
        m_playing = FALSE;
        return FALSE;
    }

    if (backBuffer->Blt(&screen, m_surface, &m_rect, DDBLT_WAIT, NULL) == DDERR_SURFACELOST) {
        backBuffer->Restore();
    }
    if (backBuffer) {
        backBuffer->Release();
        backBuffer = NULL;
    }

    g_3dAPI->Flip();
    return TRUE;
}

// FUNCTION: GRACHTEN 0x0048fc30
BOOL MEMovie::Play()
{
    if (!m_open) {
        return FALSE;
    }
    m_stream->Seek(0);
    m_stream->SetState(STREAMSTATE_RUN);
    m_playing = TRUE;
    return TRUE;
}
