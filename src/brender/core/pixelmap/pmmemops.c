/*
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at https://mozilla.org/MPL/2.0/.
 *
 * Copyright 2022-2026 rec2 developers
 */

#include "pmmemops.h"

#include "brender/br_defs.h"

#include "c2_stdlib.h"
#include "c2_string.h"


// GLOBAL: CARMA2_HW 0x0066fd0c
// GLOBAL: CARMA2_SW 0x0066a49c
// GLOBAL: CARMA2_CHEAT 0x006775bc
br_uint_8 g_startMasks[9] = {
    0xff, 0x7f, 0x3f, 0x1f,
    0x0f, 0x07, 0x03, 0x01,
    0x00,
};

// GLOBAL: CARMA2_HW 0x0066fd15
// GLOBAL: CARMA2_SW 0x0066a4a5
// GLOBAL: CARMA2_CHEAT 0x006775c5
br_uint_8 g_endMasks[9] = {
    0x00,
    0x80, 0xc0, 0xe0, 0xf0,
    0xf8, 0xfc, 0xfe, 0xff,
};

// GLOBAL: CARMA2_HW 0x0066fd1e
// GLOBAL: CARMA2_SW 0x0066a4ae
// GLOBAL: CARMA2_CHEAT 0x006775ce
br_uint_16 fpu_cw = 0x1f3f;

#define WRITE_COLOUR_U8(DEST, COLOUR)               \
    do {                                            \
        *(br_uint_8*)(DEST) = (br_uint_8)(COLOUR);  \
    } while (0)
#define WRITE_COLOUR_U16(DEST, COLOUR)                  \
    do {                                                \
        *(br_uint_16*)(DEST) = (br_uint_16)(COLOUR);    \
    } while (0)
#define WRITE_COLOUR_U24(DEST, COLOUR)  \
    do {                                \
        ((br_uint_8*)(DEST))[0] = b0;   \
        ((br_uint_8*)(DEST))[1] = b1;   \
        ((br_uint_8*)(DEST))[2] = b2;   \
    } while (0)
#define WRITE_COLOUR_U32(DEST, COLOUR)                  \
    do {                                                \
        *(br_uint_32*)(DEST) = (br_uint_32)(COLOUR);    \
    } while (0)

#define COLOR_BITS_BYTE(SIZE, WRITE, BITS, DEST, SRC, COLOUR)   \
    do {                                                        \
        if ((BITS) & 0x80) {                                    \
            WRITE(((br_uint_8*)(DEST) + 0 * (SIZE)), COLOUR);   \
        }                                                       \
        if ((BITS) & 0x40) {                                    \
            WRITE(((br_uint_8*)(DEST) + 1 * (SIZE)), COLOUR);   \
        }                                                       \
        if ((BITS) & 0x20) {                                    \
            WRITE(((br_uint_8*)(DEST) + 2 * (SIZE)), COLOUR);   \
        }                                                       \
        if ((BITS) & 0x10) {                                    \
            WRITE(((br_uint_8*)(DEST) + 3 * (SIZE)), COLOUR);   \
        }                                                       \
        if ((BITS) & 0x08) {                                    \
            WRITE(((br_uint_8*)(DEST) + 4 * (SIZE)), COLOUR);   \
        }                                                       \
        if ((BITS) & 0x04) {                                    \
            WRITE(((br_uint_8*)(DEST) + 5 * (SIZE)), COLOUR);   \
        }                                                       \
        if ((BITS) & 0x02) {                                    \
            WRITE(((br_uint_8*)(DEST) + 6 * (SIZE)), COLOUR);   \
        }                                                       \
        if ((BITS) & 0x01) {                                    \
            WRITE(((br_uint_8*)(DEST) + 7 * (SIZE)), COLOUR);   \
        }                                                       \
    } while (0)

#define COLOR_BITS_BLOCK(SIZE, WRITE, SRC, DEST, COLOUR)                                                    \
    do {                                                                                                    \
        br_uint_8* src_ptr = (SRC);                                                                         \
        void* dest_ptr = (DEST);                                                                            \
        for (; height != 0; height--, src_ptr += s_stride, dest_ptr = (br_uint_8*)dest_ptr + dest_stride) { \
            br_uint_32 remaining_row = row_bytes;                                                           \
            br_uint_8 bits = *src_ptr & start_mask;                                                         \
                                                                                                            \
            for (; remaining_row >= 0; remaining_row--) {                                                   \
                COLOR_BITS_BYTE((SIZE), WRITE, bits, dest_ptr, src_ptr, (COLOUR));                          \
                ++src_ptr;                                                                                  \
                dest_ptr = (br_uint_8*)dest_ptr + 8 * (SIZE);                                               \
                bits = *src_ptr;                                                                            \
                if (remaining_row == 0) {                                                                   \
                    bits &= end_mask;                                                                       \
                }                                                                                           \
            }                                                                                               \
        }                                                                                                   \
    } while (0)

