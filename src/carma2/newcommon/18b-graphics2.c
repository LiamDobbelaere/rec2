#include "18b-graphics2.h"

#include "16-graphics1.h"
#include "18-graphics2.h"
#include "25-grafdata.h"
#include "33-depth.h"
#include "41-utility.h"
#include "63-loading3.h"
#include "globvars.h"
#include "globvrbm.h"
#include "globvrpb.h"
#include "platform.h"

#include <string.h>
#include "38-flicplay.h"

// FUNCTION: CARMA2_HW 0x0047b450
// FUNCTION: CARMA2_CHEAT 0x0047b7d0
void C2_HOOK_FASTCALL DRDrawLine(br_pixelmap* pDestn, int pX1, int pY1, int pX2, int pY2, int pColour) {

#ifdef REC2_HW
    if (gBack_screen->type != BR_PMT_INDEX_8) {
        pColour = PaletteEntry16Bit(gRender_palette, pColour);
    }
#endif
    BrPixelmapLine(pDestn, pX1, pY1, pX2, pY2, pColour);
}

inline tS8* C2_HOOK_FASTCALL SkipLines(tS8* pSource, int pCount) {
    int i;
    int j;
    int number_of_chunks;
    int chunk_length;

    for (i = 0; i < pCount; i++) {
        number_of_chunks = *pSource;
        pSource++;
        for (j = 0; j < number_of_chunks; j++) {
            chunk_length = *pSource;
            pSource++;
            if (chunk_length < 0) {
                pSource -= chunk_length;
            }
        }
    }
    return pSource;
}

inline void C2_HOOK_FASTCALL CopyWords(char* pDst, char* pSrc, int pN) {
    tU16* dst;
    tU16* src;
    int count;

    dst = (tU16*)pDst;
    src = (tU16*)pSrc;
    count = pN / 2;
    if (count & 0x1) {
        *dst = *src;
        dst++;
        src++;
    }
    BrBlockCopy(dst, src, count / 2);
}

// FUNCTION: CARMA2_HW 0x0047b4a0
// FUNCTION: CARMA2_SW 0x0047a9e0
// FUNCTION: CARMA2_CHEAT 0x0047b820
void C2_HOOK_FASTCALL Copy8BitStripImageTo16Bit(br_pixelmap* pDest, br_int_16 pDest_x, br_int_16 pOffset_x, br_int_16 pDest_y, br_int_16 pOffset_y, tS8* pSource, br_int_16 pSource_x, br_int_16 pSource_y, br_uint_16 pWidth, br_uint_16 pHeight) {
    int i;
    int j;
    int height;
    int number_of_chunks;
    int old_x_byte;
    int x_byte;
    int destn_width;
    int chunk_length;
    char* destn_ptr;
    char* destn_ptr2;

#ifdef REC2_HW
    if (gBack_screen->type != BR_PMT_INDEX_8) {
        height = *(tU16*)pSource;
        pSource += 2;
        if (pDest_y + pOffset_y < 0) {
            pSource = SkipLines(pSource, -pDest_y - pOffset_y);
            destn_ptr = (char*)pDest->pixels;
            height += pDest_y + pOffset_y;
            pOffset_y = 0;
            pDest_y = 0;
        } else {
            destn_ptr = (char*)pDest->pixels + pDest->row_bytes * (pDest_y + pOffset_y);
        }
        if (height + pDest_y + pOffset_y > pDest->height) {
            height = pDest->height - pDest_y - pOffset_y;
        }
        pDest_x *= 2;
        pOffset_x *= 2;
        if (pDest_x + pOffset_x > 0) {
            destn_ptr += 2 * (pDest_x + pOffset_x);
        }
        destn_width = 2 * pDest->width;
        for (i = 0; i < height; i++) {
            number_of_chunks = *pSource;
            pSource++;
            destn_ptr2 = destn_ptr;
            x_byte = pOffset_x + pDest_x;
            for (j = 0; j < number_of_chunks; j++) {
                chunk_length = *pSource;
                pSource++;
                if (chunk_length < 0) {
                    chunk_length = -chunk_length;
                    old_x_byte = x_byte;
                    x_byte += chunk_length;
                    if (old_x_byte < 0) {
                        if (x_byte > 0) {
                            CopyWords(destn_ptr2, (char*)(pSource - old_x_byte), chunk_length + old_x_byte);
                            destn_ptr2 += chunk_length + old_x_byte;
                        }
                    } else if (x_byte > destn_width) {
                        if (old_x_byte < destn_width) {
                            CopyWords(destn_ptr2, (char*)pSource, destn_width - old_x_byte);
                        }
                    } else {
                        CopyWords(destn_ptr2, (char*)pSource, chunk_length);
                        destn_ptr2 += chunk_length;
                    }
                    pSource += chunk_length;
                } else {
                    old_x_byte = x_byte;
                    x_byte += chunk_length;
                    if (old_x_byte < 0) {
                        if (x_byte > 0) {
                            destn_ptr2 += chunk_length + old_x_byte;
                        }
                    } else {
                        destn_ptr2 += chunk_length;
                    }
                }
            }
            destn_ptr += pDest->row_bytes;
        }
        return;
    }
#endif
    height = *(tU16*)pSource;
    pSource += 2;
    if (pDest_y + pOffset_y < 0) {
        pSource = SkipLines(pSource, -pDest_y - pOffset_y);
        destn_ptr = (char*)pDest->pixels;
        height += pDest_y + pOffset_y;
        pOffset_y = 0;
        pDest_y = 0;
    } else {
        destn_ptr = (char*)pDest->pixels + pDest->row_bytes * (pDest_y + pOffset_y);
    }
    if (height + pDest_y + pOffset_y > pDest->height) {
        height = pDest->height - pDest_y - pOffset_y;
    }
    if (pDest_x + pOffset_x > 0) {
        destn_ptr += pDest_x + pOffset_x;
    }
    destn_width = pDest->width;
    for (i = 0; i < height; i++) {
        number_of_chunks = *pSource;
        pSource++;
        destn_ptr2 = destn_ptr;
        x_byte = pOffset_x + pDest_x;
        for (j = 0; j < number_of_chunks; j++) {
            chunk_length = *pSource;
            pSource++;
            if (chunk_length < 0) {
                chunk_length = -chunk_length;
                old_x_byte = x_byte;
                x_byte += chunk_length;
                if (old_x_byte < 0) {
                    if (x_byte > 0) {
                        memcpy(destn_ptr2, pSource - old_x_byte, chunk_length + old_x_byte);
                        destn_ptr2 += chunk_length + old_x_byte;
                    }
                } else if (x_byte > destn_width) {
                    if (old_x_byte < destn_width) {
                        memcpy(destn_ptr2, pSource, destn_width - old_x_byte);
                    }
                } else {
                    memcpy(destn_ptr2, pSource, chunk_length);
                    destn_ptr2 += chunk_length;
                }
                pSource += chunk_length;
            } else {
                old_x_byte = x_byte;
                x_byte += chunk_length;
                if (old_x_byte < 0) {
                    if (x_byte > 0) {
                        destn_ptr2 += chunk_length + old_x_byte;
                    }
                } else {
                    destn_ptr2 += chunk_length;
                }
            }
        }
        destn_ptr += pDest->row_bytes;
    }
}

// FUNCTION: CARMA2_HW 0x0047b880
// FUNCTION: CARMA2_SW 0x0047aba0
// FUNCTION: CARMA2_CHEAT 0x0047bc00
void C2_HOOK_FASTCALL ClearEntireScreen(void) {

    if (gScreen != NULL) {
        BrPixelmapFill(gScreen, gGraf_specs[gGraf_spec_index].black_value);
    }
    BrPixelmapFill(gBack_screen, gGraf_specs[gGraf_spec_index].black_value);
    BrPixelmapFill(gDepth_buffer, 0xffffffff);
    PDScreenBufferSwap(0);
#ifdef REC2_HW
    BrPixelmapFill(gBack_screen, gGraf_specs[gGraf_spec_index].black_value);
#endif
}

// FUNCTION: CARMA2_HW 0x0047b910
// FUNCTION: CARMA2_SW 0x0047ac00
// FUNCTION: CARMA2_CHEAT 0x0047bc90
br_scalar C2_HOOK_FASTCALL DistanceFromPlane(const br_vector3* pPos, br_scalar pA, br_scalar pB, br_scalar pC, br_scalar pD) {

    return (br_scalar)fabs((pPos->v[0] * pA + pPos->v[1] * pB + pPos->v[2] * pC + pD) / (pA * pA + pB * pB + pC * pC));
}

