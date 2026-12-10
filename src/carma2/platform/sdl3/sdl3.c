/*
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at https://mozilla.org/MPL/2.0/.
 *
 * Copyright 2022-2026 rec2 developers
 */

#include "sdl3.h"

#include <SDL3/SDL.h>

#include "sdl3_input.h"
#include "sdl3_ssdx.h"

#include "25-grafdata.h"
#include "05-drmem.h"
#include "52-errors.h"
#include "globvars.h"
#include "18-graphics2.h"
#include "02-init.h"
#include "42-input.h"
#include "platform.h"
#include "platform_file.h"
#include "41-utility.h"
#include "phystest.h"

#include <stdlib.h>

#ifdef SDL_PLATFORM_WINDOWS
#include <windows.h>
#include <direct.h>
#else
#include <libgen.h>
#include <sys/stat.h>
#endif

#if defined(C2_WIN32_DEBUG)
#define DR_DPRINTF(...) dr_dprintf(__VA_ARGS__)
#else
#define DR_DPRINTF(...)
#endif

int gDefault_spec_index = 1;
int gDefault_data_index = 1;
tGraf_spec gGraf_specs[2] = {
    { 8, 1, 0, 320, 200, 0, 0, "32X20X8", "320x200 init string", 320, 320, 200, 0 },
    { 8, 1, 0, 640, 480, 0, 0, "64X48X8", "640x480 init string", 640, 640, 480, 0 },
};
int gNbPixelBits;
char gPathNetworkIni[256];
Uint64 g_PerformanceFrequency;
static Uint64 gTimer_start;
SDL_Window *g_SDL_Window;
void *gPDActionReplayBuffer;
int gPDActionReplayBufferSize;
int gKeyboardBufferLength;
unsigned char gKeyboardBuffer[20];
void *gHWnd;
bool gMouseLButtonDown;
bool gMouseRButtonDown;
float gPD_mouse_position_x;
float gCursorPos_LastClick_x;
float gPD_mouse_position_y;
float gCursorPos_LastClick_y;
bool gCursorPos_LastClick_Valid;
static bool gFullscreen;
static bool gVsync_wanted = true;
bool gWindow_inactive;
tU32 gTime_app_activated;
char gFatalErrorMessage[512];
bool gIsFatalError;
int gExit_code;
br_diaghandler gPD_error_handler;
int gGraf_spec_index;
char* gRenderer = "glrend";
int gUnknown_int_0074ca94;
int gUnknown_int_0074cf48;
tJoystick_info g_Joystick_infos[16];
int g_Count_Joystick_infos;

const char gExtendedAsciiToNormalAscii[128] = {
    ' ', ' ',  ' ',  ' ', ' ',  ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ',
    ' ', '\'', '\'', ' ', ' ',  ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ',
    ' ', '~',  'c',  '$', '*',  'Y', '|', ' ', '"', 'c', 'a', '<', '-', '-', 'R', '-',
    'o', ' ',  '2',  '3', '\'', 'u', ' ', '.', ',', '1', 'o', '>', ' ', ' ', ' ', '{',
    'A', 'A',  'A',  'A', 'A',  'A', 'A', 'C', 'E', 'E', 'E', 'E', 'I', 'I', 'I', 'I',
    'D', '}',  'O',  'O', 'O',  'O', 'O', 'x', '0', 'U', 'U', 'U', 'U', 'Y', 'b', 'B',
    'a', 'a',  'a',  'a', 'a',  'a', 'a', 'C', 'e', 'e', 'e', 'e', 'i', 'i', 'i', 'i',
    'd', '}',  'o',  'o', 'o',  'o', 'o', '/', '0', 'u', 'u', 'u', 'u', 'y', 'b', 'y',
};