// FUNCTION: CARMA2_HW 0x0053df30
// FUNCTION: CARMA2_SW 0x005395d0
// FUNCTION: CARMA2_CHEAT 0x00543b20
C2_MATCHING_NAKED void C2_HOOK_CDECL pm_mem_copy_bits(void* dest, br_uint_32 qual, br_uint_32 dest_stride, void* src, br_uint_32 s_stride, br_uint_32 start_bit, br_uint_32 end_bit, br_uint_32 height, br_uint_32 bpp, br_uint_32 colour) {
#ifdef REC2_MATCHING
    __asm {
        push ebp
        mov ebp, esp
        push ebx
        push esi
        push edi
        push es
        mov edi, dword ptr [ebp+0x8]
        mov esi, dword ptr [ebp+0x14]
        mov edx, dword ptr [ebp+0x1c]
        mov ecx, dword ptr [ebp+0x20]
        mov eax, ecx
        shr ecx, 0x3
        and eax, 0x7
        mov dl, byte ptr g_startMasks[edx]
        mov dh, byte ptr g_endMasks[eax]
        mov ebx, dword ptr [ebp+0x2c]
        mov eax, dword ptr [ebp+0x28]
        push ds
        _emit 0x66
        mov ds, word ptr [ebp+0xc]
        test ecx, ecx
        jne L_53df85
        dec eax
        je L_53dfa8
        dec eax
        je L_53dff9
        dec eax
        je L_53e062
        dec eax
        je L_53e0e8
        pop ds
        pop es
        pop edi
        pop esi
        pop ebx
        leave
        ret
L_53df85:
        dec eax
        je L_53e139
        dec eax
        je L_53e19d
        dec eax
        je L_53e219
        dec eax
        je L_53e2b6
        pop ds
        pop es
        pop edi
        pop esi
        pop ebx
        leave
        ret
L_53dfa8:
        and dl, dh
        mov ecx, dword ptr [ebp+0x24]
L_53dfad:
        mov al, byte ptr ss:[esi]
        and al, dl
        add al, al
        jae L_53dfb8
        mov byte ptr [edi], bl
L_53dfb8:
        add al, al
        jae L_53dfbf
        mov byte ptr [edi+0x1], bl
L_53dfbf:
        add al, al
        jae L_53dfc6
        mov byte ptr [edi+0x2], bl
L_53dfc6:
        add al, al
        jae L_53dfcd
        mov byte ptr [edi+0x3], bl
L_53dfcd:
        add al, al
        jae L_53dfd4
        mov byte ptr [edi+0x4], bl
L_53dfd4:
        add al, al
        jae L_53dfdb
        mov byte ptr [edi+0x5], bl
L_53dfdb:
        add al, al
        jae L_53dfe2
        mov byte ptr [edi+0x6], bl
L_53dfe2:
        add al, al
        jae L_53dfe9
        mov byte ptr [edi+0x7], bl
L_53dfe9:
        add edi, dword ptr [ebp+0x10]
        add esi, dword ptr [ebp+0x18]
        dec ecx
        jne L_53dfad
        pop ds
        pop es
        pop edi
        pop esi
        pop ebx
        leave
        ret
L_53dff9:
        and dl, dh
        mov ecx, dword ptr [ebp+0x24]
L_53dffe:
        mov al, byte ptr ss:[esi]
        and al, dl
        add al, al
        jae L_53e00c
        mov byte ptr [edi], bl
        mov byte ptr [edi+0x1], bh
L_53e00c:
        add al, al
        jae L_53e016
        mov byte ptr [edi+0x2], bl
        mov byte ptr [edi+0x3], bh
L_53e016:
        add al, al
        jae L_53e020
        mov byte ptr [edi+0x4], bl
        mov byte ptr [edi+0x5], bh
L_53e020:
        add al, al
        jae L_53e02a
        mov byte ptr [edi+0x6], bl
        mov byte ptr [edi+0x7], bh
L_53e02a:
        add al, al
        jae L_53e034
        mov byte ptr [edi+0x8], bl
        mov byte ptr [edi+0x9], bh
L_53e034:
        add al, al
        jae L_53e03e
        mov byte ptr [edi+0xa], bl
        mov byte ptr [edi+0xb], bh
L_53e03e:
        add al, al
        jae L_53e048
        mov byte ptr [edi+0xc], bl
        mov byte ptr [edi+0xd], bh
L_53e048:
        add al, al
        jae L_53e052
        mov byte ptr [edi+0xe], bl
        mov byte ptr [edi+0xf], bh
L_53e052:
        add edi, dword ptr [ebp+0x10]
        add esi, dword ptr [ebp+0x18]
        dec ecx
        jne L_53dffe
        pop ds
        pop es
        pop edi
        pop esi
        pop ebx
        leave
        ret
L_53e062:
        mov eax, ebx
        shr eax, 0x8
        and dl, dh
        mov ecx, dword ptr [ebp+0x24]
L_53e06c:
        mov al, byte ptr ss:[esi]
        and al, dl
        add al, al
        jae L_53e07d
        mov byte ptr [edi], bl
        mov byte ptr [edi+0x1], bh
        mov byte ptr [edi+0x2], ah
L_53e07d:
        add al, al
        jae L_53e08a
        mov byte ptr [edi+0x3], bl
        mov byte ptr [edi+0x4], bh
        mov byte ptr [edi+0x5], ah
L_53e08a:
        add al, al
        jae L_53e097
        mov byte ptr [edi+0x6], bl
        mov byte ptr [edi+0x7], bh
        mov byte ptr [edi+0x8], ah
L_53e097:
        add al, al
        jae L_53e0a4
        mov byte ptr [edi+0x9], bl
        mov byte ptr [edi+0xa], bh
        mov byte ptr [edi+0xb], ah
L_53e0a4:
        add al, al
        jae L_53e0b1
        mov byte ptr [edi+0xc], bl
        mov byte ptr [edi+0xd], bh
        mov byte ptr [edi+0xe], ah
L_53e0b1:
        add al, al
        jae L_53e0be
        mov byte ptr [edi+0xf], bl
        mov byte ptr [edi+0x10], bh
        mov byte ptr [edi+0x11], ah
L_53e0be:
        add al, al
        jae L_53e0cb
        mov byte ptr [edi+0x12], bl
        mov byte ptr [edi+0x13], bh
        mov byte ptr [edi+0x14], ah
L_53e0cb:
        add al, al
        jae L_53e0d8
        mov byte ptr [edi+0x15], bl
        mov byte ptr [edi+0x16], bh
        mov byte ptr [edi+0x17], ah
L_53e0d8:
        add edi, dword ptr [ebp+0x10]
        add esi, dword ptr [ebp+0x18]
        dec ecx
        jne L_53e06c
        pop ds
        pop es
        pop edi
        pop esi
        pop ebx
        leave
        ret
L_53e0e8:
        and dl, dh
        mov ecx, dword ptr [ebp+0x24]
L_53e0ed:
        mov al, byte ptr ss:[esi]
        and al, dl
        add al, al
        jae L_53e0f8
        mov dword ptr [edi], ebx
L_53e0f8:
        add al, al
        jae L_53e0ff
        mov dword ptr [edi+0x4], ebx
L_53e0ff:
        add al, al
        jae L_53e106
        mov dword ptr [edi+0x8], ebx
L_53e106:
        add al, al
        jae L_53e10d
        mov dword ptr [edi+0xc], ebx
L_53e10d:
        add al, al
        jae L_53e114
        mov dword ptr [edi+0x10], ebx
L_53e114:
        add al, al
        jae L_53e11b
        mov dword ptr [edi+0x14], ebx
L_53e11b:
        add al, al
        jae L_53e122
        mov dword ptr [edi+0x18], ebx
L_53e122:
        add al, al
        jae L_53e129
        mov dword ptr [edi+0x1c], ebx
L_53e129:
        add edi, dword ptr [ebp+0x10]
        add esi, dword ptr [ebp+0x18]
        dec ecx
        jne L_53e0ed
        pop ds
        pop es
        pop edi
        pop esi
        pop ebx
        leave
        ret
L_53e139:
        push ecx
        push esi
        push edi
        mov al, byte ptr ss:[esi]
        and al, dl
L_53e141:
        inc esi
L_53e142:
        add al, al
        jae L_53e148
        mov byte ptr [edi], bl
L_53e148:
        add al, al
        jae L_53e14f
        mov byte ptr [edi+0x1], bl
L_53e14f:
        add al, al
        jae L_53e156
        mov byte ptr [edi+0x2], bl
L_53e156:
        add al, al
        jae L_53e15d
        mov byte ptr [edi+0x3], bl
L_53e15d:
        add al, al
        jae L_53e164
        mov byte ptr [edi+0x4], bl
L_53e164:
        add al, al
        jae L_53e16b
        mov byte ptr [edi+0x5], bl
L_53e16b:
        add al, al
        jae L_53e172
        mov byte ptr [edi+0x6], bl
L_53e172:
        add al, al
        jae L_53e179
        mov byte ptr [edi+0x7], bl
L_53e179:
        mov al, byte ptr ss:[esi]
        add edi, 0x8
        dec ecx
        jg L_53e141
        js L_53e188
        and al, dh
        jmp L_53e142
L_53e188:
        pop edi
        pop esi
        pop ecx
        add edi, dword ptr [ebp+0x10]
        add esi, dword ptr [ebp+0x18]
        dec dword ptr [ebp+0x24]
        jne L_53e139
        pop ds
        pop es
        pop edi
        pop esi
        pop ebx
        leave
        ret
L_53e19d:
        push ecx
        push esi
        push edi
        mov al, byte ptr ss:[esi]
        and al, dl
L_53e1a5:
        inc esi
L_53e1a6:
        add al, al
        jae L_53e1af
        mov byte ptr [edi], bl
        mov byte ptr [edi+0x1], bh
L_53e1af:
        add al, al
        jae L_53e1b9
        mov byte ptr [edi+0x2], bl
        mov byte ptr [edi+0x3], bh
L_53e1b9:
        add al, al
        jae L_53e1c3
        mov byte ptr [edi+0x4], bl
        mov byte ptr [edi+0x5], bh
L_53e1c3:
        add al, al
        jae L_53e1cd
        mov byte ptr [edi+0x6], bl
        mov byte ptr [edi+0x7], bh
L_53e1cd:
        add al, al
        jae L_53e1d7
        mov byte ptr [edi+0x8], bl
        mov byte ptr [edi+0x9], bh
L_53e1d7:
        add al, al
        jae L_53e1e1
        mov byte ptr [edi+0xa], bl
        mov byte ptr [edi+0xb], bh
L_53e1e1:
        add al, al
        jae L_53e1eb
        mov byte ptr [edi+0xc], bl
        mov byte ptr [edi+0xd], bh
L_53e1eb:
        add al, al
        jae L_53e1f5
        mov byte ptr [edi+0xe], bl
        mov byte ptr [edi+0xf], bh
L_53e1f5:
        mov al, byte ptr ss:[esi]
        add edi, 0x10
        dec ecx
        jg L_53e1a5
        js L_53e204
        and al, dh
        jmp L_53e1a6
L_53e204:
        pop edi
        pop esi
        pop ecx
        add edi, dword ptr [ebp+0x10]
        add esi, dword ptr [ebp+0x18]
        dec dword ptr [ebp+0x24]
        jne L_53e19d
        pop ds
        pop es
        pop edi
        pop esi
        pop ebx
        leave
        ret
L_53e219:
        mov eax, ebx
        shr eax, 0x8
L_53e21e:
        push ecx
        push esi
        push edi
        mov al, byte ptr ss:[esi]
        and al, dl
L_53e226:
        inc esi
L_53e227:
        add al, al
        jae L_53e233
        mov byte ptr [edi], bl
        mov byte ptr [edi+0x1], bh
        mov byte ptr [edi+0x2], ah
L_53e233:
        add al, al
        jae L_53e240
        mov byte ptr [edi+0x3], bl
        mov byte ptr [edi+0x4], bh
        mov byte ptr [edi+0x5], ah
L_53e240:
        add al, al
        jae L_53e24d
        mov byte ptr [edi+0x6], bl
        mov byte ptr [edi+0x7], bh
        mov byte ptr [edi+0x8], ah
L_53e24d:
        add al, al
        jae L_53e25a
        mov byte ptr [edi+0x9], bl
        mov byte ptr [edi+0xa], bh
        mov byte ptr [edi+0xb], ah
L_53e25a:
        add al, al
        jae L_53e267
        mov byte ptr [edi+0xc], bl
        mov byte ptr [edi+0xd], bh
        mov byte ptr [edi+0xe], ah
L_53e267:
        add al, al
        jae L_53e274
        mov byte ptr [edi+0xf], bl
        mov byte ptr [edi+0x10], bh
        mov byte ptr [edi+0x11], ah
L_53e274:
        add al, al
        jae L_53e281
        mov byte ptr [edi+0x12], bl
        mov byte ptr [edi+0x13], bh
        mov byte ptr [edi+0x14], ah
L_53e281:
        add al, al
        jae L_53e28e
        mov byte ptr [edi+0x15], bl
        mov byte ptr [edi+0x16], bh
        mov byte ptr [edi+0x17], ah
L_53e28e:
        mov al, byte ptr ss:[esi]
        add edi, 0x18
        dec ecx
        jg L_53e226
        js L_53e29d
        and al, dh
        jmp L_53e227
L_53e29d:
        pop edi
        pop esi
        pop ecx
        add edi, dword ptr [ebp+0x10]
        add esi, dword ptr [ebp+0x18]
        dec dword ptr [ebp+0x24]
        jne L_53e21e
        pop ds
        pop es
        pop edi
        pop esi
        pop ebx
        leave
        ret
L_53e2b6:
        push ecx
        push esi
        push edi
        mov al, byte ptr ss:[esi]
        and al, dl
L_53e2be:
        inc esi
L_53e2bf:
        add al, al
        jae L_53e2c5
        mov dword ptr [edi], ebx
L_53e2c5:
        add al, al
        jae L_53e2cc
        mov dword ptr [edi+0x4], ebx
L_53e2cc:
        add al, al
        jae L_53e2d3
        mov dword ptr [edi+0x8], ebx
L_53e2d3:
        add al, al
        jae L_53e2da
        mov dword ptr [edi+0xc], ebx
L_53e2da:
        add al, al
        jae L_53e2e1
        mov dword ptr [edi+0x10], ebx
L_53e2e1:
        add al, al
        jae L_53e2e8
        mov dword ptr [edi+0x14], ebx
L_53e2e8:
        add al, al
        jae L_53e2ef
        mov dword ptr [edi+0x18], ebx
L_53e2ef:
        add al, al
        jae L_53e2f6
        mov dword ptr [edi+0x1c], ebx
L_53e2f6:
        mov al, byte ptr ss:[esi]
        add edi, 0x20
        dec ecx
        jg L_53e2be
        js L_53e305
        and al, dh
        jmp L_53e2bf
L_53e305:
        pop edi
        pop esi
        pop ecx
        add edi, dword ptr [ebp+0x10]
        add esi, dword ptr [ebp+0x18]
        dec dword ptr [ebp+0x24]
        jne L_53e2b6
        pop ds
        pop es
        pop edi
        pop esi
        pop ebx
        leave
        ret
    }
#else
    br_uint_8 start_mask;
    br_uint_8 end_mask;
    br_uint_32 row_bytes;

    start_mask = g_startMasks[start_bit];
    end_mask = g_endMasks[end_bit & 0x7];
    row_bytes = end_bit >> 3;

    if (row_bytes == 0) {
        switch (bpp) {
        case 1:
            for (; height != 0; height--, src = (br_uint_8*)src + s_stride, dest = (br_uint_8*)dest + dest_stride) {
                br_uint_8 bits = *(br_uint_8*)src & start_mask & end_mask;
                COLOR_BITS_BYTE(1, WRITE_COLOUR_U8, bits, dest, src, colour);
            }
            break;
        case 2:
            for (; height != 0; height--, src = (br_uint_8*)src + s_stride, dest = (br_uint_8*)dest + dest_stride) {
                br_uint_8 bits = *(br_uint_8*)src & start_mask & end_mask;
                COLOR_BITS_BYTE(2, WRITE_COLOUR_U16, bits, dest, src, colour);
            }
            break;
        case 3: {
            br_uint_8 b0 = (br_uint_8)((colour >>  0) & 0xff);
            br_uint_8 b1 = (br_uint_8)((colour >>  8) & 0xff);
            br_uint_8 b2 = (br_uint_8)((colour >> 16) & 0xff);
            for (; height != 0; height--, src = (br_uint_8*)src + s_stride, dest = (br_uint_8*)dest + dest_stride) {
                br_uint_8 bits = *(br_uint_8*)src & start_mask & end_mask;
                COLOR_BITS_BYTE(3, WRITE_COLOUR_U24, bits, dest, src, colour);
            }
            break;
        }
        case 4: {
            for (; height != 0; height--, src = (br_uint_8*)src + s_stride, dest = (br_uint_8*)dest + dest_stride) {
                br_uint_8 bits = *(br_uint_8*)src & start_mask & end_mask;
                COLOR_BITS_BYTE(4, WRITE_COLOUR_U32, bits, dest, src, colour);
            }
            break;
        }
        default:
            abort();
            break;
        }
    } else {
        switch (bpp) {
        case 1:
            COLOR_BITS_BLOCK(1, WRITE_COLOUR_U8, src, dest, colour);
            break;
        case 2:
            COLOR_BITS_BLOCK(2, WRITE_COLOUR_U16, src, dest, colour);
            break;
        case 3: {
            br_uint_8 b0 = (br_uint_8)((colour >>  0) & 0xff);
            br_uint_8 b1 = (br_uint_8)((colour >>  8) & 0xff);
            br_uint_8 b2 = (br_uint_8)((colour >> 16) & 0xff);
            COLOR_BITS_BLOCK(3, WRITE_COLOUR_U24, src, dest, colour);
            break;
        }
        case 4:
            COLOR_BITS_BLOCK(4, WRITE_COLOUR_U32, src, dest, colour);
            break;
        default:
            abort();
            break;
        }
    }
#endif
}