// FUNCTION: CARMA2_HW 0x0047b960
// FUNCTION: CARMA2_SW 0x0047ac50
// FUNCTION: CARMA2_CHEAT 0x0047bce0
void C2_HOOK_FASTCALL KillSplashScreen(void) {

    if (gCurrent_splash != NULL) {
        BrMapRemove(gCurrent_splash);
        BrPixelmapFree(gCurrent_splash);
        gCurrent_splash = NULL;
    }
}

// FUNCTION: CARMA2_HW 0x0047b990
// FUNCTION: CARMA2_SW 0x0047ac80
// FUNCTION: CARMA2_CHEAT 0x0047bd10
void C2_HOOK_FASTCALL SplashScreenWith(const char* pPixmap_name) {
    br_pixelmap* map;
    tPixelFlags flags;

    map = BrMapFind(pPixmap_name);
    if (gCurrent_splash != NULL && map == gCurrent_splash) {
        return;
    }
    if (gCurrent_splash != NULL) {
        KillSplashScreen();
    }
    flags = gPixelFlags;
#ifdef REC2_SW
    gPixelFlags |= 0x8;
#endif
    gCurrent_splash = map;
    if (map == NULL) {
        gCurrent_splash = LoadPixelmap(pPixmap_name);
        BRPM_convert(gCurrent_splash, gBack_screen->type);
        if (gCurrent_splash != NULL) {
            BrMapAdd(gCurrent_splash);
        }
    }
    gPixelFlags = flags;
#ifdef REC2_SW
    if (gCurrent_splash == NULL || gCurrent_splash->map == NULL) {
        EnsureRenderPalette();
    } else {
        if (gScreen != NULL) {
            BrPixelmapFill(gScreen, gGraf_specs[gGraf_spec_index].black_value);
        }
        BrPixelmapFill(gBack_screen, gGraf_specs[gGraf_spec_index].black_value);
        BrPixelmapFill(gDepth_buffer, 0xffffffff);
        PDScreenBufferSwap(0);
        FadePaletteUp();
        PDSetPalette(gCurrent_splash->map);
    }
#endif
    if (gCurrent_splash != NULL) {
        PixelmapSwapByteOrder(gCurrent_splash);
        DrPixelmapRectangleCopyPossibleLock(gBack_screen, 0, 0, gCurrent_splash, 0, 0,
            (br_int_16)gCurrent_splash->width, (br_int_16)gCurrent_splash->height);
        PDScreenBufferSwap(0);
        BrMapRemove(gCurrent_splash);
        BrPixelmapFree(gCurrent_splash);
        gCurrent_splash = NULL;
    }
}

// FUNCTION: CARMA2_HW 0x0047ba80
// FUNCTION: CARMA2_SW 0x0047ae00
// FUNCTION: CARMA2_CHEAT 0x0047be00
void C2_HOOK_FASTCALL DRPixelmapRectangleMaskedCopy(br_pixelmap* pDest, br_int_16 pDest_x, br_int_16 pDest_y, const br_pixelmap* pSource, br_int_16 pSource_x, br_int_16 pSource_y, br_int_16 pWidth, br_int_16 pHeight) {
#ifdef REC2_SW
    int y_count;
    int x_count;
    int dest_row_wrap;
    int source_row_wrap;
    int x_delta;
    tU8 the_byte;
    tU8* source_ptr;
    tU8* dest_ptr;

    source_ptr = (tU8*)pSource->pixels + pSource->row_bytes * pSource_y + pSource_x;
    dest_ptr = (tU8*)pDest->pixels + pDest->row_bytes * pDest_y + pDest_x;
    source_row_wrap = pSource->row_bytes - pWidth;
    dest_row_wrap = pDest->row_bytes - pWidth;

    if (pDest_y < 0) {
        pHeight += pDest_y;
        if (pHeight <= 0) {
            return;
        }
        source_ptr -= pDest_y * pSource->row_bytes;
        dest_ptr -= pDest_y * pDest->row_bytes;
        pDest_y = 0;
    }
    if (pDest_y >= pDest->height) {
        return;
    }
    if (pDest_y + pHeight > pDest->height) {
        pHeight = pDest->height - pDest_y;
    }
    if (pDest_x < 0) {
        pWidth += pDest_x;
        if (pWidth <= 0) {
            return;
        }
        source_ptr -= pDest_x;
        dest_ptr -= pDest_x;
        source_row_wrap -= pDest_x;
        dest_row_wrap -= pDest_x;
        pDest_x = 0;
    }
    if (pDest_x >= pDest->width) {
        return;
    }
    if (pDest_x + pWidth > pDest->width) {
        x_delta = pDest_x + pWidth - pDest->width;
        pWidth -= x_delta;
        source_row_wrap += x_delta;
        dest_row_wrap += x_delta;
    }
    for (y_count = 0; y_count < pHeight; y_count++) {
        for (x_count = 0; x_count < pWidth; x_count++) {
            the_byte = *source_ptr;
            if (the_byte != 0) {
                *dest_ptr = the_byte;
            }
            source_ptr++;
            dest_ptr++;
        }
        source_ptr += source_row_wrap;
        dest_ptr += dest_row_wrap;
    }
#else
    int y_count;
    int x_count;
    int dest_row_wrap;
    int source_row_wrap;
    int x_delta;
    tU16 the_byte;
    tU16* source_ptr;
    tU16* dest_ptr;

    source_ptr = (tU16*)pSource->pixels + pSource->row_bytes * pSource_y / (int)sizeof(tU16) + pSource_x;
    dest_ptr = (tU16*)pDest->pixels + pDest->row_bytes * pDest_y / (int)sizeof(tU16) + pDest->base_x / (int)sizeof(tU16) + pDest_x;
    source_row_wrap = pSource->row_bytes / (int)sizeof(tU16) - pWidth;
    dest_row_wrap = pDest->row_bytes / (int)sizeof(tU16) - pWidth;

    if (pDest_y < 0) {
        pHeight += pDest_y;
        if (pHeight <= 0) {
            return;
        }
        source_ptr -= pDest_y * pSource->row_bytes / (int)sizeof(tU16);
        dest_ptr -= pDest_y * pDest->row_bytes / (int)sizeof(tU16);
        pDest_y = 0;
    }
    if (pDest_y >= pDest->height) {
        return;
    }
    if (pDest_y + pHeight > pDest->height) {
        pHeight = pDest->height - pDest_y;
    }
    if (pDest_x < 0) {
        pWidth += pDest_x;
        if (pWidth <= 0) {
            return;
        }
        source_ptr -= pDest_x;
        dest_ptr -= pDest_x;
        source_row_wrap -= pDest_x;
        dest_row_wrap -= pDest_x;
        pDest_x = 0;
    }
    if (pDest_x >= pDest->width) {
        return;
    }
    if (pDest_x + pWidth > pDest->width) {
        x_delta = pDest_x + pWidth - pDest->width;
        pWidth -= x_delta;
        source_row_wrap += x_delta;
        dest_row_wrap += x_delta;
    }
    for (y_count = 0; y_count < pHeight; y_count++) {
        for (x_count = 0; x_count < pWidth; x_count++) {
            the_byte = *source_ptr;
            if (the_byte != 0) {
                *dest_ptr = the_byte;
            }
            source_ptr++;
            dest_ptr++;
        }
        source_ptr += source_row_wrap;
        dest_ptr += dest_row_wrap;
    }
#endif
}

// FUNCTION: CARMA2_HW 0x0047bc40
// FUNCTION: CARMA2_SW 0x0047af60
// FUNCTION: CARMA2_CHEAT 0x0047bfc0
void C2_HOOK_FASTCALL DRMaskedStamp(br_int_16 pDest_x, br_int_16 pDest_y, br_pixelmap* pSource) {

    DRPixelmapRectangleMaskedCopy(gBack_screen, pDest_x, pDest_y, pSource, 0, 0, pSource->width, pSource->height);
}