/* Queues typed text as the WIN32 version queues WM_CHAR: Latin-1, no control characters */
static void QueueText(const char* pText) {
    char buffer[256];
    size_t length;
    Uint32 c;

    length = SDL_strlen(pText);
    while (length != 0) {
        c = SDL_StepUTF8(&pText, &length);
        if (c < 0x20 || c == 0x7f || c > 0xff) {
            continue;
        }
        if (gKeyboardBufferLength >= SDL_arraysize(gKeyboardBuffer)) {
            memmove(gKeyboardBuffer, &gKeyboardBuffer[1], SDL_arraysize(gKeyboardBuffer) - 1);
            gKeyboardBufferLength = SDL_arraysize(gKeyboardBuffer) - 1;
        }
        gKeyboardBuffer[gKeyboardBufferLength] = (unsigned char)c;
        gKeyboardBufferLength++;
        strncpy(buffer, (char*)gKeyboardBuffer, gKeyboardBufferLength);
        buffer[gKeyboardBufferLength] = '\0';
        DR_DPRINTF("KEY PRESSED, BUFFER NOW IS: '%s'", buffer);
    }
}

bool SDL3GetFullscreen(void) {

    if (g_SDL_Window != NULL) {
        return (SDL_GetWindowFlags(g_SDL_Window) & SDL_WINDOW_FULLSCREEN) != 0;
    }
    return gFullscreen;
}

/* Desktop fullscreen; before the screen is allocated this only picks the starting mode */
void SDL3SetFullscreen(bool pFullscreen) {

    gFullscreen = pFullscreen;
    if (g_SDL_Window != NULL && gScreen != NULL) {
        SDL_SetWindowFullscreen(g_SDL_Window, pFullscreen);
    }
}

bool SDL3GetVsyncWanted(void) {
    return gVsync_wanted;
}

/* Adaptive vsync when the driver has it, plain vsync otherwise; applied to the current GL context */
void SDL3SetVsync(bool pEnabled) {

    gVsync_wanted = pEnabled;
    if (SDL_GL_GetCurrentContext() == NULL) {
        return;
    }
    if (!pEnabled) {
        SDL_GL_SetSwapInterval(0);
    } else if (!SDL_GL_SetSwapInterval(-1)) {
        SDL_GL_SetSwapInterval(1);
    }
}

/* The largest 4:3 area of a pWidth x pHeight window, centred: glrend letterboxes the screen into it */
static void SDL3GetPresentationRect(int pWidth, int pHeight, float* pX, float* pY, float* pView_width, float* pView_height) {

    if (pWidth * 3 > pHeight * 4) {
        *pView_height = (float)pHeight;
        *pView_width = pHeight * 4 / 3.0f;
    } else {
        *pView_width = (float)pWidth;
        *pView_height = pWidth * 3 / 4.0f;
    }
    *pX = (pWidth - *pView_width) / 2.0f;
    *pY = (pHeight - *pView_height) / 2.0f;
}

/* Maps a window position to the 640x480 screen */
static void SDL3WindowToScreen(float pX, float pY, float* pScreen_x, float* pScreen_y) {
    int window_width;
    int window_height;
    int pixel_width;
    int pixel_height;
    int screen_width;
    int screen_height;
    float x;
    float y;
    float view_x;
    float view_y;
    float view_width;
    float view_height;

    if (gScreen != NULL) {
        screen_width = gScreen->width;
        screen_height = gScreen->height;
    } else {
        screen_width = 640;
        screen_height = 480;
    }
    if (!SDL_GetWindowSize(g_SDL_Window, &window_width, &window_height)
        || !SDL_GetWindowSizeInPixels(g_SDL_Window, &pixel_width, &pixel_height)
        || window_width <= 0 || window_height <= 0 || pixel_width <= 0 || pixel_height <= 0) {
        *pScreen_x = pX;
        *pScreen_y = pY;
        return;
    }
    x = pX * pixel_width / window_width;
    y = pY * pixel_height / window_height;
    SDL3GetPresentationRect(pixel_width, pixel_height, &view_x, &view_y, &view_width, &view_height);
    x = (x - view_x) * screen_width / view_width;
    y = (y - view_y) * screen_height / view_height;
    *pScreen_x = SDL_clamp(x, 0.0f, (float)(screen_width - 1));
    *pScreen_y = SDL_clamp(y, 0.0f, (float)(screen_height - 1));
}