// FUNCTION: CARMA2_HW 0x0053e31a
// FUNCTION: CARMA2_SW 0x005399ba
// FUNCTION: CARMA2_CHEAT 0x00543f0a
C2_MATCHING_NAKED void C2_HOOK_CDECL MemFill_A(br_uint_8* dest, br_uint_32 dest_qual, br_uint_32 pixels, br_uint_32 bpp, br_uint_32 colour) {
#ifdef REC2_MATCHING
    __asm {
        push ebp
        mov ebp, esp
        push ebx
        push esi
        push edi
        push es
        _emit 0x66
        mov es, word ptr [ebp+0xc]
        mov edi, dword ptr [ebp+0x8]
        mov eax, dword ptr [ebp+0x18]
        mov ecx, dword ptr [ebp+0x10]
        mov ebx, dword ptr [ebp+0x14]
        cmp ebx, 0x4
        je L_53e393
        cmp ebx, 0x3
        je L_53e39b
        cmp ebx, 0x2
        je L_53e37b
        cmp ebx, 0x1
        je L_53e34b
        pop es
        pop edi
        pop esi
        pop ebx
        leave
        ret
L_53e34b:
        mov ah, al
        mov ebx, eax
        shl eax, 0x10
        mov al, bl
        mov ah, bl
L_53e356:
        mov ebx, edi
        and ebx, 0x3
        je L_53e367
L_53e35d:
        mov byte ptr es:[edi], al
        inc edi
        dec ecx
        je L_53e375
        dec ebx
        jne L_53e35d
L_53e367:
        mov ebx, ecx
        shr ecx, 0x2
        rep stosd
        mov ecx, ebx
        and ecx, 0x3
        rep stosb
L_53e375:
        pop es
        pop edi
        pop esi
        pop ebx
        leave
        ret
L_53e37b:
        mov ebx, eax
        shl eax, 0x10
        mov al, bl
        mov ah, bh
        shr ecx, 1
        rep stosd
        adc ecx, ecx
        rep stosw
        pop es
        pop edi
        pop esi
        pop ebx
        leave
        ret
L_53e393:
        rep stosd
        pop es
        pop edi
        pop esi
        pop ebx
        leave
        ret
L_53e39b:
        cmp al, ah
        jne L_53e3b2
        mov ebx, eax
        shr ebx, 0x8
        cmp bh, al
        jne L_53e3b2
        lea ecx, [ecx+ecx*2]
        rol eax, 0x8
        mov al, ah
        jmp L_53e356
L_53e3b2:
        rol eax, 0x8
        mov edx, eax
        mov al, dh
        ror eax, 0x10
        mov ebx, edx
        rol ebx, 0x8
        mov bl, al
        mov dl, ah
        mov bh, ah
        rol eax, 0x8
        push ds
        _emit 0x66
        mov ds, word ptr [ebp+0xc]
        mov esi, ecx
        shr esi, 0x2
        je L_53e3e4
L_53e3d6:
        mov dword ptr [edi], eax
        mov dword ptr [edi+0x4], ebx
        mov dword ptr [edi+0x8], edx
        add edi, 0xc
        dec esi
        jne L_53e3d6
L_53e3e4:
        and ecx, 0x3
        je L_53e3f7
L_53e3e9:
        mov byte ptr [edi], al
        mov byte ptr [edi+0x1], ah
        mov byte ptr [edi+0x2], bh
        add edi, 0x3
        dec ecx
        jne L_53e3e9
L_53e3f7:
        pop ds
        pop es
        pop edi
        pop esi
        pop ebx
        leave
        ret
    }
#else
    pm_mem_fill_colour(dest, dest_qual, pixels, bpp, colour);
#endif
}