// FUNCTION: CARMA2_HW 0x0047bc80
// FUNCTION: CARMA2_SW 0x0047afa0
// FUNCTION: CARMA2_CHEAT 0x0047c000
void C2_HOOK_FASTCALL DRPixelmapRectangleOnscreenCopy(br_pixelmap* pDest, br_int_16 pDest_x, br_int_16 pDest_y, const br_pixelmap* pSource, br_int_16 pSource_x, br_int_16 pSource_y, br_int_16 pWidth, br_int_16 pHeight) {
    int y_count;
    int x_count;
    int dest_row_wrap;
    int source_row_wrap;
    tPixel the_pixel;
    const tPixel* source_ptr;
    tPixel* dest_ptr;

    source_ptr = (const tPixel*)pSource->pixels + pSource->row_bytes * pSource_y / (int)sizeof(tPixel) + pSource_x;
    dest_ptr = (tPixel*)pDest->pixels + pDest->row_bytes * pDest_y / (int)sizeof(tPixel) + pDest_x;
    source_row_wrap = pSource->row_bytes / (int)sizeof(tPixel) - pWidth;
    dest_row_wrap = pDest->row_bytes / (int)sizeof(tPixel) - pWidth;

    for (y_count = 0; y_count < pHeight; y_count++) {
        for (x_count = 0; x_count < pWidth; x_count++) {
            the_pixel = *source_ptr++;
            if (the_pixel) {
                *dest_ptr++ = the_pixel;
            } else {
                dest_ptr++;
            }
        }
        dest_ptr += dest_row_wrap;
        source_ptr += source_row_wrap;
    }
}

// FUNCTION: CARMA2_HW 0x0047bd20
// FUNCTION: CARMA2_SW 0x0047b020
// FUNCTION: CARMA2_CHEAT 0x0047c0a0
void C2_HOOK_FASTCALL DRPixelmapRectangleShearedCopy(br_pixelmap* pDest, br_int_16 pDest_x, br_int_16 pDest_y, const br_pixelmap* pSource, br_int_16 pSource_x, br_int_16 pSource_y, br_int_16 pWidth, br_int_16 pHeight, int pShear) {
    int y_count;
    int x_count;
    int dest_row_wrap;
    int source_row_wrap;
    int x_delta;
    int last_shear_x;
    int current_shear_x;
    int shear_x_difference;
    tPixel the_pixel;
    tPixel* source_ptr;
    tPixel* dest_ptr;
    int current_shear;

    current_shear = 0;
    last_shear_x = 0;
    source_ptr = (tPixel*)pSource->pixels + pSource_x + pSource_y * pSource->row_bytes / (int)sizeof(tPixel);
    dest_ptr = (tPixel*)pDest->pixels + pDest_x + pDest_y * pDest->row_bytes / (int)sizeof(tPixel);
    source_row_wrap = pSource->row_bytes / (int)sizeof(tPixel) - pWidth;
    dest_row_wrap = pDest->row_bytes / (int)sizeof(tPixel) - pWidth;
    if (pDest_y < 0) {
        pHeight += pDest_y;
        if (pHeight <= 0) {
            return;
        }
        source_ptr -= pDest_y * pSource->row_bytes / (int)sizeof(tPixel);
        dest_ptr -= pDest_y * pDest->row_bytes / (int)sizeof(tPixel);
        pDest_y = 0;
    }
    if (pDest_y >= pDest->height) {
        return;
    }
    if (pHeight + pDest_y > pDest->height) {
        pHeight = pDest->height - pDest_y;
    }
    if (pDest_x < 0) {
        pWidth += pDest_x;
        if (pWidth <= 0) {
            return;
        }
        source_ptr -= pDest_x;
        dest_ptr -= pDest_x;
        source_row_wrap -= pDest_x;
        dest_row_wrap -= pDest_x;
        pDest_x = 0;
    }
    if (pDest_x >= pDest->width) {
        return;
    }
    if (pWidth + pDest_x > pDest->width) {
        x_delta = pWidth + pDest_x - pDest->width;
        pWidth -= x_delta;
        source_row_wrap += x_delta;
        dest_row_wrap += x_delta;
    }
    for (y_count = 0; y_count < pHeight; y_count++) {
        for (x_count = 0; x_count < pWidth; x_count++) {
            the_pixel = *source_ptr++;
            if (the_pixel) {
                *dest_ptr++ = the_pixel;
            } else {
                dest_ptr++;
            }
        }
        current_shear_x = current_shear >> 16;
        shear_x_difference = current_shear_x - last_shear_x;
        dest_ptr += shear_x_difference + dest_row_wrap;
        last_shear_x = current_shear_x;
        source_ptr += source_row_wrap;
        current_shear += pShear;
        pDest_x += shear_x_difference;
        if (pDest_x < 0) {
            pWidth += pDest_x;
            source_ptr -= pDest_x;
            dest_ptr -= pDest_x;
            source_row_wrap -= pDest_x;
            dest_row_wrap -= pDest_x;
            pDest_x = 0;
        }
        if (pDest_x >= pDest->width) {
            break;
        }
        if (pWidth + pDest_x > pDest->width) {
            x_delta = pWidth + pDest_x - pDest->width;
            pWidth -= x_delta;
            source_row_wrap += x_delta;
            dest_row_wrap += x_delta;
        }
    }
}

// FUNCTION: CARMA2_HW 0x0047bf90
// FUNCTION: CARMA2_SW 0x0047b250
// FUNCTION: CARMA2_CHEAT 0x0047c310
void C2_HOOK_FASTCALL DRPixelmapRectangleVScaledCopy(br_pixelmap* pDest, br_int_16 pDest_x, br_int_16 pDest_y, br_pixelmap* pSource, br_int_16 pSource_x, br_int_16 pSource_y, br_int_16 pWidth, br_int_16 pHeight) {
    int y_count;
    int x_count;
    int dest_row_wrap;
    int source_row_wrap;
    tPixel the_pixel;
    tPixel* source_ptr;
    tPixel* dest_ptr;
    tU32 source_y;
    tU32 source_y_delta;
    tU32 old_source_y;

    if (pHeight == 0) {
        return;
    }

    source_ptr = (tPixel*)pSource->pixels + (pSource->row_bytes * pSource_y / (int)sizeof(tPixel) + pSource_x);
    dest_ptr = (tPixel*)pDest->pixels + (pDest->row_bytes * pDest_y / (int)sizeof(tPixel) + pDest_x);
    source_row_wrap = pSource->row_bytes / (int)sizeof(tPixel) - pWidth;
    dest_row_wrap = pDest->row_bytes / (int)sizeof(tPixel) - pWidth;

    source_y = 0;
    source_y_delta = (pSource->height << 16) / pHeight - 0x10000;

    for (y_count = 0; y_count < pHeight; y_count++) {
        for (x_count = 0; x_count < pWidth; x_count++) {
            the_pixel = *source_ptr++;
            if (the_pixel) {
                *dest_ptr++ = the_pixel;
            } else {
                dest_ptr++;
            }
        }
        dest_ptr += dest_row_wrap;
        old_source_y = source_y;
        source_y += source_y_delta;
        source_ptr += source_row_wrap;
        source_ptr += ((source_y >> 16) - (old_source_y >> 16)) * (pSource->row_bytes / (int)sizeof(tPixel));
    }
}

// FUNCTION: CARMA2_HW 0x0047c090
// FUNCTION: CARMA2_SW 0x0047b310
// FUNCTION: CARMA2_CHEAT 0x0047c410
void C2_HOOK_FASTCALL DropInImageFromTop(br_pixelmap* pImage, int pLeft, int pTop, int pTop_clip, int pBottom_clip) {
    tS32 start_time;
    tS32 the_time;
    int drop_distance;
    int offset;
    int y;
    int src_y;
    int src_height;
    int y_diff;

    drop_distance = pImage->height - pTop_clip + pTop;
    start_time = PDGetTotalTime();
    while ((the_time = PDGetTotalTime()) < start_time + 100) {
        offset = (the_time - start_time - 100) * drop_distance / 100;
        BrPixelmapRectangleFill(gBack_screen, pLeft, pTop_clip, pImage->width, pBottom_clip - pTop_clip, 0);
        if (offset != 1000) {
            src_y = 0;
            src_height = pImage->height;
            y = offset + pTop;
            y_diff = pTop_clip - y;
            if (y_diff > 0) {
                src_y += y_diff;
                src_height -= y_diff;
                y += y_diff;
            }
            y_diff = pBottom_clip - y - pImage->height;
            if (y_diff < 0) {
                src_height += y_diff;
            }
            BrPixelmapRectangleCopy(gBack_screen, pLeft, y, pImage, 0, src_y, pImage->width, src_height);
            PDScreenBufferSwap(0);
        }
    }
    BrPixelmapRectangleFill(gBack_screen, pLeft, pTop_clip, pImage->width, pBottom_clip - pTop_clip, 0);
    src_y = 0;
    src_height = pImage->height;
    y = pTop;
    y_diff = pTop_clip - y;
    if (y_diff > 0) {
        src_y += y_diff;
        src_height -= y_diff;
        y += y_diff;
    }
    y_diff = pBottom_clip - y - pImage->height;
    if (y_diff < 0) {
        src_height += y_diff;
    }
    BrPixelmapRectangleCopy(gBack_screen, pLeft, y, pImage, 0, src_y, pImage->width, src_height);
    PDScreenBufferSwap(0);
}