bool gFullscreen_return_held;

void SDL3ServiceMessages(void) {
    SDL_Event event;

    while (SDL_PollEvent(&event)) {
        if (event.type == SDL_EVENT_MOUSE_MOTION) {
            SDL3WindowToScreen(event.motion.x, event.motion.y, &gPD_mouse_position_x, &gPD_mouse_position_y);
        } else if (event.type == SDL_EVENT_KEY_DOWN && event.key.scancode == SDL_SCANCODE_RETURN
                   && (event.key.mod & SDL_KMOD_ALT) && !event.key.repeat) {
            SDL3SetFullscreen(!SDL3GetFullscreen());
            gFullscreen_return_held = true;
        } else if (event.type == SDL_EVENT_QUIT) {
            if (gBr_initialized) {
                DRBrEnd();
            }
            PDShutdownSystem();
        } else if (event.type == SDL_EVENT_MOUSE_BUTTON_DOWN || event.type == SDL_EVENT_MOUSE_BUTTON_UP) {
            bool pressed = event.type == SDL_EVENT_MOUSE_BUTTON_DOWN && !gWindow_inactive;

            if (event.button.button == SDL_BUTTON_LEFT) {
                gMouseLButtonDown = pressed;
            } else if (event.button.button == SDL_BUTTON_RIGHT) {
                gMouseRButtonDown = pressed;
            }
            if (pressed && event.button.clicks == 2
                && (event.button.button == SDL_BUTTON_LEFT || event.button.button == SDL_BUTTON_RIGHT)) {
                SDL3WindowToScreen(event.button.x, event.button.y, &gCursorPos_LastClick_x, &gCursorPos_LastClick_y);
                gPD_mouse_position_x = gCursorPos_LastClick_x;
                gPD_mouse_position_y = gCursorPos_LastClick_y;
                gCursorPos_LastClick_Valid = true;
            }
        } else if (event.type == SDL_EVENT_TEXT_INPUT) {
            QueueText(event.text.text);
        } else if (event.type == SDL_EVENT_WINDOW_FOCUS_LOST || event.type == SDL_EVENT_WINDOW_MINIMIZED
                   || event.type == SDL_EVENT_WINDOW_HIDDEN) {
            dr_dprintf("Deactivating app");
            gWindow_inactive = true;
            gMouseLButtonDown = false;
            gMouseRButtonDown = false;
        } else if (event.type == SDL_EVENT_WINDOW_FOCUS_GAINED || event.type == SDL_EVENT_WINDOW_RESTORED
                   || event.type == SDL_EVENT_WINDOW_SHOWN) {
            if (gWindow_inactive && (SDL_GetWindowFlags(g_SDL_Window) & (SDL_WINDOW_MINIMIZED | SDL_WINDOW_HIDDEN | SDL_WINDOW_INPUT_FOCUS)) == SDL_WINDOW_INPUT_FOCUS) {
                dr_dprintf("Activating app");
                gWindow_inactive = false;
                /* As WIN32: the keys are ignored for a second after the window is activated */
                gTime_app_activated = PDGetTotalTime();
            }
        } else {
            SDL3HandleGamepadEvent(&event);
        }
    }
}

void PDReallyAllocateActionReplayBuffer(void) {
    gPDActionReplayBufferSize = 8000000;
    gPDActionReplayBuffer = SDL_malloc(gPDActionReplayBufferSize);
    if (gPDActionReplayBuffer == NULL) {
        gPDActionReplayBufferSize = 0;
    }
}

void C2_HOOK_FASTCALL PDInitialiseSystem(void) {
    gBack_screen = NULL;
    gScreen = NULL;
    SDL_HideCursor();
    KeyBegin();
    Win32InitInputDevice();
}

void PDSetFileVariables(void) {
#ifdef SDL_PLATFORM_WINDOWS
    gDir_separator = "\\";
#else
    gDir_separator = "/";
#endif
}

