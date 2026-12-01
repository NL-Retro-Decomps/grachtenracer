#include "engine/memovie.h"

DECOMP_SIZE_ASSERT(MEMovie, 0x34)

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
    m_unk0x2c = NULL;
    m_surface = NULL;
}

// FUNCTION: GRACHTEN 0x0048f870
MEMovie::~MEMovie()
{
    Close();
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
    if (m_unk0x2c) {
        m_unk0x2c->Release();
        m_unk0x2c = NULL;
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
