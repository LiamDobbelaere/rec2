/*
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at https://mozilla.org/MPL/2.0/.
 *
 * Copyright 2022-2026 rec2 developers
 */

#ifndef C2_PLATFORM_FILE_H
#define C2_PLATFORM_FILE_H

#include <stddef.h>
#include <stdio.h>

/*
 * File access goes through the platform, so it can map the game's file names to the host file system
 * (case-insensitive lookup and '\\' separators on Linux). The original calls the C library directly.
 */
#ifdef REC2_MATCHING
#define PDFileOpen fopen
#define PDFileRemove remove
#else
extern FILE* PDFileOpen(const char* pPath, const char* pMode);

/* Removes the file PDFileOpen would open for pPath */
extern int PDFileRemove(const char* pPath);

/* Copies pPath to pResolved as the host file system names it and returns pResolved, or returns pPath when nothing needs mapping */
extern const char* PDResolvePath(const char* pPath, char* pResolved, size_t pSize);
#endif

#endif // C2_PLATFORM_FILE_H