void PDBuildAppPath(char* pThe_path) {
    char* curdir;

    /* SDL_GetCurrentDirectory ends with a path separator */
    curdir = SDL_GetCurrentDirectory();
    if (curdir != NULL) {
        SDL_strlcpy(pThe_path, curdir, 256);
    } else {
        SDL_strlcpy(pThe_path, "./", 256);
    }
    SDL_free(curdir);
    dr_dprintf("Application path '%s'", pThe_path);
}

void PDFatalError(const char *pThe_str) {
    dr_dprintf("FATAL ERROR: %s", pThe_str);
    if (pThe_str == NULL) {
        pThe_str = "NULL str1";
    }
    gIsFatalError = 1;
    SDL_snprintf(gFatalErrorMessage, SDL_arraysize(gFatalErrorMessage), "%s\n%s", pThe_str, "");

    gExit_code = 700;
    if (gBack_screen != NULL) {
        if (gBack_screen->pixels != NULL) {
            gExit_code = 700;
            PDUnlockRealBackScreen();
        }
    }
    if (gBr_initialized) {
        DRBrEnd();
    }
    PDShutdownSystem();
}

void PDNonFatalError(const char *pThe_str) {
    dr_dprintf("*** ERROR...");
    dr_dprintf(pThe_str);
}

int PDIsWindowInactive(void) {
    return gWindow_inactive;
}

char PDConvertToASCIILessThan128(char pChar) {
    if ((unsigned char)pChar > 0x7f) {
        char c = gExtendedAsciiToNormalAscii[(unsigned char)pChar - 128];
        dr_dprintf("PDConvertToASCIILessThan128() Returning %d", c);
        return c;
    }
    dr_dprintf("PDConvertToASCIILessThan128() Returning %d", pChar);
    return pChar;
}

int PDGetKeyboardCharacter(void) {
    int key;
    SDL3ServiceMessages();
    if (gKeyboardBufferLength == 0) {
        return 0;
    }
    key = gKeyboardBuffer[0];
    if (gKeyboardBufferLength > 1) {
        SDL_memmove(&gKeyboardBuffer[0], &gKeyboardBuffer[1], gKeyboardBufferLength - 1);
    }
    gKeyboardBufferLength -= 1;
    dr_dprintf("KEY RETURNED %d", key);
    return key;
}

void PDClearKeyboardBuffer(void) {
    dr_dprintf("KEYBOARD BUFFER CLEARED");
    gKeyboardBufferLength = 0;
}

C2_NORETURN void PDShutdownSystem(void) {
    static bool been_here = false;

    gBack_screen = NULL;
    if (been_here) {
        PDCloseReplayFile();
        exit(127);
    } else {
        been_here = 1;
        dr_dprintf("PDShutdownSystem()");
        SSDXStop();
        SSDXRelease();
        CloseDirectInput();
        SDL_ShowCursor();
        if (g_SDL_Window != NULL) {
            dr_dprintf("Resizing main window...");
            SDL_SetWindowFullscreen(g_SDL_Window, false);
        }
        if (gIsFatalError) {
            dr_dprintf("Displaying fatal error...");
            SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_ERROR, "Carmageddon Fatal error", gFatalErrorMessage, g_SDL_Window);
        }
        if (g_SDL_Window != NULL) {
            dr_dprintf("Destroying window...");
            SDL_DestroyWindow(g_SDL_Window);
            g_SDL_Window = NULL;
            gHWnd = NULL;
        }
        dr_dprintf("End of PDShutdownSystem()");
        CloseDiagnostics();
        PDCloseReplayFile();
        SDL_Quit();
        exit(gExit_code);
    }
}

void PDLockRealBackScreen(void) {
    if (gBack_screen != NULL) {
        BrPixelmapDirectLock(gBack_screen, 1);
    }
}

void PDUnlockRealBackScreen(void) {
    if (gBack_screen != NULL) {
        BrPixelmapDirectUnlock(gBack_screen);
    }
}

