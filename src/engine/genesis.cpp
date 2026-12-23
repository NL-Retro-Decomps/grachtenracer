// Two Genesis3D helpers the game links in; see engine/me3dapi.h. The file
// name is a guess.
#include "engine/me3dapi.h"
#include "engine/meimage.h"
#include "engine/memath.h"

// FUNCTION: GRACHTEN 0x004b2170
void __fastcall geVec3d_Set(geVec3d* p_v, float p_x, float p_y, float p_z)
{
    p_v->X = p_x;
    p_v->Y = p_y;
    p_v->Z = p_z;
}

// FUNCTION: GRACHTEN 0x004b2190
void __fastcall geXForm3d_SetIdentity(geXForm3d* p_m)
{
    p_m->AX = p_m->BY = p_m->CZ = 1.0f;
    p_m->AY = p_m->AZ = p_m->BX = p_m->BZ = p_m->CX = p_m->CY = 0.0f;
    p_m->Translation.X = p_m->Translation.Y = p_m->Translation.Z = 0.0f;
}

// FUNCTION: GRACHTEN 0x004b21c0
MEGenesisTexture::MEGenesisTexture(MEGenesis* p_api)
{
    m_handle = 0;
    m_unk0x18 = 0;
    m_api = p_api;
}

// FUNCTION: GRACHTEN 0x004b2210
MEGenesisTexture::~MEGenesisTexture()
{
    if (m_handle) {
        m_api->m_driver->m_unk0x38(m_handle);
    }
    if (m_unk0x18) {
        m_api->m_driver->m_unk0x38(m_unk0x18);
    }
}

// Not matching yet. Only the row loop of the last branch differs: the exe sets
// y to 0 before it tests the height, as a plain for loop does, but with a plain
// for loop VC6 gives the level and the level count other registers.
// FUNCTION: GRACHTEN 0x004b2280
bool MEGenesisTexture::VTable0x04(std::vector<MEImage*>& p_images, const METextureOptions& p_options)
{
    m_unk0x10 = 0;
    void* bits; // name guessed
    int levels; // name guessed
    if (p_options.m_mipmaps) {
        int count = p_images.size(); // name guessed
        levels = count < 4 ? count : 4;
    }
    else {
        levels = 1;
    }
    m_unk0x08 = p_images[0]->m_width;
    m_unk0x0c = p_images[0]->m_height;

    if (p_options.m_unk0x28 == 2) {
        for (int i = 0; i < levels; i++) {
            p_images[i]->ToRGBA();
            MEImage* image = p_images[i]; // name guessed
            delete[] image->m_indices;
            image->m_indices = NULL;
            delete[] image->m_palette;
            image->m_palette = NULL;
            image = p_images[i];
            image->m_pixels[0].m_alpha = 0;
            image->m_hasAlpha = true;
            MEColor* pixel = p_images[i]->m_pixels; // name guessed
            MEColor* end = pixel + p_images[i]->m_width * p_images[i]->m_height; // name guessed
            for (; pixel < end; pixel++) {
                pixel->m_alpha = pixel->m_blue;
            }
        }
    }

    if (p_images[0]->m_hasAlpha) {
        MEGenesisPixelFormat format; // name guessed
        format.m_format = 7;
        format.m_flags = 0x10002;
        m_handle = m_api->m_driver->m_createTexture(m_unk0x08, m_unk0x0c, levels, &format);
        if (m_handle == 0) {
            return false;
        }
        for (int i = 0; i < levels; i++) {
            m_api->m_driver->m_lock(m_handle, i, &bits);
            for (int y = 0; y < p_images[i]->m_height; y++) {
                DWORD* source = (DWORD*) p_images[i]->m_pixels + p_images[i]->m_width * y; // name guessed
                WORD* target = (WORD*) bits + p_images[i]->m_width * y;                     // name guessed
                for (int x = 0; x < p_images[i]->m_width; x++, target++, source++) {
                    *target = ((*source >> 8) & 0xf0) + ((*source >> 4) & 0x0f) + ((*source >> 16) & 0xf000) +
                                ((*source >> 12) & 0x0f00);
                }
            }
            m_api->m_driver->m_unlock(m_handle, i);
            m_unk0x10 += p_images[i]->m_width * p_images[i]->m_height * 2;
        }
        return true;
    }
    else if (p_images[0]->m_indices == NULL) {
        MEGenesisPixelFormat format; // name guessed
        format.m_format = 7;
        format.m_flags = 2;
        m_handle = m_api->m_driver->m_createTexture(m_unk0x08, m_unk0x0c, levels, &format);
        if (m_handle == 0) {
            return false;
        }
        for (int i = 0; i < levels; i++) {
            m_api->m_driver->m_lock(m_handle, i, &bits);
            for (int y = 0; y < p_images[i]->m_height; y++) {
                DWORD* source = (DWORD*) p_images[i]->m_pixels + p_images[i]->m_width * y; // name guessed
                WORD* target = (WORD*) bits + p_images[i]->m_width * y;                     // name guessed
                for (int x = 0; x < p_images[i]->m_width; x++, target++, source++) {
                    DWORD color = *source; // name guessed
                    *target = 0xf000 + ((color >> 12) & 0x0f00) + ((color >> 8) & 0xf0) + ((color >> 4) & 0x0f);
                }
            }
            m_api->m_driver->m_unlock(m_handle, i);
            m_unk0x10 += p_images[i]->m_width * p_images[i]->m_height * 2;
        }
        return true;
    }
    else {
        MEGenesisPixelFormat format; // name guessed
        format.m_format = 0xf;
        format.m_flags = 8;
        m_unk0x18 = m_api->m_driver->m_createTexture(256, 1, 1, &format);
        if (m_unk0x18 == 0) {
            return false;
        }
        p_images[0]->ToIndexed();
        m_api->m_driver->m_lock(m_unk0x18, 0, &bits);
        for (int i = 0; i < 256; i++) {
            MEColor color = p_images[0]->m_palette[(BYTE) i]; // name guessed
            ((DWORD*) bits)[i] = (((((color.m_alpha << 8) + color.m_blue) << 8) + color.m_green) << 8) + color.m_red;
        }
        m_api->m_driver->m_unlock(m_unk0x18, 0);

        format.m_format = 1;
        format.m_flags = 2;
        m_handle = m_api->m_driver->m_createTexture(m_unk0x08, m_unk0x0c, levels, &format);
        if (m_handle == 0) {
            return false;
        }
        for (int level = 0; level < levels; level++) {
            p_images[level]->ToIndexed();
            m_api->m_driver->m_lock(m_handle, level, &bits);
            if (p_images[level]->m_height > 0) {
                int y = 0; // name guessed
                do {
                    memcpy(
                        (BYTE*) bits + p_images[level]->m_width * y, p_images[level]->m_indices + p_images[level]->m_width * y,
                        p_images[level]->m_width
                    );
                    y++;
                } while (y < p_images[level]->m_height);
            }
            m_api->m_driver->m_unlock(m_handle, level);
            m_unk0x10 += p_images[level]->m_width * p_images[level]->m_height;
        }
        m_api->m_driver->m_setPalette(m_handle, m_unk0x18);
    }
    return true;
}
