/*
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at https://mozilla.org/MPL/2.0/.
 *
 * Copyright 2022-2026 rec2 developers
 */

/* CD audio for SDL3: the GOG/Steam releases ship the CD tracks as music/TrackNN.ogg.
 * SDL3_mixer decodes them (and .mp3, .flac or .wav files with the same name). */

#include "sdl3_ssdx.h"

#include <SDL3/SDL.h>
#include <SDL3_mixer/SDL_mixer.h>
#include <s3/internal/audio.h>

#include "platform.h"
#include "platform_file.h"
#include "52-errors.h"

#define SDL3_MUSIC_MAX_TRACK 99

static const char* gMusic_extensions[] = { "ogg", "mp3", "flac", "wav" };

static bool gMix_initialized;
static MIX_Mixer* gMixer;
static MIX_Track* gMusic_track;
static MIX_Audio* gMusic_audio;
static int gMusic_track_number;
static float gMusic_gain = 1.0f;

/* Finds music/TrackNN with any of the supported extensions, in any case. */
static bool FindMusicFile(int pTrack, char* pPath, size_t pSize) {
    SDL_PathInfo info;
    char name[64];
    const char* resolved;
    int i;

    for (i = 0; i < (int)SDL_arraysize(gMusic_extensions); i++) {
        SDL_snprintf(name, sizeof(name), "music/Track%02d.%s", pTrack, gMusic_extensions[i]);
        resolved = PDResolvePath(name, pPath, pSize);
        if (SDL_GetPathInfo(resolved, &info) && info.type == SDL_PATHTYPE_FILE) {
            if (resolved != pPath) {
                SDL_strlcpy(pPath, resolved, pSize);
            }
            return true;
        }
    }
    return false;
}

int SDL3MusicInit(void) {
    char path[1024];
    int count;
    int track;
    int i;

    count = 0;
    for (track = 1; track <= SDL3_MUSIC_MAX_TRACK; track++) {
        if (FindMusicFile(track, path, sizeof(path))) {
            count++;
        }
    }
    if (count == 0) {
        dr_dprintf("SDL3 music: no music/TrackNN files, CD music disabled");
        return 0;
    }
    if (!MIX_Init()) {
        dr_dprintf("SDL3 music: MIX_Init failed: %s", SDL_GetError());
        return 0;
    }
    gMix_initialized = true;
    gMixer = MIX_CreateMixerDevice(SDL3AudioDevice(), NULL);
    if (gMixer != NULL) {
        gMusic_track = MIX_CreateTrack(gMixer);
    }
    if (gMusic_track == NULL) {
        dr_dprintf("SDL3 music: cannot create the mixer: %s", SDL_GetError());
        SDL3MusicShutdown();
        return 0;
    }
    for (i = 0; i < MIX_GetNumAudioDecoders(); i++) {
        dr_dprintf("SDL3 music: decoder %s", MIX_GetAudioDecoder(i));
    }
    dr_dprintf("SDL3 music: %d tracks found", count);
    return 1;
}

static void StopMusic(void) {

    if (gMusic_track != NULL) {
        MIX_StopTrack(gMusic_track, 0);
        MIX_SetTrackAudio(gMusic_track, NULL);
    }
    if (gMusic_audio != NULL) {
        MIX_DestroyAudio(gMusic_audio);
        gMusic_audio = NULL;
    }
    gMusic_track_number = 0;
}

void SDL3MusicShutdown(void) {

    StopMusic();
    if (gMixer != NULL) {
        /* also destroys the track */
        MIX_DestroyMixer(gMixer);
        gMixer = NULL;
        gMusic_track = NULL;
    }
    /* Every successful MIX_Init needs its MIX_Quit, also when creating the mixer failed */
    if (gMix_initialized) {
        MIX_Quit();
        gMix_initialized = false;
    }
}

/* The CD descriptors' file name is the track number. The WIN32 MCI version plays that
 * one track (stopping at the next) and the game picks a new one when it has ended. */
tS3_error_codes C2_HOOK_FASTCALL PDS3PlayCDAChannel(tS3_channel* pChannel) {
    char path[1024];
    char* end;
    long track;
    SDL_PropertiesID options;
    bool playing;

    StopMusic();
    if (gMusic_track == NULL) {
        return eS3_error_start_cda;
    }
    track = SDL_strtol(pChannel->descriptor->path, &end, 10);
    if (end == pChannel->descriptor->path || track <= 0 || track > SDL3_MUSIC_MAX_TRACK) {
        dr_dprintf("SDL3 music: bad CD track '%s'", pChannel->descriptor->path);
        return eS3_error_start_cda;
    }
    if (!FindMusicFile((int)track, path, sizeof(path))) {
        dr_dprintf("SDL3 music: no file for track %ld", track);
        return eS3_error_start_cda;
    }
    gMusic_audio = MIX_LoadAudio(gMixer, path, false);
    if (gMusic_audio == NULL || !MIX_SetTrackAudio(gMusic_track, gMusic_audio)) {
        dr_dprintf("SDL3 music: cannot load %s: %s", path, SDL_GetError());
        StopMusic();
        return eS3_error_start_cda;
    }
    gMusic_gain = SDL_clamp(pChannel->owner_outlet->volume, 0, 255) / 255.0f;
    MIX_SetTrackGain(gMusic_track, gMusic_gain);
    options = SDL_CreateProperties();
    if (pChannel->repetitions == 0) {
        SDL_SetNumberProperty(options, MIX_PROP_PLAY_LOOPS_NUMBER, -1);
    }
    playing = MIX_PlayTrack(gMusic_track, options);
    SDL_DestroyProperties(options);
    if (!playing) {
        dr_dprintf("SDL3 music: cannot play %s: %s", path, SDL_GetError());
        StopMusic();
        return eS3_error_start_cda;
    }
    gMusic_track_number = (int)track;
    dr_dprintf("SDL3 music: playing %s", path);
    return eS3_error_none;
}

int C2_HOOK_FASTCALL PDS3StopCDAChannel(tS3_channel* pChannel) {

    StopMusic();
    return 0;
}

int C2_HOOK_FASTCALL PDS3PauseCDA(tS3_channel* pChannel) {

    if (gMusic_track != NULL) {
        MIX_PauseTrack(gMusic_track);
    }
    return 0;
}

int C2_HOOK_FASTCALL PDS3ResumeCDA(tS3_channel* pChannel) {

    if (gMusic_track != NULL) {
        MIX_ResumeTrack(gMusic_track);
    }
    return 0;
}

int C2_HOOK_FASTCALL PDS3IsCDAPlaying(void) {

    if (!gS3_CDA_enabled || gMusic_track == NULL || gMusic_track_number == 0) {
        return 0;
    }
    if (MIX_TrackPlaying(gMusic_track) || MIX_TrackPaused(gMusic_track)) {
        return 1;
    }
    return 0;
}

/* WIN32 leaves the CD volume alone; SDL3 applies the music outlet volume linearly. */
void C2_HOOK_FASTCALL PDS3UpdateCDAVolume(tS3_channel* pChannel, int pVolume) {

    gMusic_gain = SDL_clamp(pVolume, 0, 255) / 255.0f;
    if (gMusic_track != NULL) {
        MIX_SetTrackGain(gMusic_track, gMusic_gain);
    }
}
