/*
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at https://mozilla.org/MPL/2.0/.
 *
 * Copyright 2022-2026 rec2 developers
 */

#include "sdl3_ssdx.h"

#include <SDL3/SDL.h>
#include <s3/internal/audio.h>
#include <s3/internal/resource.h>
#include <s3/internal/sample.h>

#include "platform.h"
#include "52-errors.h"
#include "platform_file.h"

/* Samples keep their WAV PCM (U8 or native S16, mono or stereo). They are fed to their
 * stream as float stereo in small blocks, so the play position is known (reverse) and
 * the 3D pan can be applied per side. Volume uses the stream gain. */
#define SDL3_FEED_FRAMES 512
#define SDL3_STREAM_FRAME_SIZE ((int)(2 * sizeof(float)))

typedef struct tSDL3_sample {
    SDL_AudioSpec format;
    Uint8 *data;
    Uint32 length;
    int frame_size;
    int frames;
    SDL_AudioStream *stream;
    bool playing;
    bool loop;
    int position;
    float pan_left;
    float pan_right;
    float fed_left;
    float fed_right;
} tSDL3_sample;

tPD_S3_config gPD_S3_config;
static SDL_AudioDeviceID gAudioDevice;
static bool gAudio_subsystem_started;

static tSDL3_sample *ChannelSample(tS3_channel *pChannel) {
    if (pChannel == NULL || pChannel->type != 0 || pChannel->descriptor == NULL || pChannel->descriptor->type != 0) {
        return NULL;
    }
    return pChannel->descriptor->pd_handle;
}

/* DirectSound volume and pan are attenuations in hundredths of a decibel. */
static float DirectSoundGain(int pHundredths_db) {
    return SDL_powf(10.0f, pHundredths_db / 2000.0f);
}

SDL_AudioDeviceID SDL3AudioDevice(void) {
    return gAudioDevice;
}

/* Reverses pFrames sample frames of pFrame_size bytes in place. */
static void SDL3ReverseFrames(void *pData, int pFrames, int pFrame_size) {
    Uint8 *first = pData;
    Uint8 *last = first + (pFrames - 1) * pFrame_size;
    Uint8 byte;
    int i;

    for (; first < last; first += pFrame_size, last -= pFrame_size) {
        for (i = 0; i < pFrame_size; i++) {
            byte = first[i];
            first[i] = last[i];
            last[i] = byte;
        }
    }
}

int C2_HOOK_FASTCALL PDS3Init(void) {
    char resolved[1024];
    SDL_PathInfo info;

    SDL_strlcpy(gS3_path_separator, "/", sizeof(gS3_path_separator));
    SDL_strlcpy(gS3_sound_folder_name, "SOUND", sizeof(gS3_sound_folder_name));
    SDL_zero(gPD_S3_config);
    if (!SDL_WasInit(SDL_INIT_AUDIO)) {
        if (!SDL_InitSubSystem(SDL_INIT_AUDIO)) {
            dr_dprintf("SDL3 audio: SDL_InitSubSystem(SDL_INIT_AUDIO) failed: %s", SDL_GetError());
            return 0;
        }
        gAudio_subsystem_started = true;
    }
    if (gAudioDevice == 0) {
        gAudioDevice = SDL_OpenAudioDevice(SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK, NULL);
    }
    if (gAudioDevice == 0) {
        dr_dprintf("SDL3 audio: cannot open the default playback device: %s", SDL_GetError());
        return 0;
    }
    if (!SDL_GetPathInfo(PDResolvePath("DATA/SOUND/SOUND.TXT", resolved, sizeof(resolved)), &info)) {
        dr_dprintf("SDL3 audio: DATA/SOUND/SOUND.TXT not found, S3 will have no sound bank");
    }
    gPD_S3_config.free_direct_sound = 1;
    S3Enable();
    if (SDL3MusicInit()) {
        S3EnableCDA();
    }
    return 1;
}