int PDGetASCIIFromKey(int pKey) {
    if (PDKeyDown(0)) {
        return gASCII_shift_table[pKey];
    } else {
        return gASCII_table[pKey];
    }
}

int PDCheckDriveExists2(const char* pThe_path, const char* pFile_name, tU32 pMin_size) {
    char the_path[256];
    tPath_name resolved;
    SDL_PathInfo info;

    if (pFile_name != NULL) {
        PathCat(the_path, pThe_path, pFile_name);
    } else {
        strcpy(the_path, pThe_path);
    }
    if (the_path[0] && the_path[1] == ':' && the_path[2] == '\0') {
        strcat(the_path, gDir_separator);
    }
    if (!SDL_GetPathInfo(PDResolvePath(the_path, resolved, sizeof(resolved)), &info)) {
        return 0;
    }
    return info.type == SDL_PATHTYPE_FILE && info.size >= pMin_size;
}

int PDReadSourceLocation(tPath_name pPath) {
    /* No support for CD */
    return 0;
}

int PDDoWeLeadAnAustereExistance(void) {
    return 0;
}

void PDSetPaletteEntries(br_pixelmap *pPalette, int pFirst_colour, int pCount) {
    br_colour *colours = pPalette->pixels;

    BrPixelmapPaletteEntrySetMany(gScreen, pFirst_colour, pCount, colours + pFirst_colour);
}

void PDSetPalette(br_pixelmap *pixelmap) {
    BrPixelmapPaletteSet(gScreen, pixelmap);
}

int PDServiceSystem(tU32 pTime_since_last_call) {
    SDL3ServiceMessages();
    return 0;
}

void PDScreenBufferSwap(int pRendering_area_only) {
    BrPixelmapDoubleBuffer(gScreen, gBack_screen);
}

void PDInitTimer(void) {
    gTimer_start = SDL_GetTicksNS();
}

tU32 PDGetTotalTime(void) {
    tU32 now;

    if (PhysTest_Clock(&now)) {
        return now;
    }
    return (tU32)((SDL_GetTicksNS() - gTimer_start) / SDL_NS_PER_MS);
}

int PDGetMicroseconds(void) {
    tU32 now;

    if (PhysTest_Clock(&now)) {
        return (int)(now * 1000);
    }
    return (int)((SDL_GetTicksNS() - gTimer_start) / SDL_NS_PER_US);
}

int PDstricmp(const char* str1, const char* str2) {
    return SDL_strcasecmp(str1, str2);
}

void PDEnterDebugger(const char *pStr) {
    dr_dprintf("PDEnterDebugger(): %s", pStr);
    /* The game calls this on recoverable conditions (NaN checks): only break when asked to */
    if (SDL_getenv("REC2_DEBUG_BREAK") != NULL) {
        SDL_ShowCursor();
        SDL_TriggerBreakpoint();
        SDL_HideCursor();
    }
}

int PDFileUnlock(const char *pThe_path) {
#ifdef SDL_PLATFORM_WINDOWS
    DWORD dwAttributes;

    dwAttributes = GetFileAttributesA(pThe_path);
    if (dwAttributes != INVALID_FILE_ATTRIBUTES) {
        return SetFileAttributesA(pThe_path, dwAttributes & ~FILE_ATTRIBUTE_READONLY);
    }
    return 0;
#else
    struct stat s;
    tPath_name resolved;

    /* Nonzero on success, as SetFileAttributesA */
    pThe_path = PDResolvePath(pThe_path, resolved, sizeof(resolved));
    if (stat(pThe_path, &s) != 0) {
        return 0;
    }
    if (chmod(pThe_path, s.st_mode | S_IWUSR) != 0) {
        return 0;
    }
    return 1;
#endif
}