// FUNCTION: CARMA2_HW 0x0047c220
// FUNCTION: CARMA2_SW 0x0047b4a0
// FUNCTION: CARMA2_CHEAT 0x0047c5a0
void C2_HOOK_FASTCALL DropOutImageThruBottom(br_pixelmap* pImage, int pLeft, int pTop, int pTop_clip, int pBottom_clip) {
    tS32 start_time;
    tS32 the_time;
    int drop_distance;
    int offset;
    int y;
    int src_y;
    int src_height;
    int y_diff;

    drop_distance = pBottom_clip - pTop;
    start_time = PDGetTotalTime();
    while ((the_time = PDGetTotalTime()) < start_time + 100) {
        offset = (the_time - start_time) * drop_distance / 100;
        BrPixelmapRectangleFill(gBack_screen, pLeft, pTop_clip, pImage->width, pBottom_clip - pTop_clip, 0);
        if (offset != 1000) {
            src_y = 0;
            src_height = pImage->height;
            y = offset + pTop;
            y_diff = pTop_clip - y;
            if (y_diff > 0) {
                src_y += y_diff;
                src_height -= y_diff;
                y += y_diff;
            }
            y_diff = pBottom_clip - y - pImage->height;
            if (y_diff < 0) {
                src_height += y_diff;
            }
            BrPixelmapRectangleCopy(gBack_screen, pLeft, y, pImage, 0, src_y, pImage->width, src_height);
            PDScreenBufferSwap(0);
        }
    }
    BrPixelmapRectangleFill(gBack_screen, pLeft, pTop_clip, pImage->width, pBottom_clip - pTop_clip, 0);
}

// FUNCTION: CARMA2_HW 0x0047c360
// FUNCTION: CARMA2_SW 0x0047b5e0
// FUNCTION: CARMA2_CHEAT 0x0047c6e0
void C2_HOOK_FASTCALL DropInImageFromBottom(br_pixelmap* pImage, int pLeft, int pTop, int pTop_clip, int pBottom_clip) {
    tS32 start_time;
    tS32 the_time;
    int drop_distance;
    int offset;
    int y;
    int src_y;
    int src_height;
    int y_diff;

    drop_distance = pBottom_clip - pTop;
    start_time = PDGetTotalTime();
    while ((the_time = PDGetTotalTime()) < start_time + 100) {
        offset = (100 - the_time + start_time) * drop_distance / 100;
        BrPixelmapRectangleFill(gBack_screen, pLeft, pTop_clip, pImage->width, pBottom_clip - pTop_clip, 0);
        if (offset != 1000) {
            src_y = 0;
            src_height = pImage->height;
            y = offset + pTop;
            y_diff = pTop_clip - y;
            if (y_diff > 0) {
                src_y += y_diff;
                src_height -= y_diff;
                y += y_diff;
            }
            y_diff = pBottom_clip - y - pImage->height;
            if (y_diff < 0) {
                src_height += y_diff;
            }
            BrPixelmapRectangleCopy(gBack_screen, pLeft, y, pImage, 0, src_y, pImage->width, src_height);
            PDScreenBufferSwap(0);
        }
    }
    BrPixelmapRectangleFill(gBack_screen, pLeft, pTop_clip, pImage->width, pBottom_clip - pTop_clip, 0);
    src_y = 0;
    src_height = pImage->height;
    y = pTop;
    y_diff = pTop_clip - y;
    if (y_diff > 0) {
        src_y += y_diff;
        src_height -= y_diff;
        y += y_diff;
    }
    y_diff = pBottom_clip - y - pImage->height;
    if (y_diff < 0) {
        src_height += y_diff;
    }
    BrPixelmapRectangleCopy(gBack_screen, pLeft, y, pImage, 0, src_y, pImage->width, src_height);
    PDScreenBufferSwap(0);
}

// FUNCTION: CARMA2_HW 0x0047c4f0
// FUNCTION: CARMA2_SW 0x0047b770
// FUNCTION: CARMA2_CHEAT 0x0047c870
void C2_HOOK_FASTCALL DropOutImageThruTop(br_pixelmap* pImage, int pLeft, int pTop, int pTop_clip, int pBottom_clip) {
    tS32 start_time;
    tS32 the_time;
    int drop_distance;
    int offset;
    int y;
    int src_y;
    int src_height;
    int y_diff;

    drop_distance = pImage->height - pTop_clip + pTop;
    start_time = PDGetTotalTime();
    while ((the_time = PDGetTotalTime()) < start_time + 100) {
        offset = (start_time - the_time) * drop_distance / 100;
        BrPixelmapRectangleFill(gBack_screen, pLeft, pTop_clip, pImage->width, pBottom_clip - pTop_clip, 0);
        if (offset != 1000) {
            src_y = 0;
            src_height = pImage->height;
            y = offset + pTop;
            y_diff = pTop_clip - y;
            if (y_diff > 0) {
                src_y += y_diff;
                src_height -= y_diff;
                y += y_diff;
            }
            y_diff = pBottom_clip - y - pImage->height;
            if (y_diff < 0) {
                src_height += y_diff;
            }
            BrPixelmapRectangleCopy(gBack_screen, pLeft, y, pImage, 0, src_y, pImage->width, src_height);
            PDScreenBufferSwap(0);
        }
    }
    BrPixelmapRectangleFill(gBack_screen, pLeft, pTop_clip, pImage->width, pBottom_clip - pTop_clip, 0);
}

// FUNCTION: CARMA2_HW 0x0047c630
// FUNCTION: CARMA2_SW 0x0047b8b0
// FUNCTION: CARMA2_CHEAT 0x0047c9b0
void C2_HOOK_FASTCALL TellyInImage(br_pixelmap* pImage, int pLeft, int pTop) {

}

// FUNCTION: CARMA2_HW 0x0047c640
// FUNCTION: CARMA2_SW 0x0047b8c0
// FUNCTION: CARMA2_CHEAT 0x0047c9c0
void C2_HOOK_FASTCALL TellyOutImage(br_pixelmap* pImage, int pLeft, int pTop) {

}

// FUNCTION: CARMA2_HW 0x0047c650
// FUNCTION: CARMA2_SW 0x0047b8d0
// FUNCTION: CARMA2_CHEAT 0x0047c9d0
int C2_HOOK_FASTCALL SwitchToHiresMode(void) {
#ifdef REC2_SW
    int result;

    if (gGraf_spec_index == 0) {
        gCurrent_graf_data = &gGraf_data[1];
        gGraf_data_index = 1;
        gReal_graf_data_index = 1;
        gGraf_spec_index = 1;
        PDSwitchToHiresMode();
        gRender_screen->pixels = gBack_screen->pixels;
        gRender_screen->row_bytes = gBack_screen->row_bytes;
        gRender_screen->width = gBack_screen->width;
        gRender_screen->height = gBack_screen->height;
        SetupDepthBuffer();
        result = 1;
    } else {
        result = 0;
    }
    DRSetPalette(gRender_palette);
    return result;
#endif
    return 0;
}

// FUNCTION: CARMA2_HW 0x0047c660
// FUNCTION: CARMA2_SW 0x0047b980
// FUNCTION: CARMA2_CHEAT 0x0047c9e0
int C2_HOOK_FASTCALL SwitchToLoresMode(void) {
#ifdef REC2_SW
    int result;

    if (gGraf_spec_index == 1) {
        gCurrent_graf_data = &gGraf_data[0];
        gGraf_data_index = 0;
        gReal_graf_data_index = 0;
        gGraf_spec_index = 0;
        PDSwitchToLoresMode();
        gRender_screen->pixels = gBack_screen->pixels;
        gRender_screen->row_bytes = gBack_screen->row_bytes;
        gRender_screen->width = gBack_screen->width;
        gRender_screen->height = gBack_screen->height;
        SetupDepthBuffer();
        result = 1;
    } else {
        result = 0;
    }
    DRSetPalette(gRender_palette);
    return result;
#endif
    return 0;
}

