/*
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at https://mozilla.org/MPL/2.0/.
 *
 * Copyright 2022-2026 rec2 developers
 */

#include "farmem.h"

#include "c2_stdlib.h"
#include "c2_string.h"

// Win32 uses protected mode. No need to support segmented memory.

#ifndef REC2_MATCHING
/* Win32 is a flat memory model: a far pointer's offset is the address itself, the selector is not needed */
#define FAR_POINTER(OFFSET, SEL) ((br_uint_8*)(uintptr_t)(OFFSET))
#endif


#ifdef REC2_MATCHING
// FUNCTION: CARMA2_HW 0x005403a0
// FUNCTION: CARMA2_SW 0x0053ba40
C2_MATCHING_NAKED void C2_HOOK_CDECL HostFarBlockWrite(br_uint_32 offset, br_uint_16 sel, void *block, br_uint_32 count) {
    __asm {
        push ebp
        mov ebp, esp
        push es
        push esi
        push edi
        les edi, fword ptr [ebp+8]
        mov esi, [ebp+0x10]
        mov ecx, [ebp+0x14]
        shr ecx, 1
        rep movsw
        adc ecx, ecx
        rep movsb
        pop edi
        pop esi
        pop es
        leave
        ret
    }
}
#else
void C2_HOOK_CDECL HostFarBlockWrite(br_uint_32 offset, br_uint_16 sel, void *block, br_uint_32 count) {

    memcpy(FAR_POINTER(offset, sel), block, count);
}
#endif

#ifdef REC2_MATCHING
// FUNCTION: CARMA2_HW 0x005403bd
// FUNCTION: CARMA2_SW 0x0053ba5d
C2_MATCHING_NAKED void C2_HOOK_CDECL HostFarBlockFill(br_uint_32 offset, br_uint_16 sel, br_uint_8 value, br_uint_32 count) {
    __asm {
        push ebp
        mov ebp, esp
        push es
        push esi
        push edi
        les edi, fword ptr [ebp+8]
        mov al, [ebp+0x10]
        mov ecx, [ebp+0x14]
        mov ah, al
        shr ecx, 1
        rep stosw
        adc ecx, ecx
        rep stosb
        pop edi
        pop esi
        pop es
        leave
        ret
    }
}
#else
void C2_HOOK_CDECL HostFarBlockFill(br_uint_32 offset, br_uint_16 sel, br_uint_8 value, br_uint_32 count) {

    memset(FAR_POINTER(offset, sel), value, count);
}
#endif

#ifdef REC2_MATCHING
// FUNCTION: CARMA2_HW 0x005403dc
// FUNCTION: CARMA2_SW 0x0053ba7c
C2_MATCHING_NAKED void C2_HOOK_CDECL HostFarBlockRead(br_uint_32 offset, br_uint_16 sel, void *block, br_uint_32 count) {
    __asm {
        push ebp
        mov ebp, esp
        push ds
        push esi
        push edi
        lds esi, fword ptr [ebp+8]
        mov edi, [ebp+0x10]
        mov ecx, [ebp+0x14]
        shr ecx, 1
        rep movsw
        adc ecx, ecx
        rep movsb
        pop edi
        pop esi
        pop ds
        leave
        ret
    }
}
#else
void C2_HOOK_CDECL HostFarBlockRead(br_uint_32 offset, br_uint_16 sel, void *block, br_uint_32 count) {

    memcpy(block, FAR_POINTER(offset, sel), count);
}
#endif

#ifdef REC2_MATCHING
// FUNCTION: CARMA2_HW 0x005403f9
// FUNCTION: CARMA2_SW 0x0053ba99
C2_MATCHING_NAKED br_uint_32 C2_HOOK_CDECL HostFarStringWrite(br_uint_32 offset, br_uint_16 sel, br_uint_8 *string, br_uint_32 max) {
    __asm {
        push ebp
        mov ebp, esp
        push es
        push esi
        push edi
        les edi, fword ptr [ebp+8]
        mov esi, [ebp+0x10]
        mov ecx, [ebp+0x14]
        xor eax, eax
        and ecx, ecx
        je done
    loop_top:
        mov dl, [esi]
        mov es:[edi], dl
        inc eax
        and dl, dl
        je done
        inc esi
        inc edi
        dec ecx
        jne loop_top
        mov byte ptr es:[edi-1], 0
    done:
        pop edi
        pop esi
        pop es
        leave
        ret
    }
}
#else
br_uint_32 C2_HOOK_CDECL HostFarStringWrite(br_uint_32 offset, br_uint_16 sel, br_uint_8 *string, br_uint_32 max) {
    br_uint_8* far_string = FAR_POINTER(offset, sel);
    br_uint_32 i;

    for (i = 0; i < max; i++) {
        far_string[i] = string[i];
        if (string[i] == '\0') {
            return i + 1;
        }
    }
    if (max != 0) {
        far_string[max - 1] = '\0';
    }
    return max;
}
#endif

