#include "engine/meimage.h"

DECOMP_SIZE_ASSERT(MEImage, 0x1c)

// FUNCTION: GRACHTEN 0x004a24e0
MEImage::MEImage(const char* p_file)
    : m_ok(true), m_width(0), m_height(0), m_hasAlpha(false), m_pixels(NULL), m_indices(NULL), m_palette(NULL)
{
    m_ok = Load(p_file, false);
}

// FUNCTION: GRACHTEN 0x004a2510
MEImage::MEImage(const char* p_file, const char* p_alphaFile)
    : m_ok(true), m_width(0), m_height(0), m_hasAlpha(false), m_pixels(NULL), m_indices(NULL), m_palette(NULL)
{
    m_ok = Load(p_file, false);
    if (m_ok && p_alphaFile != NULL && *p_alphaFile != '\0') {
        m_ok = Load(p_alphaFile, true);
    }
}

// FUNCTION: GRACHTEN 0x004a2560
MEImage::MEImage(int p_width, int p_height, MEColor* p_pixels, bool p_hasAlpha)
    : m_ok(true), m_width(p_width), m_height(p_height), m_hasAlpha(p_hasAlpha), m_pixels(p_pixels), m_indices(NULL),
      m_palette(NULL)
{
}

// FUNCTION: GRACHTEN 0x004a2590
MEImage::MEImage(int p_width, int p_height, BYTE* p_indices, MEColor* p_palette)
    : m_ok(true), m_width(p_width), m_height(p_height), m_hasAlpha(false), m_pixels(NULL), m_indices(p_indices),
      m_palette(p_palette)
{
}

// FUNCTION: GRACHTEN 0x004a25c0
MEImage::~MEImage()
{
    delete[] m_pixels;
    delete[] m_indices;
    delete[] m_palette;
}

// FUNCTION: GRACHTEN 0x004a2c80
void MEImage::SetAlpha(BYTE p_alpha)
{
    ToRGBA();
    for (int i = m_height * m_width - 1; i >= 0; i--) {
        m_pixels[i].m_alpha = p_alpha;
    }
    m_hasAlpha = true;
}

// FUNCTION: GRACHTEN 0x004a2cb0
void MEImage::SetColorKey(const MEColor& p_key)
{
    ToRGBA();
    for (int i = m_height * m_width - 1; i >= 0; i--) {
        if (m_pixels[i] == p_key) {
            m_pixels[i].m_alpha = 0;
        }
    }
    m_hasAlpha = true;
}

// FUNCTION: GRACHTEN 0x004a2cf0
void MEImage::ResizeToPowerOfTwo()
{
    int width = 1;
    while (m_width > width) {
        width <<= 1;
    }
    int height = 1;
    while (m_height > height) {
        height <<= 1;
    }
    Resize(width, height);
}

// FUNCTION: GRACHTEN 0x004a2d20
bool MEImage::Resize(int p_width, int p_height)
{
    ToRGBA();
    while (m_width >= p_width * 2 && m_height >= p_height * 2) {
        if (!Halve()) {
            return false;
        }
    }

    if (p_width == m_width && p_height == m_height) {
        return true;
    }

    MEColor* pixels = new MEColor[p_width * p_height];
    if (pixels == NULL) {
        return false;
    }
    BYTE* indices;
    if (m_indices != NULL) {
        indices = new BYTE[p_width * p_height];
    }
    else {
        indices = NULL;
    }

    float scaleX = (float) m_width / p_width;
    float scaleY = (float) m_height / p_height;
    for (int x = 0; x < p_width; x++) {
        for (int y = 0; y < p_height; y++) {
            int sourceX = x * scaleX;
            int sourceY = y * scaleY;
            pixels[p_width * y + x] = m_pixels[m_width * sourceY + sourceX];
            if (m_indices != NULL) {
                indices[p_width * y + x] = m_indices[m_width * sourceY + sourceX];
            }
        }
    }

    delete[] m_pixels;
    m_pixels = pixels;
    delete[] m_indices;
    m_indices = indices;
    m_width = p_width;
    m_height = p_height;
    return true;
}

// FUNCTION: GRACHTEN 0x004a2ed0
bool MEImage::Halve()
{
    ToRGBA();
    int width = m_width / 2;
    int height = m_height / 2;

    MEColor* pixels = new MEColor[width * height];
    if (pixels == NULL) {
        return false;
    }
    BYTE* indices;
    if (m_indices != NULL) {
        indices = new BYTE[width * height];
    }
    else {
        indices = NULL;
    }

    for (int x = 0; x < width; x++) {
        for (int y = 0; y < height; y++) {
            BYTE* dest = (BYTE*) &pixels[width * y + x];
            BYTE* topLeft = (BYTE*) &m_pixels[m_width * y * 2 + x * 2];
            BYTE* topRight = (BYTE*) &m_pixels[m_width * y * 2 + x * 2 + 1];
            BYTE* bottomLeft = (BYTE*) &m_pixels[m_width * (y * 2 + 1) + x * 2];
            BYTE* bottomRight = (BYTE*) &m_pixels[m_width * (y * 2 + 1) + x * 2 + 1];
            for (int i = 0; i < 4; i++) {
                dest[i] = (topLeft[i] + topRight[i] + bottomRight[i] + bottomLeft[i]) / 4;
            }
            if (m_indices != NULL) {
                indices[width * y + x] = FindPaletteIndex(m_pixels[m_width * y * 2 + x * 2]);
            }
        }
    }

    delete[] m_pixels;
    m_pixels = pixels;
    delete[] m_indices;
    m_indices = indices;
    m_width = width;
    m_height = height;
    return true;
}

// FUNCTION: GRACHTEN 0x004a3150
void MEImage::ToRGBA()
{
    if (m_pixels == NULL) {
        m_pixels = new MEColor[m_width * m_height];
        for (int y = 0; y < m_height; y++) {
            for (int x = 0; x < m_width; x++) {
                m_pixels[m_width * y + x] = m_palette[m_indices[m_width * y + x]];
            }
        }
    }
}

// FUNCTION: GRACHTEN 0x004a31f0
void MEImage::ToIndexed()
{
    if (m_palette == NULL || m_indices == NULL) {
        delete[] m_palette;
        m_palette = NULL;
        delete[] m_indices;
        m_indices = NULL;

        m_palette = new MEColor[256];
        for (int i = 0; i < 256; i++) {
            m_palette[i] = MEColor(i & 0xe0, (i << 3) & 0xe0, i << 6);
        }

        m_indices = new BYTE[m_height * m_width];
        for (int j = m_height * m_width - 1; j >= 0; j--) {
            m_indices[j] = (m_pixels[j].m_red & 0xe0) + ((m_pixels[j].m_green >> 3) & 0x1c) + (m_pixels[j].m_blue >> 6);
        }
    }
}

// FUNCTION: GRACHTEN 0x004a32e0
void MEImage::ApplyAlphaThreshold(int p_threshold, const MEColor& p_color)
{
    if (m_hasAlpha) {
        for (int i = m_height * m_width - 1; i >= 0; i--) {
            if (m_pixels[i].m_alpha < p_threshold) {
                m_pixels[i] = p_color;
                m_pixels[i].m_alpha = 0;
            }
            else {
                m_pixels[i].m_alpha = 0xff;
            }
        }
    }
}