void C2_HOOK_FASTCALL PDS3Stop(void) {
    SDL3MusicShutdown();
    if (gAudioDevice != 0) {
        SDL_CloseAudioDevice(gAudioDevice);
        gAudioDevice = 0;
    }
    if (gAudio_subsystem_started) {
        SDL_QuitSubSystem(SDL_INIT_AUDIO);
        gAudio_subsystem_started = false;
    }
}

int SSDXStart(void *p_hWnd, int p_DirectDraw, int p_EnumerateDDX, int p_flags) {
    /* S3 owns the audio device. */
    return 0;
}

void SSDXStop(void) {
    PDS3Stop();
}

void SSDXRelease(void) {
}

const char *C2_HOOK_FASTCALL PDS3GetWorkingDirectory(int pArg1) {
    return ".";
}

static float SampleValue(const tSDL3_sample *pSample, const Uint8 *pFrame, int pChannel) {
    Sint16 value;

    if (pSample->format.format == SDL_AUDIO_U8) {
        return (pFrame[pChannel] - 128) / 128.0f;
    }
    SDL_memcpy(&value, pFrame + pChannel * sizeof(value), sizeof(value));
    return value / 32768.0f;
}

/* Converts pCount frames to float stereo, ramping the side gains from the last block. */
static void ConvertFrames(const tSDL3_sample *pSample, float *pOut, int pFirst, int pCount) {
    const Uint8 *frame = pSample->data + pFirst * pSample->frame_size;
    float left;
    float right;
    float t;
    int i;

    for (i = 0; i < pCount; i++, frame += pSample->frame_size) {
        t = (float)(i + 1) / pCount;
        left = SampleValue(pSample, frame, 0);
        right = pSample->format.channels == 2 ? SampleValue(pSample, frame, 1) : left;
        pOut[2 * i] = left * (pSample->fed_left + (pSample->pan_left - pSample->fed_left) * t);
        pOut[2 * i + 1] = right * (pSample->fed_right + (pSample->pan_right - pSample->fed_right) * t);
    }
}

/* Called with the stream locked. */
static void FeedSample(tSDL3_sample *pSample, SDL_AudioStream *pStream, int pFrames) {
    float buffer[SDL3_FEED_FRAMES * 2];
    int count;

    while (pSample->playing && pFrames > 0) {
        if (pSample->position >= pSample->frames) {
            pSample->position = 0;
        }
        count = SDL_min(SDL_min(pFrames, pSample->frames - pSample->position), SDL3_FEED_FRAMES);
        ConvertFrames(pSample, buffer, pSample->position, count);
        pSample->fed_left = pSample->pan_left;
        pSample->fed_right = pSample->pan_right;
        if (!SDL_PutAudioStreamData(pStream, buffer, count * SDL3_STREAM_FRAME_SIZE)) {
            pSample->playing = false;
            break;
        }
        pSample->position += count;
        pFrames -= count;
        if (pSample->position >= pSample->frames && !pSample->loop) {
            pSample->playing = false;
            SDL_FlushAudioStream(pStream);
        }
    }
}

static void SDLCALL SampleStreamCallback(void *pUserdata, SDL_AudioStream *pStream, int pAdditional, int pTotal) {
    FeedSample(pUserdata, pStream, pAdditional / SDL3_STREAM_FRAME_SIZE);
}

static bool SampleBusy(tSDL3_sample *pSample) {
    bool busy;

    if (pSample->stream == NULL || !SDL_LockAudioStream(pSample->stream)) {
        return false;
    }
    busy = pSample->playing || SDL_GetAudioStreamQueued(pSample->stream) > 0
        || SDL_GetAudioStreamAvailable(pSample->stream) > 0;
    SDL_UnlockAudioStream(pSample->stream);
    return busy;
}

static void FreeSample(tSDL3_sample *pSample) {
    if (pSample->stream != NULL) {
        SDL_DestroyAudioStream(pSample->stream);
    }
    SDL_free(pSample->data);
    SDL_free(pSample);
}