#ifdef REC2_MATCHING
// FUNCTION: CARMA2_HW 0x00540427
// FUNCTION: CARMA2_SW 0x0053bac7
C2_MATCHING_NAKED br_uint_32 C2_HOOK_CDECL HostFarStringRead(br_uint_32 offset, br_uint_16 sel, br_uint_8 *string, br_uint_32 max) {
    __asm {
        push ebp
        mov ebp, esp
        push es
        push esi
        push edi
        les edi, fword ptr [ebp+8]
        mov esi, [ebp+0x10]
        mov ecx, [ebp+0x14]
        xor eax, eax
        and ecx, ecx
        je done
    loop_top:
        mov dl, es:[edi]
        mov [esi], dl
        inc eax
        and dl, dl
        je done
        inc esi
        inc edi
        dec ecx
        jne loop_top
        mov byte ptr [esi-1], 0
    done:
        pop edi
        pop esi
        pop es
        leave
        ret
    }
}
#else
br_uint_32 C2_HOOK_CDECL HostFarStringRead(br_uint_32 offset, br_uint_16 sel, br_uint_8 *string, br_uint_32 max) {
    br_uint_8* far_string = FAR_POINTER(offset, sel);
    br_uint_32 i;

    for (i = 0; i < max; i++) {
        string[i] = far_string[i];
        if (far_string[i] == '\0') {
            return i + 1;
        }
    }
    if (max != 0) {
        string[max - 1] = '\0';
    }
    return max;
}
#endif

#ifdef REC2_MATCHING
// FUNCTION: CARMA2_HW 0x00540454
// FUNCTION: CARMA2_SW 0x0053baf4
C2_MATCHING_NAKED void C2_HOOK_CDECL HostFarByteWrite(br_uint_32 offset, br_uint_16 sel, br_uint_8 value) {
    __asm {
        push ebp
        mov ebp, esp
        push ds
        lds edx, fword ptr [ebp+8]
        mov al, [ebp+0x10]
        mov [edx], al
        pop ds
        leave
        ret
    }
}
#else
void C2_HOOK_CDECL HostFarByteWrite(br_uint_32 offset, br_uint_16 sel, br_uint_8 value) {

    *(br_uint_8*)FAR_POINTER(offset, sel) = value;
}
#endif

#ifdef REC2_MATCHING
// FUNCTION: CARMA2_HW 0x00540463
// FUNCTION: CARMA2_SW 0x0053bb03
C2_MATCHING_NAKED br_uint_8 C2_HOOK_CDECL HostFarByteRead(br_uint_32 offset, br_uint_16 sel) {
    __asm {
        push ebp
        mov ebp, esp
        push ds
        lds eax, fword ptr [ebp+8]
        mov al, [eax]
        pop ds
        leave
        ret
    }
}
#else
br_uint_8 C2_HOOK_CDECL HostFarByteRead(br_uint_32 offset, br_uint_16 sel) {

    return *(br_uint_8*)FAR_POINTER(offset, sel);
}
#endif

#ifdef REC2_MATCHING
// FUNCTION: CARMA2_HW 0x0054046f
// FUNCTION: CARMA2_SW 0x0053bb0f
C2_MATCHING_NAKED void C2_HOOK_CDECL HostFarWordWrite(br_uint_32 offset, br_uint_16 sel, br_uint_16 value) {
    __asm {
        push ebp
        mov ebp, esp
        push ds
        lds edx, fword ptr [ebp+8]
        mov ax, [ebp+0x10]
        mov [edx], ax
        pop ds
        leave
        ret
    }
}
#else
void C2_HOOK_CDECL HostFarWordWrite(br_uint_32 offset, br_uint_16 sel, br_uint_16 value) {

    *(br_uint_16*)FAR_POINTER(offset, sel) = value;
}
#endif

#ifdef REC2_MATCHING
// FUNCTION: CARMA2_HW 0x00540480
// FUNCTION: CARMA2_SW 0x0053bb20
C2_MATCHING_NAKED br_uint_16 C2_HOOK_CDECL HostFarWordRead(br_uint_32 offset, br_uint_16 sel) {
    __asm {
        push ebp
        mov ebp, esp
        push ds
        lds eax, fword ptr [ebp+8]
        mov ax, [eax]
        pop ds
        leave
        ret
    }
}
#else
br_uint_16 C2_HOOK_CDECL HostFarWordRead(br_uint_32 offset, br_uint_16 sel) {

    return *(br_uint_16*)FAR_POINTER(offset, sel);
}
#endif

#ifdef REC2_MATCHING
// FUNCTION: CARMA2_HW 0x0054048d
// FUNCTION: CARMA2_SW 0x0053bb2d
C2_MATCHING_NAKED void C2_HOOK_CDECL HostFarDWordWrite(br_uint_32 offset, br_uint_16 sel, br_uint_32 value) {
    __asm {
        push ebp
        mov ebp, esp
        push ds
        lds edx, fword ptr [ebp+8]
        mov eax, [ebp+0x10]
        mov [edx], eax
        pop ds
        leave
        ret
    }
}
#else
void C2_HOOK_CDECL HostFarDWordWrite(br_uint_32 offset, br_uint_16 sel, br_uint_32 value) {

    *(br_uint_32*)FAR_POINTER(offset, sel) = value;
}
#endif

#ifdef REC2_MATCHING
// FUNCTION: CARMA2_HW 0x0054049c
// FUNCTION: CARMA2_SW 0x0053bb3c
C2_MATCHING_NAKED br_uint_32 C2_HOOK_CDECL HostFarDWordRead(br_uint_32 offset, br_uint_16 sel) {
    __asm {
        push ebp
        mov ebp, esp
        push ds
        lds eax, fword ptr [ebp+8]
        mov eax, [eax]
        pop ds
        leave
        ret
    }
}
#else
br_uint_32 C2_HOOK_CDECL HostFarDWordRead(br_uint_32 offset, br_uint_16 sel) {

    return *(br_uint_32*)FAR_POINTER(offset, sel);
}
#endif