// FUNCTION: CARMA2_HW 0x0047c670
// FUNCTION: CARMA2_SW 0x0047ba20
// FUNCTION: CARMA2_CHEAT 0x0047c9f0
void DRPixelmapDoubledCopy(br_pixelmap* pDestn, br_pixelmap* pSource, int pSource_width, int pSource_height, int pX_offset, int pY_offset) {
    tU16* sptr;
    tU16 pixels;
    tU8* dptr;
    tU8* dptr2;
    tU8 pixel_1;
    tU8 pixel_2;
    int i;
    int j;
    int dst_row_skip;
    int src_row_skip;
    int width_over_2;

    dst_row_skip = 2 * pDestn->row_bytes - 2 * pSource_width;
    src_row_skip = (pSource->row_bytes - pSource_width) / 2;
    sptr = (tU16*)((tU8*)pSource->pixels + 2 * (pSource->row_bytes * pSource_height / 2) - 2 * src_row_skip);
    dptr = (tU8*)pDestn->pixels + (2 * pSource_height + pY_offset) * pDestn->row_bytes - pDestn->row_bytes + 2 * pSource_width;
    dptr2 = dptr - pDestn->row_bytes;
    width_over_2 = pSource_width / 2;
    for (i = 0; i < pSource_height; i++) {
        for (j = 0; j < width_over_2; j++) {
            pixels = *--sptr;
            pixel_1 = pixels >> 8;
            pixel_2 = pixels >> 0;
            *--dptr = pixel_1;
            *--dptr2 = pixel_1;
            *--dptr = pixel_1;
            *--dptr2 = pixel_1;
            *--dptr = pixel_2;
            *--dptr2 = pixel_2;
            *--dptr = pixel_2;
            *--dptr2 = pixel_2;
        }
        dptr -= dst_row_skip;
        dptr2 -= dst_row_skip;
        sptr -= src_row_skip;
    }
}

// FUNCTION: CARMA2_HW 0x0047c740
// FUNCTION: CARMA2_SW 0x0047baf0
// FUNCTION: CARMA2_CHEAT 0x0047cac0
void C2_HOOK_FASTCALL PoshDrawLine(br_pixelmap* pDestn, int pX1, float pAngle, int pY1, int pX2, int pY2, int pColour) {

    if (pColour >= 0) {
        DRDrawLine(pDestn, pX1, pY1, pX2, pY2, pColour);
    } else {
        if (pAngle >= 0.785 && pAngle <= 5.498 && (pAngle <= 2.356 || pAngle >= 3.926)) {
            if ((pAngle <= 0.785 || pAngle >= 1.57) && (pAngle <= 3.926 || pAngle >= 4.712)) {
                DRDrawLine(pDestn, pX1 - 1, pY1, pX2 - 1, pY2, -pColour - 1);
                DRDrawLine(pDestn, pX1 + 1, pY1, pX2 + 1, pY2, 1 - pColour);
            } else {
                DRDrawLine(pDestn, pX1 - 1, pY1, pX2 - 1, pY2, 1 - pColour);
                DRDrawLine(pDestn, pX1 + 1, pY1, pX2 + 1, pY2, -pColour - 1);
            }
        } else {
            DRDrawLine(pDestn, pX1, pY1 + 1, pX2, pY2 + 1, -pColour - 1);
            DRDrawLine(pDestn, pX1, pY1 - 1, pX2, pY2 - 1, 1 - pColour);
        }
        DRDrawLine(pDestn, pX1, pY1, pX2, pY2, -pColour);
    }
}

// FUNCTION: CARMA2_HW 0x0047c9c0
// FUNCTION: CARMA2_SW 0x0047bca0
// FUNCTION: CARMA2_CHEAT 0x0047cd40
void C2_HOOK_FASTCALL DrawRectangle(br_pixelmap* pMap, int pLeft, int pTop, int pRight, int pBottom, br_uint_32 pColour) {

#ifdef REC2_HW
    if (gBack_screen->type != BR_PMT_INDEX_8) {
        pColour = PaletteEntry16Bit(gRender_palette, pColour);
    }
#endif
    BrPixelmapLine(pMap, pLeft, pTop, pRight, pTop, pColour);
    BrPixelmapLine(pMap, pLeft, pBottom, pRight, pBottom, pColour);
    BrPixelmapLine(pMap, pLeft, pTop, pLeft, pBottom, pColour);
    BrPixelmapLine(pMap, pRight, pTop, pRight, pBottom, pColour);
}

// FUNCTION: CARMA2_HW 0x0047ca50
// FUNCTION: CARMA2_SW 0x0047bd10
// FUNCTION: CARMA2_CHEAT 0x0047cdd0
void C2_HOOK_FASTCALL DrawRRectangle(br_pixelmap* pPixelmap, int pLeft, int pTop, int pRight, int pBottom, br_uint_32 pColour) {

    BrPixelmapLine(pPixelmap, pLeft + 1, pTop, pRight - 1, pTop, pColour);
    BrPixelmapLine(pPixelmap, pLeft + 1, pBottom, pRight - 1, pBottom, pColour);
    BrPixelmapLine(pPixelmap, pLeft, pTop + 1, pLeft, pBottom - 1, pColour);
    BrPixelmapLine(pPixelmap, pRight, pTop + 1, pRight, pBottom - 1, pColour);
}

#ifdef REC2_HW
// FUNCTION: CARMA2_HW 0x0047cad0
// FUNCTION: CARMA2_CHEAT 0x0047ce50
void C2_HOOK_FASTCALL DeviouslyDimRectangle(br_pixelmap* pPixelmap, int pLeft, int pTop, int pRight, int pBottom, int pKnock_out_corners) {

    gDim_model->vertices[1].p.v[0] = (float)pLeft;
    gDim_model->vertices[0].p.v[0] = gDim_model->vertices[1].p.v[0];
    gDim_model->vertices[3].p.v[0] = (float)pRight;
    gDim_model->vertices[2].p.v[0] = gDim_model->vertices[3].p.v[0];
    gDim_model->vertices[3].p.v[1] = -((float)pTop);
    gDim_model->vertices[0].p.v[1] = gDim_model->vertices[3].p.v[1];
    gDim_model->vertices[2].p.v[1] = -((float)pBottom);
    gDim_model->vertices[1].p.v[1] = gDim_model->vertices[2].p.v[1];
    BrModelUpdate(gDim_model, BR_MODU_VERTEX_POSITIONS);
    gDim_actor->render_style = BR_RSTYLE_FACES;
    if (gDim_actor->prev == NULL) {
        BrActorAdd(g2d_camera, gDim_actor);
    }
    BrZsbSceneRender(g2d_camera, g2d_camera, gBack_screen, gDepth_buffer);
    if (gDim_actor->parent != NULL) {
        BrActorRemove(gDim_actor);
    }
    gDim_actor->render_style = BR_RSTYLE_NONE;
}
#endif

// FUNCTION: CARMA2_HW 0x0047cbd0
// FUNCTION: CARMA2_SW 0x0047bd90
// FUNCTION: CARMA2_CHEAT 0x0047cf50
void C2_HOOK_CDECL DimRectangle(br_pixelmap* pPixelmap, int pLeft, int pTop, int pRight, int pBottom, int pKnock_out_corners) {
    tU8* ptr;
    tU8* depth_table_ptr;
    tU8* right_ptr;
    int y;
    int line_skip;
    int width;

#ifdef REC2_HW
    if (gDevious_2d) {
        DeviouslyDimRectangle(pPixelmap, pLeft, pTop, pRight, pBottom, pKnock_out_corners);
        return;
    }
#endif
    ptr = (tU8*)pPixelmap->pixels + pLeft + pPixelmap->row_bytes * pTop;
    line_skip = pPixelmap->row_bytes - pRight + pLeft;
    depth_table_ptr = (tU8*)gDepth_shade_table->pixels + gDepth_shade_table->row_bytes * gDim_amount;
    width = pRight - pLeft;
    if (pKnock_out_corners) {
        ptr++;
        for (right_ptr = ptr + width - 2; ptr < right_ptr; ptr++) {
            *ptr = depth_table_ptr[*ptr];
        }
        ptr += line_skip + 1;
        for (y = pTop + 1; y < pBottom - 1; y++, ptr += line_skip) {
            for (right_ptr = ptr + width; ptr < right_ptr; ptr++) {
                *ptr = depth_table_ptr[*ptr];
            }
        }
        ptr++;
        for (right_ptr = ptr + width - 2; ptr < right_ptr; ptr++) {
            *ptr = depth_table_ptr[*ptr];
        }
    } else {
        for (y = pTop; y < pBottom; y++) {
            for (right_ptr = ptr + width; ptr < right_ptr; ptr++) {
                *ptr = depth_table_ptr[*ptr];
            }
            ptr += line_skip;
        }
    }
}

