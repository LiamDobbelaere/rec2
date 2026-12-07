/*
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at https://mozilla.org/MPL/2.0/.
 *
 * Copyright 2022-2026 rec2 developers
 */

#include "platform_file.h"

#include <SDL3/SDL.h>

#ifndef SDL_PLATFORM_WINDOWS

#define DIRECTORY_CACHE_SIZE 32

typedef struct tDirectory_listing {
    char path[1024];
    SDL_Time modify_time;
    char** names;
    int count;
} tDirectory_listing;

/* The game probes many files that don't exist (PIX/TIF pairs), so keep the listings of the last directories */
static tDirectory_listing gDirectory_listings[DIRECTORY_CACHE_SIZE];
static int gNext_directory_listing;

static void ReadDirectoryListing(tDirectory_listing* pListing, const SDL_PathInfo* pInfo) {

    SDL_free(pListing->names);
    pListing->names = SDL_GlobDirectory(pListing->path, "*", 0, &pListing->count);
    if (pListing->names == NULL) {
        pListing->count = 0;
    }
    pListing->modify_time = pInfo->modify_time;
}

static const char* FindName(const tDirectory_listing* pListing, const char* pName) {
    const char* match;
    int i;

    match = NULL;
    for (i = 0; i < pListing->count; i++) {
        if (SDL_strcmp(pListing->names[i], pName) == 0) {
            return pListing->names[i];
        }
        /* MatchDirectoryEntry replaces the name in place, and Unicode case folding can match a name of a
         * different UTF-8 length (sharp s and capital sharp s), so only take matches of the same length.
         * The game's file names are ASCII. */
        if (match == NULL && SDL_strlen(pListing->names[i]) == SDL_strlen(pName)
            && SDL_strcasecmp(pListing->names[i], pName) == 0) {
            match = pListing->names[i];
        }
    }
    return match;
}

/* Replaces pName, an entry of pDirectory that does not exist with this spelling, by the entry that matches it ignoring case */
static void MatchDirectoryEntry(const char* pDirectory, char* pName) {
    SDL_PathInfo info;
    tDirectory_listing* listing;
    const char* match;
    int i;

    if (!SDL_GetPathInfo(pDirectory, &info) || info.type != SDL_PATHTYPE_DIRECTORY) {
        return;
    }
    listing = NULL;
    for (i = 0; i < DIRECTORY_CACHE_SIZE; i++) {
        if (gDirectory_listings[i].names != NULL && SDL_strcmp(gDirectory_listings[i].path, pDirectory) == 0) {
            listing = &gDirectory_listings[i];
            break;
        }
    }
    if (listing == NULL) {
        listing = &gDirectory_listings[gNext_directory_listing];
        gNext_directory_listing = (gNext_directory_listing + 1) % DIRECTORY_CACHE_SIZE;
        SDL_strlcpy(listing->path, pDirectory, sizeof(listing->path));
        ReadDirectoryListing(listing, &info);
    } else if (listing->modify_time != info.modify_time) {
        ReadDirectoryListing(listing, &info);
    }
    match = FindName(listing, pName);
    if (match != NULL) {
        SDL_memcpy(pName, match, SDL_strlen(pName));
    }
}

const char* PDResolvePath(const char* pPath, char* pResolved, size_t pSize) {
    SDL_PathInfo info;
    char* start;
    char* end;
    char* c;
    char separator;

    if (SDL_strlcpy(pResolved, pPath, pSize) >= pSize) {
        return pPath;
    }
    for (c = pResolved; *c != '\0'; c++) {
        if (*c == '\\') {
            *c = '/';
        }
    }
    if (SDL_GetPathInfo(pResolved, &info)) {
        return pResolved;
    }
    /* Fix the case of every component that does not exist; a missing last component keeps its spelling (new files) */
    for (start = pResolved; *start != '\0'; start = end) {
        if (*start == '/') {
            end = start + 1;
            continue;
        }
        end = start;
        while (*end != '\0' && *end != '/') {
            end++;
        }
        separator = *end;
        *end = '\0';
        if (!SDL_GetPathInfo(pResolved, &info)) {
            if (start == pResolved) {
                MatchDirectoryEntry(".", start);
            } else if (start == pResolved + 1) {
                MatchDirectoryEntry("/", start);
            } else {
                start[-1] = '\0';
                MatchDirectoryEntry(pResolved, start);
                start[-1] = '/';
            }
        }
        *end = separator;
    }
    return pResolved;
}

#else

const char* PDResolvePath(const char* pPath, char* pResolved, size_t pSize) {

    return pPath;
}

#endif

FILE* PDFileOpen(const char* pPath, const char* pMode) {
    char path[1024];

    return fopen(PDResolvePath(pPath, path, sizeof(path)), pMode);
}

int PDFileRemove(const char* pPath) {
    char path[1024];

    return remove(PDResolvePath(pPath, path, sizeof(path)));
}