void C2_HOOK_FASTCALL PDS3ReleaseSound(tS3_descriptor *pSound_descriptor) {
    tSDL3_sample *sample = pSound_descriptor->pd_handle;

    if (sample != NULL) {
        FreeSample(sample);
        pSound_descriptor->pd_handle = NULL;
    }
}

/* Keeps U8 and native S16 mono/stereo as loaded; anything else becomes S16. */
static bool NormalizeSample(tSDL3_sample *pSample) {
    SDL_AudioSpec target;
    Uint8 *converted;
    int converted_length;

    if ((pSample->format.format == SDL_AUDIO_U8 || pSample->format.format == SDL_AUDIO_S16)
            && (pSample->format.channels == 1 || pSample->format.channels == 2)) {
        return true;
    }
    target.format = SDL_AUDIO_S16;
    target.channels = SDL_min(pSample->format.channels, 2);
    target.freq = pSample->format.freq;
    if (!SDL_ConvertAudioSamples(&pSample->format, pSample->data, (int)pSample->length, &target, &converted, &converted_length)) {
        return false;
    }
    SDL_free(pSample->data);
    pSample->data = converted;
    pSample->length = converted_length;
    pSample->format = target;
    return true;
}

void *C2_HOOK_FASTCALL PDS3BufferWav(const char *pPath, tS3_buffer_desc *pBuffer_desc) {
    SDL_AudioSpec stream_format;
    char path[768];
    char filename[256];
    char resolved[1024];
    tSDL3_sample *sample;

    if (gS3_low_memory_mode) {
        /* WIN32 reads it through S3_low_memory_fopen, which never returns a file */
        gS3_last_error = eS3_error_readfile;
        return NULL;
    } else if (gS3_sound_dirname[0] != '\0') {
        PDExtractFilename(filename, pPath);
        SDL_snprintf(path, sizeof(path), "%s%s%s", gS3_sound_dirname, gS3_path_separator, filename);
        pPath = path;
    }

    sample = SDL_calloc(1, sizeof(*sample));
    if (sample == NULL) {
        gS3_last_error = eS3_error_memory;
        return NULL;
    }
    if (!SDL_LoadWAV(PDResolvePath(pPath, resolved, sizeof(resolved)), &sample->format, &sample->data, &sample->length)) {
        dr_dprintf("SDL3 audio: cannot load sample '%s': %s", pPath, SDL_GetError());
        gS3_last_error = eS3_error_readfile;
        FreeSample(sample);
        return NULL;
    }
    if (!NormalizeSample(sample)) {
        dr_dprintf("SDL3 audio: cannot convert sample '%s' (%s, %d channels): %s", pPath,
            SDL_GetAudioFormatName(sample->format.format), sample->format.channels, SDL_GetError());
        gS3_last_error = eS3_error_readfile;
        FreeSample(sample);
        return NULL;
    }
    sample->frame_size = SDL_AUDIO_FRAMESIZE(sample->format);
    sample->frames = (int)(sample->length / sample->frame_size);
    if (sample->frames == 0 || sample->length > SDL_MAX_SINT32) {
        dr_dprintf("SDL3 audio: sample '%s' has no usable PCM data (%u bytes)", pPath, (unsigned int)sample->length);
        gS3_last_error = eS3_error_readfile;
        FreeSample(sample);
        return NULL;
    }
    sample->pan_left = sample->pan_right = 1.0f;
    sample->fed_left = sample->fed_right = 1.0f;
    stream_format.format = SDL_AUDIO_F32;
    stream_format.channels = 2;
    stream_format.freq = sample->format.freq;
    sample->stream = SDL_CreateAudioStream(&stream_format, NULL);
    if (sample->stream == NULL || !SDL_SetAudioStreamGetCallback(sample->stream, SampleStreamCallback, sample)
            || !SDL_BindAudioStream(gAudioDevice, sample->stream)) {
        dr_dprintf("SDL3 audio: cannot create a stream for sample '%s': %s", pPath, SDL_GetError());
        gS3_last_error = eS3_error_digi_init;
        FreeSample(sample);
        return NULL;
    }
    pBuffer_desc->field_0x14 = 0;
    pBuffer_desc->field_0x10 = 0;
    pBuffer_desc->sample_size = sample->length;
    pBuffer_desc->sample_rate = sample->format.freq;
    pBuffer_desc->count_channels = sample->format.channels;
    pBuffer_desc->bytes_per_second = sample->format.freq * sample->frame_size;
    return sample;
}

