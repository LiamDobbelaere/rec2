/*
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at https://mozilla.org/MPL/2.0/.
 *
 * Copyright 2022-2026 rec2 developers
 */

#ifndef REC2_SDL3_PLATFORM_H
#define REC2_SDL3_PLATFORM_H

extern void *gHWnd;

/* -PORT: UDP port of the game socket (0, the default, lets the system pick one) */
extern void SDL3NetSetGamePort(int pPort);

/* -JOIN host:port: a game to list in the join list next to the ones found on the LAN. Returns 0 if the
 * argument is malformed or the list is full. */
extern int SDL3NetAddDirectHost(const char* pHost_and_port);

#endif /* REC2_SDL3_PLATFORM_H */