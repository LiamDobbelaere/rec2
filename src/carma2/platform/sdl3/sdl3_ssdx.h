/*
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at https://mozilla.org/MPL/2.0/.
 *
 * Copyright 2022-2026 rec2 developers
 */

#ifndef REC2_SDL3_SSDX_H
#define REC2_SDL3_SSDX_H

#include <SDL3/SDL.h>
#include <s3/s3.h>

enum tSSDXFlags {
    SSDX_InitDirectSound = 0x2,
};

extern int SSDXStart(void *phWnd, int pDirectDraw, int pEnumerateDDX, int pflags);

extern void SSDXStop(void);

extern void SSDXRelease(void);

/* Playback device opened by PDS3Init (0 when audio is unavailable). */
extern SDL_AudioDeviceID SDL3AudioDevice(void);

/* Ogg Vorbis replacement for CD audio (music/TrackNN.ogg). */
extern int SDL3MusicInit(void);

extern void SDL3MusicShutdown(void);

extern int C2_HOOK_FASTCALL PDS3PauseCDA(tS3_channel *pChannel);

extern int C2_HOOK_FASTCALL PDS3ResumeCDA(tS3_channel *pChannel);

#endif /* REC2_SDL3_SSDX_H */