// FUNCTION: CARMA2_HW 0x0047cce0
// FUNCTION: CARMA2_SW 0x0047be70
// FUNCTION: CARMA2_CHEAT 0x0047d060
void C2_HOOK_FASTCALL DimRectangleClipped(br_pixelmap* pPixelmap, int pLeft, int pTop, int pRight, int pBottom, int pKnock_out_corners) {

    if (pLeft < 0) {
        pLeft = 0;
    }
    if (pTop < 0) {
        pTop = 0;
    }
    if (pRight > pPixelmap->width) {
        pRight = pPixelmap->width;
    }
    if (pBottom > pPixelmap->height) {
        pBottom = pPixelmap->height;
    }
    if (pLeft < pRight && pTop < pBottom) {
        DimRectangle(pPixelmap, pLeft, pTop, pRight, pBottom, pKnock_out_corners);
    }
}

inline void C2_HOOK_FASTCALL DR8BitPixelmapRotatedAndFeatheredCopy(br_matrix23* pMat, br_pixelmap* pDest, tS16 pDest_x, tS16 pDest_y, br_pixelmap* pSrc, tS16 pSrc_x, tS16 pSrc_y, tS16 pSrc_width, tS16 pSrc_height, int pTrans) {
    int width_div_2;
    int width_near1;
    int width_near2;
    int width_near3;
    int height_div_2;
    int height_near1;
    int height_near2;
    int height_near3;
    int dx;
    int dy;
    int dx_bit0;
    int dy_bit1;
    tU8 src_pix;
    tU8* ptr_write;
    float src_f_x;
    float src_f_y;
    float start_x;
    float start_y;
    float offset_x;
    float offset_y;
    float half_height;
    float f_dy;

    width_div_2 = pSrc_width / 2;
    height_div_2 = pSrc_height / 2;
    width_near1 = width_div_2 - pSrc_width / 24;
    width_near2 = width_div_2 - pSrc_width / 12;
    width_near3 = width_div_2 - pSrc_width * 3 / 24;
    height_near1 = height_div_2 - pSrc_height / 24;
    height_near2 = height_div_2 - pSrc_height / 12;
    height_near3 = height_div_2 - pSrc_height * 3 / 24;
    start_x = pSrc_x;
    start_y = pSrc_y;
#if defined(_MSC_VER) && _MSC_VER >= 1400
#pragma warning(push)
#pragma warning(disable : 4244) // '=' : conversion from 'double ' to 'float ', possible loss of data
#endif
    half_height = pSrc_height / 2.;
#if defined(_MSC_VER) && _MSC_VER >= 1400
#pragma warning(pop)
#endif
    offset_x = -(pMat->m[0][0] * width_div_2);
    offset_y = -(width_div_2 * pMat->m[1][0]);
    for (dy = -height_div_2; dy < height_div_2; dy++) {
#if defined(_MSC_VER) && _MSC_VER >= 1400
#pragma warning(push)
#pragma warning(disable : 4244) // '=' : conversion from 'int ' to 'float ', possible loss of data
#endif
        f_dy = dy;
#if defined(_MSC_VER) && _MSC_VER >= 1400
#pragma warning(pop)
#endif
        src_f_x = offset_x - f_dy * pMat->m[0][1] + start_x;
        src_f_y = f_dy * pMat->m[1][1] - offset_y + half_height + start_y;
        ptr_write = (tU8*)pDest->pixels + (pDest_y + dy + height_div_2) * pDest->row_bytes + pDest_x;
        for (dx = -width_div_2; dx < width_div_2; dx++, ptr_write++) {
            src_pix = ((tU8*)pSrc->pixels)[(int)src_f_y * pSrc->row_bytes + width_div_2 + (int)src_f_x];
            src_f_x += pMat->m[0][0];
            src_f_y -= pMat->m[1][0];
            if (pTrans) {
                *ptr_write = ((tU8*)gBlend50_table->pixels)[(src_pix << 8) + *ptr_write];
            } else {
                dx_bit0 = (src_pix & 0x1) - (*ptr_write & 0x1) + dx;
                dy_bit1 = ((src_pix >> 1) & 0x1) - ((*ptr_write >> 1) & 0x1) + dy;
                if (dx_bit0 >= -width_div_2 && dx_bit0 <= width_div_2 && dy_bit1 >= -height_div_2 && dy_bit1 <= height_div_2) {
                    if (dx_bit0 < -width_near1 || dx_bit0 > width_near1 || dy_bit1 < -height_near1 || dy_bit1 > height_near1) {
                        *ptr_write = ((tU8*)gBlend25_table->pixels)[(src_pix << 8) + *ptr_write];
                    } else if (dx_bit0 < -width_near2 || dx_bit0 > width_near2 || dy_bit1 < -height_near2 || dy_bit1 > height_near2) {
                        *ptr_write = ((tU8*)gBlend50_table->pixels)[(src_pix << 8) + *ptr_write];
                    } else if (dx_bit0 < -width_near3 || dx_bit0 > width_near3 || dy_bit1 < -height_near3 || dy_bit1 > height_near3) {
                        *ptr_write = ((tU8*)gBlend75_table->pixels)[(src_pix << 8) + *ptr_write];
                    } else {
                        *ptr_write = src_pix;
                    }
                }
            }
        }
    }
}

#ifdef REC2_MATCHING
#pragma auto_inline(off)
#endif

// FUNCTION: CARMA2_HW 0x0047d0d0
// FUNCTION: CARMA2_SW 0x0047c260
// FUNCTION: CARMA2_CHEAT 0x0047d450
void C2_HOOK_FASTCALL DR16BitPixelmapRotatedAndFeatheredCopy(br_matrix23* pMat, br_pixelmap* pDest, tS16 pDest_x, tS16 pDest_y, br_pixelmap* pSrc, tS16 pSrc_x, tS16 pSrc_y, tS16 pSrc_width, tS16 pSrc_height, int pTrans) {
    int width_div_2;
    int height_div_2;
    int dx;
    int dy;
    tU16* ptr_write;
    float src_f_x;
    float src_f_y;
    float start_x;
    float start_y;
    float offset_x;
    float offset_y;
    float half_height;
    float f_dy;

    width_div_2 = pSrc_width / 2;
    height_div_2 = pSrc_height / 2;
    start_x = pSrc_x;
    start_y = pSrc_y;
#if defined(_MSC_VER) && _MSC_VER >= 1400
#pragma warning(push)
#pragma warning(disable : 4244) // '=' : conversion from 'double ' to 'float ', possible loss of data
#endif
    half_height = pSrc_height / 2.;
#if defined(_MSC_VER) && _MSC_VER >= 1400
#pragma warning(pop)
#endif
    offset_x = -(pMat->m[0][0] * width_div_2);
    offset_y = -(width_div_2 * pMat->m[1][0]);
    for (dy = -height_div_2; dy < height_div_2; dy++) {
#if defined(_MSC_VER) && _MSC_VER >= 1400
#pragma warning(push)
#pragma warning(disable : 4244) // '=' : conversion from 'int ' to 'float ', possible loss of data
#endif
        f_dy = dy;
#if defined(_MSC_VER) && _MSC_VER >= 1400
#pragma warning(pop)
#endif
        src_f_x = offset_x - f_dy * pMat->m[0][1] + start_x;
        src_f_y = f_dy * pMat->m[1][1] - offset_y + half_height + start_y;
        ptr_write = (tU16*)((tU8*)pDest->pixels + (pDest_y + dy + height_div_2) * pDest->row_bytes * 2 / 2 + pDest_x * 2);
        for (dx = -width_div_2; dx < width_div_2; dx++) {
            *ptr_write = ((tU16*)pSrc->pixels)[(int)src_f_y * pSrc->row_bytes / 2 + width_div_2 + (int)src_f_x];
            ptr_write++;
            src_f_x += pMat->m[0][0];
            src_f_y -= pMat->m[1][0];
        }
    }
}

#ifdef REC2_MATCHING
#pragma auto_inline(on)
#endif

// FUNCTION: CARMA2_HW 0x0047cd40
// FUNCTION: CARMA2_SW 0x0047bed0
// FUNCTION: CARMA2_CHEAT 0x0047d0c0
void C2_HOOK_FASTCALL DRPixelmapRotatedAndFeatheredCopy(br_matrix23* pMat, br_pixelmap* pDest, tS16 pDest_x, tS16 pDest_y, br_pixelmap* pSrc, tS16 pSrc_x, tS16 pSrc_y, tS16 pSrc_width, tS16 pSrc_height, int pTrans) {

    if (pDest->type == BR_PMT_INDEX_8) {
        DR8BitPixelmapRotatedAndFeatheredCopy(pMat, pDest, pDest_x, pDest_y, pSrc, pSrc_x, pSrc_y, pSrc_width, pSrc_height, pTrans);
    } else {
        DR16BitPixelmapRotatedAndFeatheredCopy(pMat, pDest, pDest_x, pDest_y, pSrc, pSrc_x, pSrc_y, pSrc_width, pSrc_height, pTrans);
    }
}