int PDEnumPath(const char* path, tEnumPathCallback pCallback, void* data) {
    int count;
    int callback_res;
    char **files;
    int i;
    tPath_name resolved;

    callback_res = 0;
    path = PDResolvePath(path, resolved, sizeof(resolved));
    files = SDL_GlobDirectory(path, "*", 0, &count);
    for (i = 0; i < count; i++) {
        tPath_name found_path;
        SDL_PathInfo info;
        size_t l = SDL_strlen(files[i]);
        if (l >= 4 && SDL_strcasecmp(files[i] + l - 4, ".lnk") == 0) {
            continue;
        }
        PathCat(found_path, path, files[i]);
        if (!SDL_GetPathInfo(found_path, &info)) {
            continue;
        }
        if (info.type != SDL_PATHTYPE_FILE) {
            continue;
        }
        callback_res = pCallback(found_path, data);
        if (callback_res != 0) {
            break;
        }
    }
    SDL_free(files);
    return callback_res;
}

int PDmkdir(const char *path) {
    tPath_name resolved;

    path = PDResolvePath(path, resolved, sizeof(resolved));
#ifdef SDL_PLATFORM_WINDOWS
    return _mkdir(path);
#else
    return mkdir(path, S_IRWXU | S_IRGRP | S_IXGRP | S_IROTH | S_IXOTH);
#endif
}

void MAMSUnlock(void **pPtr) {
    void *mem = *pPtr;
    if (mem == NULL) {
        FatalError(kFatalError_OOM_S, "NULL POINTER BEING FREED");
    }
    BrMemFree(mem);
    *pPtr = NULL;
}

void MAMSLock(void **pPtr) {
}

void C2_HOOK_FASTCALL PDForEveryFileRecurse(const char *pThe_path, tPDForEveryFileRecurse_cbfn pAction_routine) {
    char **files;
    int count;
    int i;
    tPath_name resolved;

    pThe_path = PDResolvePath(pThe_path, resolved, sizeof(resolved));

    dr_dprintf("*PDForEveryFileRecurse() - NEW DIRECTORY '%s'", pThe_path);
    files = SDL_GlobDirectory(pThe_path, "*", 0, &count);
    for (i = 0; i < count; i++) {
        SDL_PathInfo info;
        tPath_name found_path;

        PathCat(found_path, pThe_path, files[i]);
        if (!SDL_GetPathInfo(found_path, &info)) {
            continue;
        }
        if (info.type == SDL_PATHTYPE_DIRECTORY) {
            PDForEveryFileRecurse(found_path, pAction_routine);
        } else {
            dr_dprintf("PDForEveryFileRecurse() - Calling action proc with file '%s' in dir '%s'", found_path, pThe_path);
            pAction_routine(found_path);
        }
    }
    SDL_free(files);
}

void C2_HOOK_FASTCALL PDForEveryFile(const char *pThe_path, tPDForEveryFile_cbfn pAction_routine) {
    char **files;
    int count;
    int i;
    tPath_name resolved;

    pThe_path = PDResolvePath(pThe_path, resolved, sizeof(resolved));

    files = SDL_GlobDirectory(pThe_path, "*.???", 0, &count);
    for (i = 0; i < count; i++) {
        tPath_name found_path;

        PathCat(found_path, pThe_path, files[i]);
        pAction_routine(found_path);
    }
    SDL_free(files);
}

void C2_HOOK_FASTCALL PDGetCurrentDate(char *pTimeStr) {
    SDL_Time time_now = 0;
    SDL_DateTime date_time;

    SDL_GetCurrentTime(&time_now);
    SDL_TimeToDateTime(time_now, &date_time, true);

    /* FIXME: use DL_GetDateTimeLocalePreferences to get the format preference? */

    SDL_snprintf(pTimeStr, 30, "%02d-%02d-%d", date_time.day, date_time.month, date_time.year);
}

void PDGetCurrentTime(char *pTimeStr) {
    SDL_Time time_now = 0;
    SDL_DateTime date_time;

    SDL_GetCurrentTime(&time_now);
    SDL_TimeToDateTime(time_now, &date_time, true);

    /* FIXME: use DL_GetDateTimeLocalePreferences to get the format preference? */

    SDL_snprintf(pTimeStr, 30, "%02d:%02d", date_time.hour, date_time.minute);
}