// FUNCTION: CARMA2_HW 0x0053e3fe
// FUNCTION: CARMA2_SW 0x00539a9e
// FUNCTION: CARMA2_CHEAT 0x00543fee
C2_MATCHING_NAKED void C2_HOOK_CDECL MemRectFill_A(br_uint_8* dest, br_uint_32 dest_qual, br_uint_32 pwidth, br_uint_32 pheight, br_uint_32 d_stride, br_uint_32 bpp, br_uint_32 colour) {
#ifdef REC2_MATCHING
    __asm {
        push ebp
        mov ebp, esp
        push ebx
        push esi
        push edi
        push es
        _emit 0x66
        mov es, word ptr [ebp+0xc]
        mov esi, dword ptr [ebp+0x18]
        mov edi, dword ptr [ebp+0x8]
        mov eax, dword ptr [ebp+0x20]
        mov ecx, dword ptr [ebp+0x10]
        mov ebx, dword ptr [ebp+0x1c]
        cmp ebx, 0x4
        je L_53e49a
        cmp ebx, 0x3
        je L_53e4b5
        cmp ebx, 0x2
        je L_53e473
        cmp ebx, 0x1
        je L_53e436
        pop es
        pop edi
        pop esi
        pop ebx
        leave
        ret
L_53e436:
        mov ah, al
        mov ebx, eax
        shl eax, 0x10
        mov al, bl
        mov ah, bl
L_53e441:
        sub esi, ecx
        mov ebx, ecx
L_53e445:
        mov ecx, ebx
        mov edx, edi
        and edx, 0x3
        je L_53e458
L_53e44e:
        mov byte ptr es:[edi], al
        inc edi
        dec ecx
        je L_53e466
        dec edx
        jne L_53e44e
L_53e458:
        mov edx, ecx
        shr ecx, 0x2
        rep stosd
        mov ecx, edx
        and ecx, 0x3
        rep stosb
L_53e466:
        add edi, esi
        dec dword ptr [ebp+0x14]
        jne L_53e445
        pop es
        pop edi
        pop esi
        pop ebx
        leave
        ret
L_53e473:
        mov ebx, eax
        shl eax, 0x10
        mov al, bl
        mov ah, bh
        sub esi, ecx
        sub esi, ecx
        mov ebx, ecx
L_53e482:
        mov ecx, ebx
        shr ecx, 1
        rep stosd
        adc ecx, ecx
        rep stosw
        add edi, esi
        dec dword ptr [ebp+0x14]
        jne L_53e482
        pop es
        pop edi
        pop esi
        pop ebx
        leave
        ret
L_53e49a:
        sub esi, ecx
        sub esi, ecx
        sub esi, ecx
        sub esi, ecx
        mov ebx, ecx
L_53e4a4:
        mov ecx, ebx
        rep stosd
        add edi, esi
        dec dword ptr [ebp+0x14]
        jne L_53e4a4
        pop es
        pop edi
        pop esi
        pop ebx
        leave
        ret
L_53e4b5:
        cmp al, ah
        jne L_53e4cf
        mov ebx, eax
        shr ebx, 0x8
        cmp bh, al
        jne L_53e4cf
        lea ecx, [ecx+ecx*2]
        rol eax, 0x8
        mov al, ah
        jmp L_53e441
L_53e4cf:
        rol eax, 0x8
        mov edx, eax
        mov al, dh
        ror eax, 0x10
        mov ebx, edx
        rol ebx, 0x8
        mov bl, al
        mov dl, ah
        mov bh, ah
        rol eax, 0x8
        push ds
        _emit 0x66
        mov ds, word ptr [ebp+0xc]
L_53e4ec:
        push ecx
        push edi
        mov esi, ecx
        shr esi, 0x2
        je L_53e503
L_53e4f5:
        mov dword ptr [edi], eax
        mov dword ptr [edi+0x4], ebx
        mov dword ptr [edi+0x8], edx
        add edi, 0xc
        dec esi
        jne L_53e4f5
L_53e503:
        and ecx, 0x3
        je L_53e516
L_53e508:
        mov byte ptr [edi], al
        mov byte ptr [edi+0x1], ah
        mov byte ptr [edi+0x2], bh
        add edi, 0x3
        dec ecx
        jne L_53e508
L_53e516:
        pop edi
        pop ecx
        add edi, dword ptr [ebp+0x18]
        dec dword ptr [ebp+0x14]
        jne L_53e4ec
        pop ds
        pop es
        pop edi
        pop esi
        pop ebx
        leave
        ret
    }
#else
    pm_mem_fill_colour_rect(dest, dest_qual, pwidth, pheight, d_stride, bpp, colour);
#endif
}