int C2_HOOK_FASTCALL PDS3StopSampleChannel(tS3_channel *pChannel) {
    tSDL3_sample *sample = ChannelSample(pChannel);

    if (sample != NULL) {
        if (SDL_LockAudioStream(sample->stream)) {
            sample->playing = false;
            sample->loop = false;
            SDL_ClearAudioStream(sample->stream);
            SDL_UnlockAudioStream(sample->stream);
        }
        if (pChannel->active && gS3_callbacks.on_sample_channel_stop != NULL) {
            gS3_callbacks.on_sample_channel_stop(pChannel);
        }
    }
    if (pChannel->active) {
        pChannel->needs_service = 1;
    }
    return 1;
}

/* Same attenuation as the WIN32 DirectSound path, converted to linear gains. Pan is
 * applied to every spatial channel (WIN32 skips it at exactly 0 dB and leaves the
 * buffer's previous pan on non-spatial channels). */
int C2_HOOK_FASTCALL PDS3UpdateChannelVolume(tS3_channel *pChannel) {
    tSDL3_sample *sample;
    int volume;
    int pan;
    float left = 1.0f;
    float right = 1.0f;

    if (pChannel->type == 2) {
        PDS3UpdateCDAVolume(pChannel, pChannel->owner_outlet->volume);
        return 1;
    }
    sample = ChannelSample(pChannel);
    if (sample == NULL) {
        return 1;
    }
    volume = (int)(pChannel->volume_multiplier * (pChannel->owner_outlet->volume / 255.0) * 11.764705882352942) - 3000;
    volume = SDL_clamp(volume, -9999, 0);
    if (pChannel->spatial_sound) {
        pan = SDL_clamp((int)(pChannel->field_0x28 * 9999.0), -9999, 9999);
        if (pan > 0) {
            left = DirectSoundGain(-pan);
        } else if (pan < 0) {
            right = DirectSoundGain(pan);
        }
        if (gS3_callbacks.on_sample_channel_set_pan != NULL) {
            gS3_callbacks.on_sample_channel_set_pan(pChannel, pChannel->field_0x28);
        }
    }
    if (SDL_LockAudioStream(sample->stream)) {
        SDL_SetAudioStreamGain(sample->stream, DirectSoundGain(volume));
        sample->pan_left = left;
        sample->pan_right = right;
        SDL_UnlockAudioStream(sample->stream);
    }
    if (gS3_callbacks.on_sample_channel_set_volume != NULL) {
        gS3_callbacks.on_sample_channel_set_volume(pChannel, pChannel->volume_multiplier);
    }
    return 1;
}

int C2_HOOK_FASTCALL PDS3UpdateChannelFrequency(tS3_channel *pChannel) {
    tSDL3_sample *sample = ChannelSample(pChannel);

    if (sample != NULL && pChannel->rate > 0) {
        float ratio = SDL_min(pChannel->rate, 100000) / (float)sample->format.freq;

        SDL_SetAudioStreamFrequencyRatio(sample->stream, SDL_clamp(ratio, 0.01f, 100.0f));
    }
    return 1;
}

/* DirectSound restarts a one-shot buffer at 0 and leaves a looping buffer that is
 * already playing where it is. */