// DRPixelmapBlendedLine

#ifdef REC2_MATCHING
#pragma auto_inline(off)
#endif

// FUNCTION: CARMA2_SW 0x0047c440
void C2_HOOK_FASTCALL DR8BitPixelmapBlendedLine(br_pixelmap* pDest, int pX1, int pY1, int pX2, int pY2, int pColour, br_pixelmap *pPalette) {
    int dx;
    int dy;
    int incr1;
    int incr2;
    int D;
    int x;
    int y;
    int xend;
    int c;
    int pixels_left;
    int x1;
    int y1;
    int sign_x;
    int sign_y;
    int step;
    int reverse;
    int i;
    int temp;
    br_int_16 max_x;
    br_int_16 max_y;
    tU8* ptr;

#define BLENDED_PLOT(X, Y)                                                  \
    do {                                                                    \
        if (reverse) {                                                      \
            ptr = (tU8*)pDest->pixels + (Y) + (X) * pDest->row_bytes;       \
        } else {                                                            \
            ptr = (tU8*)pDest->pixels + (X) + (Y) * pDest->row_bytes;       \
        }                                                                   \
        *ptr = ((tU8*)pPalette->pixels)[*ptr + pColour];                    \
    } while (0)

    max_y = pDest->height - 1;
    pColour <<= 8;
    max_x = pDest->width - 1;
    if (pX1 > pX2) {
        temp = pX1;
        pX1 = pX2;
        pX2 = temp;
        temp = pY1;
        pY1 = pY2;
        pY2 = temp;
    }
    if (pX2 < 0 || pX1 > max_x) {
        return;
    }
    if (pY1 < pY2) {
        if (pY2 < 0 || pY1 > max_y) {
            return;
        }
        if (pY1 < 0) {
            pX1 += -(pX2 - pX1) * pY1 / (unsigned int)(pY2 - pY1);
            if (pX1 > max_x) {
                return;
            }
            pY1 = 0;
        }
        if (pY2 > max_y) {
            pX2 -= (pY2 - max_y) * (pX2 - pX1) / (unsigned int)(pY2 - pY1);
            if (pX2 < 0) {
                return;
            }
            pY2 = max_y;
        }
        if (pX1 < 0) {
            pY1 += -(pY2 - pY1) * pX1 / (unsigned int)(pX2 - pX1);
            pX1 = 0;
        }
        if (pX2 > max_x) {
            pY2 -= (pX2 - max_x) * (pY2 - pY1) / (unsigned int)(pX2 - pX1);
            pX2 = max_x;
        }
    } else {
        if (pY1 < 0 || pY2 > max_y) {
            return;
        }
        if (pY1 > max_y) {
            pX1 += (pY1 - max_y) * (pX2 - pX1) / (unsigned int)(pY1 - pY2);
            if (pX1 > max_x) {
                return;
            }
            pY1 = max_y;
        }
        if (pY2 < 0) {
            pX2 -= -(pX2 - pX1) * pY2 / (unsigned int)(pY1 - pY2);
            if (pX2 < 0) {
                return;
            }
            pY2 = 0;
        }
        if (pX1 < 0) {
            pY1 -= -(pY1 - pY2) * pX1 / (unsigned int)(pX2 - pX1);
            pX1 = 0;
        }
        if (pX2 > max_x) {
            pY2 += (pX2 - max_x) * (pY1 - pY2) / (unsigned int)(pX2 - pX1);
            pX2 = max_x;
        }
    }
    BrPixelmapPixelSize(pDest);

    if (pX2 - pX1 < 0) {
        sign_x = -1;
    } else {
        sign_x = 1;
    }
    dx = (pX2 - pX1) * sign_x;
    if (pY2 - pY1 < 0) {
        sign_y = -1;
    } else {
        sign_y = 1;
    }
    dy = (pY2 - pY1) * sign_y;
    if (dx == 0 && dy == 0) {
        ptr = (tU8*)pDest->pixels + pY1 * pDest->row_bytes + pX1;
        *ptr = ((tU8*)pPalette->pixels)[*ptr + pColour];
        return;
    }
    if (sign_x == sign_y) {
        step = 1;
    } else {
        step = -1;
    }
    if (dy > dx) {
        pX1 ^= pY1;
        pY1 ^= pX1;
        pX1 ^= pY1;
        pX2 ^= pY2;
        pY2 ^= pX2;
        pX2 ^= pY2;
        dx ^= dy;
        dy ^= dx;
        dx ^= dy;
        reverse = 1;
    } else {
        reverse = 0;
    }
    if (pX1 > pX2) {
        x = pX2;
        y = pY2;
        x1 = pX1;
        y1 = pY1;
    } else {
        x = pX1;
        y = pY1;
        x1 = pX2;
        y1 = pY2;
    }

    xend = (dx - 1) / 4;
    pixels_left = (dx - 1) % 4;
    BLENDED_PLOT(x, y);
    BLENDED_PLOT(x1, y1);
    incr2 = 4 * dy - 2 * dx;
    if (incr2 < 0) {
        c = 2 * dy;
        incr1 = 2 * c;
        D = incr1 - dx;

        for (i = 0; i < xend; i++) {
            ++x;
            --x1;
            if (D < 0) {
                BLENDED_PLOT(x, y);
                BLENDED_PLOT(++x, y);
                BLENDED_PLOT(x1, y1);
                BLENDED_PLOT(--x1, y1);
                D += incr1;
            } else {
                if (D < c) {
                    BLENDED_PLOT(x, y);
                    BLENDED_PLOT(++x, y += step);
                    BLENDED_PLOT(x1, y1);
                    BLENDED_PLOT(--x1, y1 -= step);
                } else {
                    BLENDED_PLOT(x, y += step);
                    BLENDED_PLOT(++x, y);
                    BLENDED_PLOT(x1, y1 -= step);
                    BLENDED_PLOT(--x1, y1);
                }
                D += incr2;
            }
        }

        if (pixels_left) {
            if (D < 0) {
                BLENDED_PLOT(++x, y);
                if (pixels_left > 1) {
                    BLENDED_PLOT(++x, y);
                }
                if (pixels_left > 2) {
                    BLENDED_PLOT(--x1, y1);
                }
            } else {
                if (D < c) {
                    BLENDED_PLOT(++x, y);
                    if (pixels_left > 1) {
                        BLENDED_PLOT(++x, y += step);
                    }
                    if (pixels_left > 2) {
                        BLENDED_PLOT(--x1, y1);
                    }
                } else {
                    BLENDED_PLOT(++x, y += step);
                    if (pixels_left > 1) {
                        BLENDED_PLOT(++x, y);
                    }
                    if (pixels_left > 2) {
                        BLENDED_PLOT(--x1, y1 -= step);
                    }
                }
            }
        }
    } else {
        c = 2 * (dy - dx);
        incr1 = 2 * c;
        D = incr1 + dx;
        for (i = 0; i < xend; i++) {
            ++x;
            --x1;
            if (D > 0) {
                BLENDED_PLOT(x, y += step);
                BLENDED_PLOT(++x, y += step);
                BLENDED_PLOT(x1, y1 -= step);
                BLENDED_PLOT(--x1, y1 -= step);
                D += incr1;
            } else {
                if (D < c) {
                    BLENDED_PLOT(x, y);
                    BLENDED_PLOT(++x, y += step);
                    BLENDED_PLOT(x1, y1);
                    BLENDED_PLOT(--x1, y1 -= step);
                } else {
                    BLENDED_PLOT(x, y += step);
                    BLENDED_PLOT(++x, y);
                    BLENDED_PLOT(x1, y1 -= step);
                    BLENDED_PLOT(--x1, y1);
                }
                D += incr2;
            }
        }
        if (pixels_left) {
            if (D > 0) {
                BLENDED_PLOT(++x, y += step);
                if (pixels_left > 1) {
                    BLENDED_PLOT(++x, y += step);
                }
                if (pixels_left > 2) {
                    BLENDED_PLOT(--x1, y1 -= step);
                }
            } else {
                if (D < c) {
                    BLENDED_PLOT(++x, y);
                    if (pixels_left > 1) {
                        BLENDED_PLOT(++x, y += step);
                    }
                    if (pixels_left > 2) {
                        BLENDED_PLOT(--x1, y1);
                    }
                } else {
                    BLENDED_PLOT(++x, y += step);
                    if (pixels_left > 1) {
                        BLENDED_PLOT(++x, y);
                    }
                    if (pixels_left > 2) {
                        if (D > c) {
                            BLENDED_PLOT(--x1, y1 -= step);
                        } else {
                            BLENDED_PLOT(--x1, y1);
                        }
                    }
                }
            }
        }
    }
#undef BLENDED_PLOT
}