// FUNCTION: CARMA2_HW 0x0053e527
// FUNCTION: CARMA2_SW 0x00539bc7
// FUNCTION: CARMA2_CHEAT 0x00544117
C2_MATCHING_NAKED void C2_HOOK_CDECL MemRectCopy_A(br_uint_8* dest, br_uint_32 dest_qual, br_uint_8* src, br_uint_32 src_qual, br_uint_32 pwidth, br_uint_32 pheight, br_uint_32 d_stride, br_uint_32 s_stride, br_uint_32 bpp) {
#ifdef REC2_MATCHING
    __asm {
        push ebp
        mov ebp, esp
        push ebx
        push esi
        push edi
        push ds
        push es
        _emit 0x66
        mov ds, word ptr [ebp+0x14]
        _emit 0x66
        mov es, word ptr [ebp+0xc]
        mov esi, dword ptr [ebp+0x10]
        mov edi, dword ptr [ebp+0x8]
        mov eax, dword ptr [ebp+0x28]
        mul dword ptr [ebp+0x18]
        mov ecx, eax
L_53e545:
        push ecx
        push esi
        push edi
        mov edx, edi
        and edx, 0x3
        je L_53e561
        neg edx
        add edx, 0x4
L_53e554:
        mov al, byte ptr [esi]
        mov byte ptr es:[edi], al
        inc esi
        inc edi
        dec ecx
        je L_53e56f
        dec edx
        jne L_53e554
L_53e561:
        mov edx, ecx
        shr ecx, 0x2
        rep movsd
        mov ecx, edx
        and ecx, 0x3
        rep movsb
L_53e56f:
        pop edi
        pop esi
        pop ecx
        add edi, dword ptr [ebp+0x20]
        add esi, dword ptr [ebp+0x24]
        dec dword ptr [ebp+0x1c]
        jne L_53e545
        pop es
        pop ds
        pop edi
        pop esi
        pop ebx
        leave
        ret
    }
#else
    pm_mem_copy_colour_rowbyrow(dest, dest_qual, src, src_qual, pwidth, pheight, d_stride, s_stride, bpp);
#endif
}