int C2_HOOK_FASTCALL PDGetMouseClickPosition(int *pX_coord, int *pY_coord) {
    if (!gCursorPos_LastClick_Valid) {
        return 0;
    }
    gCursorPos_LastClick_Valid = false;
    *pX_coord = (int)gCursorPos_LastClick_x;
    *pY_coord = (int)gCursorPos_LastClick_y;
    return 1;
}

static void OnWarnCallback(char* text) {

    dr_dprintf("*******************************************************************************");
    dr_dprintf("BRender WARNING: '%s'", text);
    dr_dprintf("*******************************************************************************");
}

static void OnErrorCallback(char* text) {
    const char *msg;

    dr_dprintf("*******************************************************************************");
    dr_dprintf("BRender FAILURE: '%s'", text);
    dr_dprintf("*******************************************************************************");
    msg = "BRender error detected:";
    if (msg == NULL) {
        msg = "NULL str1";
    }
    if (text == NULL) {
        msg = "NULL str2";
    }
    gIsFatalError = 1;
    sprintf(gFatalErrorMessage, "%s\n%s", msg, text);
    gExit_code = 700;
#ifdef REC2_HW
    if (gBack_screen != NULL && gBack_screen->pixels != NULL) {
        PossibleUnlock(1);
    }
#endif
    if (gBr_initialized) {
        DRBrEnd();
    }
    PDShutdownSystem();
}

void PDInstallErrorHandlers(void) {

    gPD_error_handler.identifier = "LlantisilioBlahBlahBlahOgOgOch";
    gPD_error_handler.warning = OnWarnCallback;
    gPD_error_handler.failure = OnErrorCallback;
    BrDiagHandlerSet(&gPD_error_handler);
}

int PDInitScreenVars(int pArgc, const char **pArgv) {
    gGraf_spec_index = gDefault_spec_index;
    gGraf_data_index = gDefault_data_index;
    return 1;
}

void PDSaveOriginalPalette(void) {
}

void PDInitScreen(void) {
}

void PDAllocateScreenAndBack(void) {
    dr_dprintf("PDAllocateScreenAndBack() - START...");

    dr_dprintf("Setting up DirectSound stuff...");

    SSDXStart(gHWnd, 0, 1, SSDX_InitDirectSound);

    gNbPixelBits = 16;
    BrDevBeginVar(&gScreen, gRenderer,
        BRT_WINDOW_FULLSCREEN_B, gFullscreen,
        BRT_WINDOW_HANDLE_H, gHWnd,
        BRT_WIDTH_I32, 640,
        BRT_HEIGHT_I32, 480,
        BRT_PIXEL_BITS_I32, 16,
        BRT_PIXEL_TYPE_U8, BR_PMT_RGB_565,
        BR_NULL_TOKEN
    );
    if (gScreen == NULL) {
        BrFailure("Unable to allocate Main Front Screen");
    }
    /* glrend made its GL context current: apply -NOVSYNC */
    SDL3SetVsync(gVsync_wanted);

    if (SDL_strcmp(gScreen->identifier, "Voodoo Graphics") == 0) {
        dr_dprintf("%s: lock seldom", gScreen->identifier);
    } else {
        dr_dprintf("%s: lock often", gScreen->identifier);
        gLock_often = 1;
    }
    gShadow_workaround = 1; /* Not 100% sure this is shadow related */
    gEnable_texture_interpolation = 1;
    gEnable_texture_antialiasing = 1;
    gTexture_power_of_2 = 1;
    gUnknown_int_0074ca94 = 8;
    gUnknown_int_0074cf48 = 256;
    gAdapt_sky_model_for_cockpit = 1;
    gNo_fog = 1; /* Enables lut for horizon material */
    gRenderer_fixup_basename = "VOODOO";
    gRenderer_fixup_extension = ".TXT";
    gNo_render_indent = 1;
    gNo_2d_effects = 1; /* maybe? */
    gEnable_perspective_maps = 1;
    gNoTransients = 1;
    gDevious_2d = 1;

    gScreen->origin_x = 0;
    gScreen->origin_y = 0;
    gBack_screen = BrPixelmapMatch(gScreen, BR_PMMATCH_OFFSCREEN);
    if (gBack_screen == NULL) {
        BrFailure("Unable to allocate Back Screen");
    }

    gPixelFlags = kPixelFlags_unknown_0x4 | (gNbPixelBits == 16 ? kPixelFlags_16bbp : 0);

    gDouble_back_screen = BrPixelmapMatch(gBack_screen, BR_PMMATCH_OFFSCREEN);
    gHas_double_back_screen = 1;

    SDL_memset(gBack_screen->pixels, 0, gBack_screen->height * gBack_screen->row_bytes);

    BrPixelmapDoubleBuffer(gScreen, gBack_screen);

    dr_dprintf("PDAllocateScreenAndBack() - END.");
}

