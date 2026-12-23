/*
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at https://mozilla.org/MPL/2.0/.
 *
 * Copyright 2022-2026 rec2 developers
 */

#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>

#include "sdl3.h"
#include "sdl3_platform.h"

#include "52-errors.h"
#include "globvars.h"
#include "40-main.h"
#include "61-pedestrn-phys.h"
#include "phystest.h"

int main(int argc, char *argv[]) {
    int i;
    char *path;
    bool fullscreen = false;
    bool windowed = false;
    long port;
    char* end;

    gAFE = 0;
    SetDefaultPedFolderNames();
    for (i = 1; i < argc; i++) {
        if (SDL_strcasecmp(argv[i], "-NOCUTSCENE") == 0 || SDL_strcasecmp(argv[i], "-NOCUTSCENES") == 0) {
            gNoCutscenes = 1;
        } else if (SDL_strcasecmp(argv[i], "-ZOMBIE") == 0) {
            SetZombiePedFolderNames();
        } else if (SDL_strcasecmp(argv[i], "-BLOOD") == 0) {
            SetBloodPedFolderNames();
        } else if (SDL_strcasecmp(argv[i], "-ALIEN") == 0) {
            SetAlienPedFolderNames();
        } else if (SDL_strcasecmp(argv[i], "-AFE") == 0) {
            gAFE = 1;
        } else if (SDL_strcasecmp(argv[i], "-NOVSYNC") == 0) {
            SDL3SetVsync(false);
        } else if (SDL_strcasecmp(argv[i], "-FULLSCREEN") == 0) {
            fullscreen = true;
        } else if (SDL_strcasecmp(argv[i], "-WINDOW") == 0) {
            windowed = true;
        } else if (SDL_strcasecmp(argv[i], "-PORT") == 0 && i + 1 < argc) {
            i++;
            port = SDL_strtol(argv[i], &end, 10);
            if (*end != '\0' || port <= 0 || port > 65535) {
                SDL_Log("-PORT needs a port number from 1 to 65535, not \"%s\"", argv[i]);
            } else {
                SDL3NetSetGamePort((int)port);
            }
        } else if (SDL_strcasecmp(argv[i], "-JOIN") == 0 && i + 1 < argc) {
            i++;
            if (!SDL3NetAddDirectHost(argv[i])) {
                SDL_Log("-JOIN needs host:port (at most 4 of them), not \"%s\"", argv[i]);
            }
        } else if (PhysTest_ParseArgs(&i, argc, argv)) {
//        } else if (SDL_strcmp(argv[i], "-SCALEMOUSE") == 0) {
//            gScale_mouse = 1;
        } else {
            SDL_Log("Unknown argument: \"%s\"", argv[i]);
        }
    }
    /* Windowed by default; -WINDOW wins over -FULLSCREEN */
    SDL3SetFullscreen(fullscreen && !windowed);
    path = SDL_GetCurrentDirectory();
    if (path == NULL) {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "SDL_GetCurrentDirectory() failed (%s)", SDL_GetError());
        SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_ERROR, "SDL_GetCurrentDirectory failed", SDL_GetError(), NULL);
        SDL_Quit();
        return 1;
    }
    SDL_strlcpy(gPathNetworkIni, path, SDL_arraysize(gPathNetworkIni));

    /* Audio starts in PDS3Init, so a system without a working audio backend still runs */
    if (!SDL_Init(SDL_INIT_VIDEO | SDL_INIT_GAMEPAD)) {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "SDL_Init failed (%s)", SDL_GetError());
        SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_ERROR, "SDL_Init failed", SDL_GetError(), NULL);
        return 1;
    }

    g_PerformanceFrequency = SDL_GetPerformanceFrequency();

    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 2);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 1);
    SDL_GL_SetAttribute(SDL_GL_DOUBLEBUFFER, 1);

    g_SDL_Window = SDL_CreateWindow("Carmageddon II", 640, 480, SDL_WINDOW_OPENGL | SDL_WINDOW_RESIZABLE
        /* The physics tests run out of sight. */
        | (PhysTest_Active() ? SDL_WINDOW_HIDDEN : 0));
    if (g_SDL_Window == NULL) {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "SDL_CreateWindow failed (%s)", SDL_GetError());
        SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_ERROR, "SDL_CreateWindow failed", SDL_GetError(), NULL);
        SDL_Quit();
        return 1;
    }
    gHWnd = g_SDL_Window;
    /* Typed characters come from SDL_EVENT_TEXT_INPUT (PDGetKeyboardCharacter) */
    SDL_StartTextInput(g_SDL_Window);

    const char* args[] = { "rec2", NULL };

    GameMain(1, args);

    SDL_Quit();
    return 0;
}
