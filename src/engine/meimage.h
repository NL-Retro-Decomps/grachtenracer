/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
#ifndef MEIMAGE_H
#define MEIMAGE_H

#include "decomp.h"
#include "engine/me3dapi.h"

// A picture for textures: RGBA pixels, or palette indices with a palette that
// ToRGBA turns into pixels. It loads itself from a file, optionally with a
// second file for the alpha channel. The class name and all member names are
// guesses; there is no vtable.
// SIZE 0x1c
class MEImage {
public:
    MEImage(const char* p_file);
    MEImage(const char* p_file, const char* p_alphaFile);
    MEImage(int p_width, int p_height, MEColor* p_pixels, bool p_hasAlpha);
    MEImage(int p_width, int p_height, BYTE* p_indices, MEColor* p_palette);
    ~MEImage();

    bool Load(const char* p_file, bool p_alpha); // name guessed: p_alpha reads the file into the alpha channel
    void ToRGBA();                               // 0x004a3150
    void ToIndexed();                            // name guessed: a fixed 3-3-2 palette
    void SetAlpha(int p_alpha);                 // name guessed
    void SetColorKey(const MEColor& p_key);      // name guessed: pixels of that colour become clear
    void ResizeToPowerOfTwo();                   // name guessed
    bool Resize(int p_width, int p_height);      // name guessed: nearest neighbour after halving
    bool Halve();                                // name guessed: averages each 2x2 block

    // The palette entry nearest to p_color; 0 without a palette. name guessed
    BYTE FindPaletteIndex(const MEColor& p_color) const
    {
        if (m_palette == NULL) {
            return 0;
        }
        int bestDistance = 0x7fffffff;
        int best = 0;
        int red = p_color.m_red;
        int green = p_color.m_green;
        int blue = p_color.m_blue;
        for (int i = 0; i < 256; i++) {
            int dr = red - m_palette[i].m_red;
            int dg = green - m_palette[i].m_green;
            int db = blue - m_palette[i].m_blue;
            int distance = dr * dr + dg * dg + db * db;
            if (distance < bestDistance) {
                bestDistance = distance;
                best = i;
            }
        }
        return best;
    }
    int GetWidth() const { return m_width; }   // name guessed
    int GetHeight() const { return m_height; } // name guessed
    void ApplyAlphaThreshold(int p_threshold, const MEColor& p_color); // name guessed

    bool m_ok;          // 0x00
    int m_width;        // 0x04
    int m_height;       // 0x08
    bool m_hasAlpha;    // 0x0c
    MEColor* m_pixels;  // 0x10
    BYTE* m_indices;    // 0x14
    MEColor* m_palette; // 0x18
};

// The image of p_file from a cache by name, loaded the first time; MEFont::Load
// passes true. names guessed
MEImage* MEGetImage(const char* p_file, bool p_alpha); // 0x004a25f0

#endif // MEIMAGE_H
