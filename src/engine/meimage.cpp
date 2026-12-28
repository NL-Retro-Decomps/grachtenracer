/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
#include "engine/meimage.h"

#include <stdio.h>

#include "engine/meutil.h"
#include "engine/metextureinfo.h" // g_textureCache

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

// Keep the first cached image and delete the remaining images.
// FUNCTION: GRACHTEN 0x004a25f0
MEImage* MEGetImage(const char* p_file, bool p_alpha) // name guessed
{
    MEImage* image;               // name guessed
    std::vector<MEImage*> images; // name guessed
    if (g_textureCache.Load(g_textureCache.Find(p_file), &images)) {
        image = images[0];
        images.erase(images.begin(), images.begin() + 1);
        while (images.size() != 0) {
            delete images.back();
            images.back() = NULL;
            images.pop_back();
        }
    }
    else {
        if (p_alpha) {
            CString alpha(p_file); // name guessed
            alpha.MakeUpper();
            alpha.Replace(".BMP", "_ALPHA.BMP");
            image = new MEImage(p_file, alpha);
        }
        else {
            image = new MEImage(p_file);
        }
    }
    return image;
}

// Reads an uncompressed 8, 16 or 24 bit BMP. With p_alpha the file must have
// the image's size, and the average of its red, green and blue becomes the
// alpha of the pixels already loaded.
// FUNCTION: GRACHTEN 0x004a2830
bool MEImage::Load(const char* p_file, bool p_alpha)
{
    CString file = MENormalizeName(p_file); // name guessed
    if (p_alpha && m_pixels == NULL) {
        return false;
    }
    if (!p_alpha) {
        delete[] m_pixels;
        m_pixels = NULL;
        delete[] m_indices;
        m_indices = NULL;
        delete[] m_palette;
        m_palette = NULL;
    }

    FILE* f = fopen(file, "rb"); // name guessed
    if (f == NULL) {
        return false;
    }
    fseek(f, 0, SEEK_END);
    int size = ftell(f); // name guessed
    fseek(f, 0, SEEK_SET);
    if (size <= 0) {
        fclose(f);
        return false;
    }
    BYTE* buffer = new BYTE[size]; // name guessed
    if (buffer == NULL) {
        fclose(f);
        return false;
    }
    size_t read = fread(buffer, size, 1, f); // name guessed
    if (read != 1) {
        fclose(f);
        delete[] buffer;
        return false;
    }
    // VC6 removes these three locals from the code, but they steer its
    // scheduler so the 24-bit branch below loads data before the x offset.
    // names guessed
    unsigned int paddedRow;
    fclose(f);

    BITMAPFILEHEADER* fileHeader = (BITMAPFILEHEADER*) buffer;                            // name guessed
    BITMAPINFOHEADER* infoHeader = (BITMAPINFOHEADER*) (buffer + sizeof(BITMAPFILEHEADER)); // name guessed
    int rowBytes; // name guessed
    rowBytes = (infoHeader->biBitCount >> 3) * infoHeader->biWidth;
    int secondPaddedRow; // name guessed
    paddedRow = (rowBytes + 3) & ~3;
    BYTE* data = buffer + fileHeader->bfOffBits;                                          // name guessed
    secondPaddedRow = (infoHeader->biWidth * (infoHeader->biBitCount >> 3) + 3) & ~3;
    int stride = ((infoHeader->biBitCount >> 3) * infoHeader->biWidth + 3) & ~3;          // name guessed

    if (p_alpha && (m_width != infoHeader->biWidth || m_height != infoHeader->biHeight)) {
        delete[] buffer;
        return false;
    }
    m_width = infoHeader->biWidth;
    m_height = infoHeader->biHeight;
    bool valid = fileHeader->bfType == 0x4d42 && infoHeader->biHeight > 0 &&
        (infoHeader->biBitCount == 8 || infoHeader->biBitCount == 16 || infoHeader->biBitCount == 24) &&
        infoHeader->biCompression == BI_RGB && size >= m_height * stride + (int) fileHeader->bfOffBits; // name guessed
    if (!valid) {
        delete[] buffer;
        return false;
    }

    if (m_pixels == NULL) {
        m_pixels = new MEColor[m_width * m_height];
    }
    if (infoHeader->biBitCount == 8) {
        if (m_indices == NULL) {
            m_indices = new BYTE[m_height * m_width];
        }
        if (m_palette == NULL) {
            m_palette = new MEColor[256];
        }
        int colors; // name guessed
        if (infoHeader->biClrUsed == 0) {
            colors = 256;
        }
        else {
            colors = infoHeader->biClrUsed;
        }
        RGBQUAD* palette = (RGBQUAD*) (infoHeader + 1); // name guessed
        for (int i = 0; colors > i; i++) {
            m_palette[i].m_red = palette[i].rgbRed;
            m_palette[i].m_green = palette[i].rgbGreen;
            m_palette[i].m_blue = palette[i].rgbBlue;
            m_palette[i].m_alpha = 0xff;
        }
    }

    MEColor color; // name guessed
    for (int y = 0; y < m_height; y++) {
        for (int x = 0; x < m_width; x++) {
            unsigned int index = m_width * y + x; // name guessed
            if (infoHeader->biBitCount == 8) {
                m_indices[index] = data[(m_height - y - 1) * stride + x];
                color = m_palette[m_indices[index]];
            }
            else if (infoHeader->biBitCount == 16) {
                WORD value = ((WORD*) (data + (m_height - y - 1) * stride))[x]; // name guessed
                color.m_red = (value >> 7) & 0xf8;
                color.m_green = (value >> 2) & 0xf8;
                color.m_blue = value << 3;
                color.m_alpha = 0xff;
            }
            else {
                BYTE* src = data + (m_height - y - 1) * stride + x * 3; // name guessed
                color.m_red = src[2];
                color.m_green = src[1];
                color.m_blue = src[0];
                color.m_alpha = 0xff;
            }
            if (!p_alpha) {
                m_pixels[index] = color;
            }
            else {
                m_pixels[index].m_alpha = (color.m_blue + color.m_green + color.m_red) / 3;
            }
        }
    }

    delete[] buffer;
    if (p_alpha) {
        m_hasAlpha = true;
        delete[] m_indices;
        m_indices = NULL;
        delete[] m_palette;
        m_palette = NULL;
    }
    return true;
}

// FUNCTION: GRACHTEN 0x004a2c80
void MEImage::SetAlpha(int p_alpha)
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
