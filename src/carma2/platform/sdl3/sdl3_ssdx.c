/*
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at https://mozilla.org/MPL/2.0/.
 *
 * Copyright 2022-2026 rec2 developers
 */

#include "sdl3_ssdx.h"

#include "platform.h"
#include "rec2_macros.h"

#include <s3/internal/audio.h>
#include <s3/internal/resource.h>
#include <s3/internal/sample.h>

#include <SDL3/SDL.h>

typedef struct tSDL3_sample {
    SDL_AudioSpec spec;
    Uint8* data;
    Uint32 length;
    SDL_AudioStream* stream;
    bool loop;
} tSDL3_sample;

tPD_S3_config gPD_S3_config;
static SDL_AudioDeviceID gAudio_device;

static tSDL3_sample* ChannelSample(tS3_channel* pChannel) {

    if (pChannel->type != 0 || pChannel->descriptor == NULL || pChannel->descriptor->type != pChannel->type) {
        return NULL;
    }
    return pChannel->descriptor->pd_handle;
}

int C2_HOOK_FASTCALL PDS3Init(void) {

    strcpy(gS3_path_separator, "/");
    strcpy(gS3_sound_folder_name, "SOUND");
    memset(&gPD_S3_config, 0, sizeof(gPD_S3_config));
    gAudio_device = SDL_OpenAudioDevice(SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK, NULL);
    if (gAudio_device == 0) {
        return 0;
    }
    S3Enable();
    gPD_S3_config.free_direct_sound = 1;
    return 1;
}

void C2_HOOK_FASTCALL PDS3Stop(void) {

    if (gAudio_device != 0) {
        SDL_CloseAudioDevice(gAudio_device);
        gAudio_device = 0;
    }
}

int SSDXStart(void *p_hWnd, int p_DirectDraw, int p_EnumerateDDX, int p_flags) {

    return 0;
}

void SSDXStop(void) {
}

void SSDXRelease(void) {
}

const char *C2_HOOK_FASTCALL PDS3GetWorkingDirectory(int pArg1) {
    return ".";
}

static void SDLCALL RefillLoopingSample(void* pUserdata, SDL_AudioStream* pStream, int pAdditional_amount, int pTotal_amount) {
    tSDL3_sample* sample = pUserdata;

    while (sample->loop && pAdditional_amount > 0) {
        if (!SDL_PutAudioStreamData(pStream, sample->data, sample->length)) {
            break;
        }
        pAdditional_amount -= sample->length;
    }
}

static void DestroySample(tSDL3_sample* pSample) {

    SDL_DestroyAudioStream(pSample->stream);
    SDL_free(pSample->data);
    SDL_free(pSample);
}

static tSDL3_sample* CreateSample(const tS3_wav_info* pWav_info) {
    tSDL3_sample* sample;

    if (gAudio_device == 0 || pWav_info->sample_size <= 0 || pWav_info->wav_info_header->type_format != 1) {
        return NULL;
    }
    sample = SDL_calloc(1, sizeof(tSDL3_sample));
    if (sample == NULL) {
        return NULL;
    }
    if (pWav_info->wav_info_header->bits_per_sample == 8) {
        sample->spec.format = SDL_AUDIO_U8;
    } else {
        sample->spec.format = SDL_AUDIO_S16LE;
    }
    sample->spec.channels = pWav_info->wav_info_header->number_of_channels;
    sample->spec.freq = pWav_info->wav_info_header->sample_rate;
    sample->length = pWav_info->sample_size;
    sample->data = SDL_malloc(sample->length);
    if (sample->data == NULL) {
        SDL_free(sample);
        return NULL;
    }
    memcpy(sample->data, pWav_info->samples, sample->length);
    sample->stream = SDL_CreateAudioStream(&sample->spec, NULL);
    if (sample->stream == NULL
        || !SDL_SetAudioStreamGetCallback(sample->stream, RefillLoopingSample, sample)
        || !SDL_BindAudioStream(gAudio_device, sample->stream)) {
        DestroySample(sample);
        return NULL;
    }
    return sample;
}