// FUNCTION: CARMA2_HW 0x0053e584
// FUNCTION: CARMA2_SW 0x00539c24
// FUNCTION: CARMA2_CHEAT 0x00544174
C2_MATCHING_NAKED void C2_HOOK_CDECL MemCopy_A(br_uint_8* dest, br_uint_32 dest_qual, br_uint_8* src, br_uint_32 src_qual, br_uint_32 pixels, br_uint_32 bpp) {
#ifdef REC2_MATCHING
    __asm {
        push ebp
        mov ebp, esp
        push ebx
        push esi
        push edi
        push ds
        push es
        _emit 0x66
        mov ds, word ptr [ebp+0x14]
        _emit 0x66
        mov es, word ptr [ebp+0xc]
        mov esi, dword ptr [ebp+0x10]
        mov edi, dword ptr [ebp+0x8]
        mov eax, dword ptr [ebp+0x1c]
        mul dword ptr [ebp+0x18]
        mov ecx, eax
        mov edx, edi
        and edx, 0x3
        je L_53e5b4
L_53e5a9:
        mov al, byte ptr [esi]
        mov byte ptr es:[edi], al
        inc esi
        inc edi
        dec ecx
        dec edx
        jne L_53e5a9
L_53e5b4:
        mov edx, ecx
        shr ecx, 0x2
        rep movsd
        mov ecx, edx
        and ecx, 0x3
        rep stosb
        pop es
        pop ds
        pop edi
        pop esi
        pop ebx
        leave
        ret
    }
#else
    pm_mem_copy_colour(dest, dest_qual, src, src_qual, pixels, bpp);
#endif
}

// FUNCTION: CARMA2_HW 0x0053e686
// FUNCTION: CARMA2_SW 0x00539d26
// FUNCTION: CARMA2_CHEAT 0x00544276
void C2_HOOK_CDECL pm_mem_fill_colour(br_uint_8 *dest, br_uint_32 qual, br_uint_32 nbpixels, br_uint_32 bpp, br_uint_32 colour) {

    switch (bpp) {
    case 1:
        memset(dest, colour, nbpixels);
        break;
    case 2: {
        br_uint_16 p = colour;
        int i;
        for (i = nbpixels; i != 0; i--, dest += 2) {
            *(br_uint_16*)dest = p;
        }
        break;
    }
    break;
    case 3: {
        int i;
        br_uint_8 b0, b1, b2;

        b0 = (br_uint_8)((colour >>  0) & 0xff);
        b1 = (br_uint_8)((colour >>  8) & 0xff);
        b2 = (br_uint_8)((colour >> 16) & 0xff);
        for (i = nbpixels; i != 0; i--, dest += 3) {
            dest[0] = b0;
            dest[1] = b1;
            dest[2] = b2;
        }
        break;
    }
    case 4: {
        int i;
        for (i = nbpixels; i != 0; i--, dest += 4) {
            *(br_uint_32*)dest = colour;
        }
        break;
    }
    default:
        abort();
        return;
    }
}

// FUNCTION: CARMA2_HW 0x0053e9f3
// FUNCTION: CARMA2_SW 0x0053a093
// FUNCTION: CARMA2_CHEAT 0x005445e3
void C2_HOOK_CDECL pm_mem_fill_colour_rect(br_uint_8* dest, br_uint_32 qual, br_uint_32 width, br_uint_32 height, br_uint_32 stride, br_uint_32 bpp, br_uint_32 colour) {
    br_uint_32 x;
    br_uint_32 y;

    switch (bpp) {
    case 1:
        for (y = 0; y < height; y++, dest += stride) {
            memset(dest, colour, width);
        }
        break;
    case 2:
        for (y = 0; y < height; y++, dest += stride) {
            for (x = 0; x < width; x++) {
                ((br_uint_16*)dest)[x] = colour;
            }
        }
        break;
    case 3: {
        br_uint_8 b0, b1, b2;

        b0 = (br_uint_8)((colour >>  0) & 0xff);
        b1 = (br_uint_8)((colour >>  8) & 0xff);
        b2 = (br_uint_8)((colour >> 16) & 0xff);

        for (y = 0; y < height; y++, dest += stride) {
            for (x = 0; x < width; x++) {
                ((br_uint_8*)dest)[3 * x + 0] = b0;
                ((br_uint_8*)dest)[3 * x + 1] = b1;
                ((br_uint_8*)dest)[3 * x + 2] = b2;
            }
        }
        break;
    }
    case 4:
        for (y = 0; y < height; y++, dest += stride) {
            for (x = 0; x < width; x++) {
                ((br_uint_32*)dest)[x] = colour;
            }
        }
        break;
    default:
        abort();
        return;
    }
}