int C2_HOOK_FASTCALL S3PlaySample(tS3_channel *pChannel, tS3_descriptor *pDesc) {
    tSDL3_sample *sample = ChannelSample(pChannel);
    bool loop;

    if (sample == NULL || !SDL_LockAudioStream(sample->stream)) {
        return 1;
    }
    loop = pChannel->repetitions == 0;
    PDS3UpdateChannelVolume(pChannel);
    PDS3UpdateChannelFrequency(pChannel);
    if (!(loop && sample->loop && sample->playing)) {
        SDL_ClearAudioStream(sample->stream);
        sample->position = 0;
        sample->fed_left = sample->pan_left;
        sample->fed_right = sample->pan_right;
    }
    sample->loop = loop;
    sample->playing = true;
    SDL_UnlockAudioStream(sample->stream);
    return 1;
}

/* WIN32 reverses the whole DirectSound buffer in place (byte by byte, which garbles
 * 16-bit samples) and lets the play cursor run on at the same offset, which jumps to
 * the mirrored point of the sound. Here the frames are reversed and playback resumes
 * at the frame that was about to be heard, so it continues backwards from there. */
int C2_HOOK_FASTCALL PDReverseAudio(tS3_channel *pChannel) {
    tSDL3_sample *sample = ChannelSample(pChannel);
    int queued;
    int current = 0;
    bool resume;

    if (sample == NULL) {
        return 1;
    }
    if (!SDL_LockAudioStream(sample->stream)) {
        return 1;
    }
    queued = SDL_GetAudioStreamQueued(sample->stream);
    resume = sample->playing || queued > 0;
    if (resume) {
        current = sample->position - SDL_max(queued, 0) / SDL3_STREAM_FRAME_SIZE;
        if (current < 0) {
            current = sample->loop ? sample->frames + current % sample->frames : 0;
        }
        current = SDL_min(current, sample->frames);
    }
    SDL3ReverseFrames(sample->data, sample->frames, sample->frame_size);
    if (resume) {
        SDL_ClearAudioStream(sample->stream);
        sample->position = sample->frames - current;
        sample->playing = sample->position < sample->frames || sample->loop;
        if (!sample->playing) {
            SDL_FlushAudioStream(sample->stream);
        }
    }
    SDL_UnlockAudioStream(sample->stream);
    return 0;
}

int C2_HOOK_FASTCALL S3ServiceChannel(tS3_channel *pChannel) {
    tSDL3_sample *sample;

    if (pChannel->type == 0) {
        sample = ChannelSample(pChannel);
        if (sample != NULL && SampleBusy(sample)) {
            return 1;
        }
        PDS3StopSampleChannel(pChannel);
        return 0;
    } else if (pChannel->type == 1) {
        return !PDS3IsMIDIStopped(pChannel);
    } else if (pChannel->type == 2) {
        return PDS3IsCDAPlaying();
    }
    return 0;
}

int C2_HOOK_FASTCALL FUN_00569f85(tS3_channel* pChannel) {
    return 0;
}

/* SDL core has no MIDI synthesizer. The game uses CD audio (Ogg on SDL3) for music. */
tS3_error_codes C2_HOOK_FASTCALL PDS3StartMidiChannel(tS3_channel *pChannel) {
    return eS3_error_start_song;
}

int C2_HOOK_FASTCALL PDS3StopMidiChannel(tS3_channel *pChannel) {
    return 0;
}

int C2_HOOK_FASTCALL PDS3IsMIDIStopped(tS3_channel *pChannel) {
    return 1;
}

void C2_HOOK_FASTCALL PDS3ServiceCDA(tS32 pDelta_time) {
    tS3_outlet *outlet;
    tS3_channel *channel;

    for (outlet = gS3_state.outlets; outlet != NULL; outlet = outlet->next) {
        for (channel = outlet->channel_list; channel != NULL; channel = channel->next) {
            if (channel->active && !channel->needs_service) {
                S3ServiceChannel(channel);
            }
        }
    }
}