#ifdef REC2_MATCHING
#pragma auto_inline(on)
#endif

// FUNCTION: CARMA2_HW 0x0047d260
// FUNCTION: CARMA2_SW 0x0047c3e0
// FUNCTION: CARMA2_CHEAT 0x0047d5e0
void C2_HOOK_FASTCALL DRPixelmapBlendedLine(br_pixelmap* pDest, int pX1, int pY1, int pX2, int pY2, br_uint_32 pColour, br_pixelmap* pPalette) {
#ifdef REC2_HW
    (void)pPalette;
    DRDrawLine(pDest, pX1, pY1, pX2, pY2, (int)pColour);
#endif
#ifdef REC2_SW
    if ((uintptr_t)pPalette != (uintptr_t)(-1)) {
        if (pPalette == NULL) {
            DRDrawLine(pDest, pX1, pY1, pX2, pY2, pColour);
        } else if (pDest->type == BR_PMT_INDEX_8) {
            DR8BitPixelmapBlendedLine(pDest, pX1, pY1, pX2, pY2, pColour, pPalette);
        } else {
            DR8BitPixelmapBlendedLine(pDest, pX1, pY1, pX2, pY2, pColour, NULL);
        }
    }
#endif
}

inline void C2_HOOK_FASTCALL DR8BitFancyDrawLine(br_pixelmap* pMap, int pX1, int pY1, int pX2, int pY2, br_uint_32 pColour, tU32 pTime_period) {
    int anim_index;
    int dy;
    int dx;
    float adx;
    float ady;

    dx = pX2 - pX1;
    dy = pY2 - pY1;
    anim_index = (PDGetTotalTime() / pTime_period) % BR_ASIZE(gFancy_line_side_palette_indexes);
    DRPixelmapBlendedLine(pMap, pX1, pY1, pX2, pY2, pColour, gBlend_palettes[gFancy_line_center_palette_indexes[anim_index]]);
    adx = (float)fabs(dx);
    ady = (float)fabs(dy);
    if (adx > ady) {
        DRPixelmapBlendedLine(pMap, pX1, pY1 - 1, pX2, pY2 - 1, pColour, gBlend_palettes[gFancy_line_side_palette_indexes[anim_index]]);
        DRPixelmapBlendedLine(pMap, pX1, pY1 + 1, pX2, pY2 + 1, pColour, gBlend_palettes[gFancy_line_side_palette_indexes[anim_index]]);
    } else {
        DRPixelmapBlendedLine(pMap, pX1 - 1, pY1, pX2 - 1, pY2, pColour, gBlend_palettes[gFancy_line_side_palette_indexes[anim_index]]);
        DRPixelmapBlendedLine(pMap, pX1 + 1, pY1, pX2 + 1, pY2, pColour, gBlend_palettes[gFancy_line_side_palette_indexes[anim_index]]);
    }
}

// FUNCTION: CARMA2_HW 0x0047d2b0
// FUNCTION: CARMA2_SW 0x0047d550
// FUNCTION: CARMA2_CHEAT 0x0047d630
// STUB: CARMA2_CHEAT 0x0047d630
void C2_HOOK_FASTCALL FancyDrawLine(br_pixelmap* pMpDestap, int pX1, int pY1, int pX2, int pY2, br_uint_32 pColour, tU32 pTime_period) {

    if (pMpDestap->type == BR_PMT_INDEX_8) {
        DR8BitFancyDrawLine(pMpDestap, pX1, pY1, pX2, pY2, pColour, pTime_period);
#ifdef REC2_HW
    } else {
        BrPixelmapLine(pMpDestap, pX1, pY1, pX2, pY2, PaletteEntry16Bit(gRender_palette, pColour));
#endif
    }
}

inline void C2_HOOK_FASTCALL DRPixelmapCopyMapBlack8Bit(br_pixelmap* pDest, br_pixelmap* pSrc) {
    int dest_skip;
    int src_skip;
    tU8* dest_pixels;
    tU8* src_pixels;
    int dwords;
    int i;
    int y;
    tU8 p0;
    tU8 p1;
    tU8 p2;
    tU8 p3;

    dest_pixels = pDest->pixels;
    src_pixels = pSrc->pixels;
    src_skip = pSrc->row_bytes - pSrc->width;
    dest_skip = pDest->row_bytes - pDest->width;
    dwords = pSrc->width / 4;
    for (y = 0; y < pSrc->height; y++) {
        for (i = dwords; i > 0; i--) {
            p0 = *src_pixels++;
            p1 = *src_pixels++;
            p2 = *src_pixels++;
            p3 = *src_pixels++;
            if (p0 != 0) {
                *dest_pixels = p0;
            } else {
                *dest_pixels = 0xf0;
            }
            dest_pixels++;
            if (p1 != 0) {
                *dest_pixels = p1;
            } else {
                *dest_pixels = 0xf0;
            }
            dest_pixels++;
            if (p2 != 0) {
                *dest_pixels = p2;
            } else {
                *dest_pixels = 0xf0;
            }
            dest_pixels++;
            if (p3 != 0) {
                *dest_pixels = p3;
            } else {
                *dest_pixels = 0xf0;
            }
            dest_pixels++;
        }
        src_pixels += src_skip;
        dest_pixels += dest_skip;
    }
}

// FUNCTION: CARMA2_HW 0x0047d5b0
// FUNCTION: CARMA2_SW 0x0047d880
// FUNCTION: CARMA2_CHEAT 0x0047d930
void C2_HOOK_FASTCALL DRPixelmapCopyMapBlack(br_pixelmap* pDest, br_pixelmap* pSrc) {
    if (pDest->type == BR_PMT_INDEX_8) {
        DRPixelmapCopyMapBlack8Bit(pDest, pSrc);
    } else {
        BrPixelmapCopy(pDest, pSrc);
    }
}

// FUNCTION: CARMA2_HW 0x0047d6a0
// FUNCTION: CARMA2_CHEAT 0x0047da20
void C2_HOOK_FASTCALL DisableLights(void) {
    int i;

    for (i = 0; i < gNumber_of_lights; i++) {
        BrLightDisable(gLight_array[i]);
    }
}

// FUNCTION: CARMA2_HW 0x0047d6d0
// FUNCTION: CARMA2_CHEAT 0x0047da50
void C2_HOOK_FASTCALL EnableLights(void) {
    int i;

    for (i = 0; i < gNumber_of_lights; i++) {
        BrLightEnable(gLight_array[i]);
    }
}

// FUNCTION: CARMA2_HW 0x0047d700
// FUNCTION: CARMA2_CHEAT 0x0047da80
void C2_HOOK_FASTCALL DRPixelmap16Copy(br_pixelmap* pDest, br_pixelmap* pSource, br_uint_16 pDest_x, br_uint_16 pDest_y, br_uint_16 pWidth, br_uint_16 pHeight) {
    int x;
    int y;
    tU16* source_ptr;
    tU16* dest_ptr;

    C2_HOOK_BUG_ON(sizeof(tU16) != 2);

    for (y = 0; y < pHeight; y++) {
        source_ptr = (tU16*)((tU8*)pSource->pixels + y * pSource->row_bytes);
        dest_ptr = (tU16*)((tU8*)pDest->pixels + (pDest_y + y) * pDest->row_bytes);
        for (x = 0; x < pWidth; x++) {
            gScreen_row_buffer[x] = source_ptr[x];
        }
        memcpy(dest_ptr, gScreen_row_buffer, pWidth * sizeof(gScreen_row_buffer[0]));
    }
}

// FUNCTION: CARMA2_HW 0x0047d7b0
// FUNCTION: CARMA2_SW 0x0047d970
// FUNCTION: CARMA2_CHEAT 0x0047db30
void C2_HOOK_FASTCALL DRPixelmapBlendyCopy(br_pixelmap* pDest, br_int_16 pDest_x, br_int_16 pDest_y, br_pixelmap* pSource) {
    int x;
    int y;
    tU8* dest_ptr;

    for (y = 0; y < pSource->height; y++) {
        dest_ptr = (tU8*)pDest->pixels + (pDest_y + y) * pDest->row_bytes + pDest_x;
        for (x = 0; x < pSource->width; x++, dest_ptr++) {
            *dest_ptr = ((tU8*)gBlend75_table->pixels)[*dest_ptr + 256 * ((tU8*)pSource->pixels)[y * pSource->row_bytes + x]];
        }
    }
}