// FUNCTION: CARMA2_HW 0x0053ee16
// FUNCTION: CARMA2_SW 0x0053a4b6
// FUNCTION: CARMA2_CHEAT 0x00544a06
// FUNCTION: CARMA2_SW 0x0053a4b6
// FUNCTION: CARMA2_CHEAT 0x00544a06
C2_MATCHING_NAKED void C2_HOOK_CDECL pm_mem_copy_colour(br_uint_8* dst, br_uint_32 dst_qual, br_uint_8* src, br_uint_32 src_qual, br_uint_32 nbpixels, br_uint_32 bpp) {
#ifdef REC2_MATCHING
    __asm {
        push ebp
        mov ebp, esp
        add esp, 0xfffffffc
        push ebx
        push ecx
        push edx
        push esi
        push edi
        push ds
        push es
        fnstcw word ptr [ebp-0x2]
        fldcw word ptr [fpu_cw]
        _emit 0x66
        mov ds, word ptr [ebp+0x14]
        _emit 0x66
        mov es, word ptr [ebp+0xc]
        mov esi, dword ptr [ebp+0x10]
        mov edi, dword ptr [ebp+0x8]
        mov eax, dword ptr [ebp+0x1c]
        mov ecx, 0x8
        mul dword ptr [ebp+0x18]
        sub ecx, edi
        and ecx, 0x7
        je L_53ee56
        sub eax, ecx
        jle L_53eefd
        rep movsb
L_53ee56:
        mov ebx, eax
        and eax, 0x7
        shr ebx, 0x3
        je L_53eeed
        mov ecx, ebx
        and ebx, 0x1f
        shr ecx, 0x5
        je L_53eedb
        add esi, 0x80
        add edi, 0x80
L_53ee7a:
        mov edx, 0x4
L_53ee7f:
        fild qword ptr [esi-0x80]
        fild qword ptr [esi-0x60]
        fild qword ptr [esi-0x40]
        fild qword ptr [esi-0x20]
        fild qword ptr [esi]
        fild qword ptr [esi+0x20]
        fild qword ptr [esi+0x40]
        fild qword ptr [esi+0x60]
        fxch st(1)
        fistp qword ptr es:[edi+0x40]
        fistp qword ptr es:[edi+0x60]
        fistp qword ptr es:[edi+0x20]
        fistp qword ptr es:[edi]
        fistp qword ptr es:[edi-0x20]
        fistp qword ptr es:[edi-0x40]
        fistp qword ptr es:[edi-0x60]
        fistp qword ptr es:[edi-0x80]
        lea esi, [esi+0x8]
        lea edi, [edi+0x8]
        dec edx
        jne L_53ee7f
        add esi, 0xe0
        add edi, 0xe0
        dec ecx
        jne L_53ee7a
        sub esi, 0x80
        sub edi, 0x80
L_53eedb:
        test ebx, ebx
        je L_53eeed
L_53eedf:
        fild qword ptr [esi]
        fistp qword ptr es:[edi]
        add esi, 0x8
        add edi, 0x8
        dec ebx
        jne L_53eedf
L_53eeed:
        mov ecx, eax
        rep movsb
        fldcw word ptr [ebp-0x2]
        pop es
        pop ds
        pop edi
        pop esi
        pop edx
        pop ecx
        pop ebx
        leave
        ret
L_53eefd:
        add ecx, eax
        rep movsb
        fldcw word ptr [ebp-0x2]
        pop es
        pop ds
        pop edi
        pop esi
        pop edx
        pop ecx
        pop ebx
        leave
        ret
    }
#else
    memcpy(dst, src, nbpixels * bpp);
#endif
}

// FUNCTION: CARMA2_HW 0x0053ef0d
// FUNCTION: CARMA2_SW 0x0053a5ad
// FUNCTION: CARMA2_CHEAT 0x00544afd
// FUNCTION: CARMA2_SW 0x0053a5ad
// FUNCTION: CARMA2_CHEAT 0x00544afd
C2_MATCHING_NAKED void C2_HOOK_CDECL pm_mem_copy_colour_rowbyrow(br_uint_8* dest, br_uint_32 dest_qual, br_uint_8* src, br_uint_32 src_qual, br_uint_32 width, br_uint_32 height, br_uint_32 dest_stride, br_uint_32 src_stride, br_uint_32 bpp) {
#ifdef REC2_MATCHING
    __asm {
        push ebp
        mov ebp, esp
        add esp, 0xffffffec
        push ebx
        push esi
        push edi
        push ds
        push es
        fnstcw word ptr [ebp-0x2]
        fldcw word ptr [fpu_cw]
        _emit 0x66
        mov ds, word ptr [ebp+0x14]
        _emit 0x66
        mov es, word ptr [ebp+0xc]
        mov esi, dword ptr [ebp+0x10]
        mov edi, dword ptr [ebp+0x8]
        mov eax, dword ptr [ebp+0x28]
        mov ecx, 0x8
        mul dword ptr [ebp+0x18]
        sub ecx, edi
        and ecx, 0x7
        sub eax, ecx
        jle L_53f014
        mov ebx, eax
        and eax, 0x7
        shr ebx, 0x3
        mov dword ptr [ebp-0x8], ecx
        mov ecx, ebx
        and ebx, 0x1f
        shr ecx, 0x5
        mov dword ptr [ebp-0x14], eax
        mov dword ptr [ebp-0x10], ebx
        mov dword ptr [ebp-0xc], ecx
        mov eax, dword ptr [ebp+0x1c]
L_53ef66:
        push esi
        push edi
        mov ecx, dword ptr [ebp-0x8]
        rep movsb
        mov ecx, dword ptr [ebp-0xc]
        mov ebx, dword ptr [ebp-0x10]
        test ecx, ecx
        je L_53efe4
        add esi, 0x80
        add edi, 0x80
L_53ef83:
        mov edx, 0x4
L_53ef88:
        fild qword ptr [esi-0x80]
        fild qword ptr [esi-0x60]
        fild qword ptr [esi-0x40]
        fild qword ptr [esi-0x20]
        fild qword ptr [esi]
        fild qword ptr [esi+0x20]
        fild qword ptr [esi+0x40]
        fild qword ptr [esi+0x60]
        fxch st(1)
        fistp qword ptr es:[edi+0x40]
        fistp qword ptr es:[edi+0x60]
        fistp qword ptr es:[edi+0x20]
        fistp qword ptr es:[edi]
        fistp qword ptr es:[edi-0x20]
        fistp qword ptr es:[edi-0x40]
        fistp qword ptr es:[edi-0x60]
        fistp qword ptr es:[edi-0x80]
        lea esi, [esi+0x8]
        lea edi, [edi+0x8]
        dec edx
        jne L_53ef88
        add esi, 0xe0
        add edi, 0xe0
        dec ecx
        jne L_53ef83
        sub esi, 0x80
        sub edi, 0x80
L_53efe4:
        test ebx, ebx
        je L_53eff6
L_53efe8:
        fild qword ptr [esi]
        fistp qword ptr es:[edi]
        add esi, 0x8
        add edi, 0x8
        dec ebx
        jne L_53efe8
L_53eff6:
        mov ecx, dword ptr [ebp-0x14]
        rep movsb
        pop edi
        pop esi
        add esi, dword ptr [ebp+0x24]
        add edi, dword ptr [ebp+0x20]
        dec eax
        jne L_53ef66
L_53f00a:
        fldcw word ptr [ebp-0x2]
        pop es
        pop ds
        pop edi
        pop esi
        pop ebx
        leave
        ret
L_53f014:
        add ecx, eax
        mov eax, dword ptr [ebp+0x1c]
        mov ebx, ecx
L_53f01b:
        push esi
        push edi
        rep movsb
        pop edi
        pop esi
        add esi, dword ptr [ebp+0x24]
        add edi, dword ptr [ebp+0x20]
        mov ecx, ebx
        dec eax
        jne L_53f01b
        jmp L_53f00a
    }
#else
    for (; height != 0; height--, dest += dest_stride, src += src_stride) {
        memcpy(dest, src, width * bpp);
    }
#endif
}