void* C2_HOOK_FASTCALL PDS3BufferWav(const char* pPath, tS3_buffer_desc* pBuffer_desc) {
    FILE* f;
    int size;
    char leaf[512];
    char path[512];
    tS3_wav_file* file_data;
    tS3_wav_info wav_info;
    tSDL3_sample* sample;

    if (gS3_low_memory_mode) {
        sprintf(path, "DATA%sSOUNDS%s%s", gS3_path_separator, gS3_path_separator, pPath);
#ifdef REC2_V101A
        f = S3_low_memory_fopen(path);
#else
        f = S3_low_memory_fopen(path, "rb");
#endif
    } else if (gS3_sound_dirname[0] != '\0') {
        PDExtractFilename(leaf, pPath);
        sprintf(path, "%s%s%s", gS3_sound_dirname, gS3_path_separator, leaf);
        f = fopen(path, "rb");
    } else {
        f = fopen(pPath, "rb");
    }
    if (f == NULL) {
        gS3_last_error = eS3_error_readfile;
        return NULL;
    }
    size = S3GetFileSize(f);
    if (size == 0) {
        fclose(f);
        gS3_last_error = eS3_error_readfile;
        return NULL;
    }
    file_data = S3MemAllocate(size, kMem_S3_Windows_95_load_WAV_file);
    if (file_data == NULL) {
        fclose(f);
        gS3_last_error = eS3_error_memory;
        return NULL;
    }
    fread(file_data, 1, size, f);
    fclose(f);
    memset(&wav_info, 0, sizeof(wav_info));
    if (!S3CheckWavHeader(file_data, &wav_info.wav_info_header, &wav_info.samples, &wav_info.sample_size)) {
        S3MemFree(file_data);
        gS3_last_error = eS3_error_readfile;
        return NULL;
    }
    pBuffer_desc->field_0x14 = 0;
    pBuffer_desc->field_0x10 = 0;
    pBuffer_desc->sample_size = wav_info.sample_size;
    pBuffer_desc->sample_rate = wav_info.wav_info_header->sample_rate;
    pBuffer_desc->bytes_per_second = wav_info.wav_info_header->avg_bytes_per_second;
    pBuffer_desc->count_channels = wav_info.wav_info_header->number_of_channels;
    sample = CreateSample(&wav_info);
    S3MemFree(file_data);
    return sample;
}

void C2_HOOK_FASTCALL PDS3ReleaseSound(tS3_descriptor* pSound_descriptor) {
    tSDL3_sample* sample = pSound_descriptor->pd_handle;

    if (sample != NULL) {
        DestroySample(sample);
        /* S3ServiceChannel visits every channel and would read the freed sample through this handle */
        pSound_descriptor->pd_handle = NULL;
    }
}

int C2_HOOK_FASTCALL PDReverseAudio(tS3_channel* pChannel) {
    tSDL3_sample* sample;
    int frame_size;
    int frame_count;
    int i;
    int j;

    sample = ChannelSample(pChannel);
    if (sample == NULL) {
        return 1;
    }
    if (sample->length > 2000000) {
        return 0;
    }
    frame_size = SDL_AUDIO_FRAMESIZE(sample->spec);
    frame_count = sample->length / frame_size;
    SDL_LockAudioStream(sample->stream);
    for (i = 0; i < frame_count / 2; i++) {
        Uint8* first = &sample->data[i * frame_size];
        Uint8* last = &sample->data[(frame_count - 1 - i) * frame_size];

        for (j = 0; j < frame_size; j++) {
            Uint8 tmp = first[j];
            first[j] = last[j];
            last[j] = tmp;
        }
    }
    SDL_UnlockAudioStream(sample->stream);
    return 0;
}

int C2_HOOK_FASTCALL PDS3StopSampleChannel(tS3_channel* pChannel) {
    tSDL3_sample* sample;

    sample = ChannelSample(pChannel);
    if (sample != NULL) {
        SDL_LockAudioStream(sample->stream);
        sample->loop = false;
        SDL_ClearAudioStream(sample->stream);
        SDL_UnlockAudioStream(sample->stream);
        if (gS3_callbacks.on_sample_channel_stop != NULL && pChannel->active) {
            gS3_callbacks.on_sample_channel_stop(pChannel);
        }
    }
    if (pChannel->active) {
        pChannel->needs_service = 1;
    }
    return 1;
}