int PDGetRegisterSourceLocation(char *buffer, int *buffer_size) {
    return 0;
}

void C2_HOOK_FASTCALL PDGetMousePosition(int *pX, int *pY) {
    /* OG win32 calls GetCursorPos + ScreenToClient: does it get an updated position from the message pump? */
    *pX = (int)gPD_mouse_position_x;
    *pY = (int)gPD_mouse_position_y;
}

void PDRevertPalette(void) {
}

void PDMouseButtons(int *pLeftButtonDown, int *pRightButtonDown) {
    *pLeftButtonDown = gMouseLButtonDown;
    if (pRightButtonDown != NULL) {
        *pRightButtonDown = gMouseRButtonDown;
    }
}

void PDExtractFilename(char *pDest, const char *pPath) {
#ifdef SDL_PLATFORM_WINDOWS
    char filename[256];
    char extension[256];

    _splitpath(pPath, NULL, NULL, filename, extension);
    sprintf(pDest, "%s%s", filename, extension);
#else
    tPath_name buffer;

    SDL_strlcpy(buffer, pPath, SDL_arraysize(buffer));
    SDL_strlcpy(pDest, basename(buffer), 256);
#endif
}

void C2_HOOK_FASTCALL PDExtractDirectory(char *pDest, const char *pPath) {
#ifdef SDL_PLATFORM_WINDOWS
    char dirname [256];
    char drive[4];

    _splitpath(pPath, drive, dirname, NULL, NULL);
    sprintf(pDest, "%s%s", drive, dirname);
#else
    tPath_name buffer;

    SDL_strlcpy(buffer, pPath, SDL_arraysize(buffer));
    SDL_snprintf(pDest, 256, "%s/", dirname(buffer));
#endif
}

void PDPageInProcessMemory(void) {
}

void C2_HOOK_FASTCALL PDSwitchToHiresMode(void) {
}

void C2_HOOK_FASTCALL PDSwitchToLoresMode(void) {
}

void PDFileDelete(const char *pPath, int pIgnore_read_only) {
    tPath_name resolved;

    pPath = PDResolvePath(pPath, resolved, sizeof(resolved));

    if (pIgnore_read_only) {
#ifdef SDL_PLATFORM_WINDOWS
        DWORD flags = GetFileAttributesA(pPath);
        if (flags != INVALID_FILE_ATTRIBUTES) {
            SetFileAttributesA(pPath, flags & ~FILE_ATTRIBUTE_READONLY);
        }
#else
        struct stat s;
        if (stat(pPath, &s) == 0) {
            if (!(s.st_mode & S_IWUSR)) {
                chmod(pPath, s.st_mode | S_IWUSR);
            }
        }
#endif
    }
    SDL_RemovePath(pPath);
}

void PDCloseReplayFile(void) {
}

int PDmemicmp(const char* str1, const char* str2, size_t count) {

    size_t i;

    for (i = 0; i < count; i++) {
        int difference = SDL_tolower((unsigned char)str1[i]) - SDL_tolower((unsigned char)str2[i]);
        if (difference != 0) {
            return difference;
        }
    }
    return 0;
}