// FUNCTION: CARMA2_HW 0x0053e5c9
// FUNCTION: CARMA2_SW 0x00539c69
// FUNCTION: CARMA2_CHEAT 0x005441b9
C2_MATCHING_NAKED void C2_HOOK_CDECL pm_mem_set_colour(br_uint_8* dest, br_uint_32 dest_qual, br_uint_32 bpp, br_uint_32 colour) {
#ifdef REC2_MATCHING
    __asm {
        push ebp
        mov ebp, esp
        push ebx
        push esi
        push edi
        push es
        mov eax, dword ptr [ebp+0x14]
        mov ebx, dword ptr [ebp+0x10]
        mov edi, dword ptr [ebp+0x8]
        mov es, word ptr [ebp+0xc]
        cmp ebx, 0x1
        je L_53e5f6
        cmp ebx, 0x2
        je L_53e5ff
        cmp ebx, 0x3
        je L_53e612
        cmp ebx, 0x4
        je L_53e609
        pop es
        pop edi
        pop esi
        pop ebx
        leave
        ret
L_53e5f6:
        mov byte ptr es:[edi], al
        pop es
        pop edi
        pop esi
        pop ebx
        leave
        ret
L_53e5ff:
        mov word ptr es:[edi], ax
        pop es
        pop edi
        pop esi
        pop ebx
        leave
        ret
L_53e609:
        mov dword ptr es:[edi], eax
        pop es
        pop edi
        pop esi
        pop ebx
        leave
        ret
L_53e612:
        mov byte ptr es:[edi], al
        mov byte ptr es:[edi+0x1], ah
        shr eax, 0x8
        mov byte ptr es:[edi+0x2], ah
        pop es
        pop edi
        pop esi
        pop ebx
        leave
        ret
    }
#else
    switch (bpp) {
    case 1:
        *(br_uint_8*)dest = colour;
        break;
    case 2:
        *(br_uint_16*)dest = colour;
        break;
    case 3:
        ((br_uint_8*)dest)[0] = (br_uint_8)((colour >>  0) & 0xff);
        ((br_uint_8*)dest)[1] = (br_uint_8)((colour >>  8) & 0xff);
        ((br_uint_8*)dest)[2] = (br_uint_8)((colour >> 16) & 0xff);
        break;
    case 4:
        *(br_uint_32*)dest = colour;
        break;
    default:
        abort();
    }
#endif
}

// FUNCTION: CARMA2_HW 0x0053e626
// FUNCTION: CARMA2_SW 0x00539cc6
// FUNCTION: CARMA2_CHEAT 0x00544216
C2_MATCHING_NAKED br_uint_32 C2_HOOK_CDECL pm_mem_read_colour(void* src, br_uint_32 src_qual, br_uint_32 bpp) {
#ifdef REC2_MATCHING
    __asm {
        push ebp
        mov ebp, esp
        push ebx
        push esi
        push edi
        push es
        mov ebx, dword ptr [ebp+0x10]
        mov edi, dword ptr [ebp+0x8]
        mov es, word ptr [ebp+0xc]
        xor eax, eax
        cmp ebx, 0x1
        je L_53e652
        cmp ebx, 0x2
        je L_53e65b
        cmp ebx, 0x3
        je L_53e66e
        cmp ebx, 0x4
        je L_53e665
        pop es
        pop edi
        pop esi
        pop ebx
        leave
        ret
L_53e652:
        mov al, byte ptr es:[edi]
        pop es
        pop edi
        pop esi
        pop ebx
        leave
        ret
L_53e65b:
        mov ax, word ptr es:[edi]
        pop es
        pop edi
        pop esi
        pop ebx
        leave
        ret
L_53e665:
        mov eax, dword ptr es:[edi]
        pop es
        pop edi
        pop esi
        pop ebx
        leave
        ret
L_53e66e:
        mov ah, byte ptr es:[edi+0x2]
        shl eax, 0x8
        mov ah, byte ptr es:[edi+0x1]
        mov al, byte ptr es:[edi]
        pop es
        pop edi
        pop esi
        pop ebx
        leave
        ret
    }
#else
    switch (bpp) {
    case 1:
        return (br_uint_32)*(br_uint_8*)src;
    case 2:
        return (br_uint_32)*(br_uint_16*)src;
    case 3: {
        return BR_COLOUR_RGB(((br_uint_8*)src)[2], ((br_uint_8*)src)[1], ((br_uint_8*)src)[0]);
    }
    case 4:
        return (br_uint_32)*(br_uint_32*)src;
    default:
        abort();
        return 0;
    }
#endif
}