int C2_HOOK_FASTCALL PDS3UpdateChannelVolume(tS3_channel* pChannel) {
    tSDL3_sample* sample;
    int volume;
    int attenuation;

    sample = ChannelSample(pChannel);
    if (sample != NULL) {
        /* The DirectSound scale of the WIN32 version: hundredths of a decibel */
        volume = (int)(pChannel->owner_outlet->volume / 255.0f * pChannel->volume_multiplier * 11.76470588235294f);
        attenuation = volume - 3000;
        attenuation = MAX(attenuation, -9999);
        attenuation = MIN(attenuation, 0);
        SDL_SetAudioStreamGain(sample->stream, SDL_powf(10.0f, attenuation / 2000.0f));
        if (gS3_callbacks.on_sample_channel_set_volume != NULL) {
            gS3_callbacks.on_sample_channel_set_volume(pChannel, volume);
        }
    }
    return 1;
}

int C2_HOOK_FASTCALL PDS3UpdateChannelFrequency(tS3_channel* pChannel) {
    tSDL3_sample* sample;

    sample = ChannelSample(pChannel);
    if (sample != NULL && pChannel->rate > 0) {
        SDL_SetAudioStreamFrequencyRatio(sample->stream, MIN(pChannel->rate, 100000) / (float)sample->spec.freq);
    }
    return 1;
}

int C2_HOOK_FASTCALL S3PlaySample(tS3_channel* pChannel, tS3_descriptor* pDesc) {
    tSDL3_sample* sample;

    sample = ChannelSample(pChannel);
    if (sample != NULL) {
        SDL_LockAudioStream(sample->stream);
        SDL_ClearAudioStream(sample->stream);
        sample->loop = pChannel->repetitions == 0;
        SDL_PutAudioStreamData(sample->stream, sample->data, sample->length);
        if (!sample->loop) {
            SDL_FlushAudioStream(sample->stream);
        }
        SDL_UnlockAudioStream(sample->stream);
        PDS3UpdateChannelVolume(pChannel);
        PDS3UpdateChannelFrequency(pChannel);
    }
    return 1;
}

int C2_HOOK_FASTCALL S3ServiceChannel(tS3_channel* pChannel) {
    tSDL3_sample* sample;

    if (pChannel->type == 0) {
        sample = ChannelSample(pChannel);
        if (sample != NULL) {
            if (sample->loop || SDL_GetAudioStreamQueued(sample->stream) > 0 || SDL_GetAudioStreamAvailable(sample->stream) > 0) {
                return 1;
            }
        }
        PDS3StopSampleChannel(pChannel);
        return 0;
    } else if (pChannel->type == 1) {
        return !PDS3IsMIDIStopped(pChannel);
    } else if (pChannel->type == 2) {
        return PDS3IsCDAPlaying();
    }
    return 1;
}

int C2_HOOK_FASTCALL FUN_00569f85(tS3_channel* pChannel) {
    return 0;
}

tS3_error_codes C2_HOOK_FASTCALL PDS3StartMidiChannel(tS3_channel* pChannel) {
    return eS3_error_start_song;
}

int C2_HOOK_FASTCALL PDS3StopMidiChannel(tS3_channel* pChannel) {
    return 0;
}

int C2_HOOK_FASTCALL PDS3IsMIDIStopped(tS3_channel* pChannel) {
    return 1;
}

int C2_HOOK_FASTCALL PDS3StopCDAChannel(tS3_channel* pChannel) {
    return 0;
}

tS3_error_codes C2_HOOK_FASTCALL PDS3PlayCDAChannel(tS3_channel* pChannel) {
    return eS3_error_start_cda;
}

int C2_HOOK_FASTCALL PDS3IsCDAPlaying(void) {
    return 0;
}

void C2_HOOK_FASTCALL PDS3UpdateCDAVolume(tS3_channel* pChannel, int pVolume) {
}

void C2_HOOK_FASTCALL PDS3ServiceCDA(tS32 pDelta_time) {
    tS3_outlet* outlet;
    tS3_channel* channel;

    for (outlet = gS3_state.outlets; outlet != NULL; outlet = outlet->next) {
        for (channel = outlet->channel_list; channel != NULL; channel = channel->next) {
            S3ServiceChannel(channel);
        }
    }
}
