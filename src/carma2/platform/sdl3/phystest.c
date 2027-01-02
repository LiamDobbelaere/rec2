/*
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at https://mozilla.org/MPL/2.0/.
 *
 * Copyright 2022-2026 rec2 developers
 */

/*
 * Physics test mode for comparing the game's car physics and crush with a reimplementation.
 * SDL3 build only. Nothing here runs unless -PHYSTEST is given.
 *
 * Script (one race and one car a run; any number of scenarios, run in order):
 *   race <race index>            index in RACES.TXT's list (0 = the first race)
 *   car <opponent index>         the player's car, as an index into OPPONENT.TXT's list
 *   frame_ms <ms>                frame length of the fixed clock (default 20)
 *   drones <0|1>                 1: the track's drones (planes, trains, traffic) run; 0 (default): they're off the track
 *   settle <s>                   time after the race starts before the first scenario (default 2)
 *   scenario <name>
 *     pos <x> <y> <z>            world position, car units; y is where to look for the ground from
 *     ground <0|1>               1 (default): put the car's origin on the nearest face below/above, as SetInitialPosition does
 *     lift <h>                   car units added to y after that
 *     yaw <degrees>              about +Y, as the race file's grid yaw (BrMatrix34PreRotateY)
 *     roll <degrees>             then about the car's own length (BrMatrix34PreRotateZ after the yaw); 180 is on its roof
 *     spin <x> <y> <z>           its spin, car space, radians a second (default none)
 *     speed <v>                  car units a second, forward
 *     vel <x> <y> <z>            or a world velocity, car units a second
 *     time <s>                   how long it runs
 *     keys <t> <flags>           from t seconds: a accelerate, d decelerate, l left, r right, b handbrake, - nothing
 *     seed <n>                   the scenario's random numbers (default 1)
 *     repair <0|1>               1 (default): TotallyRepairACar before placing it
 *     other <index>              an opponent's car (by its place in the race) put on the track too, nobody driving it
 *     opos, oyaw, ospeed         where, which way and how fast, as pos, yaw and speed
 *     orepair <0|1>              0: the other car as the last scenario left it, but placed again
 *     oplayer <0|1>              1: hurt and crushed as a player's car (eDriver_net_human), not an opponent's
 *     skill <0..2>               the game's difficulty (default 1), whatever the player's own options say
 *     rank <n>                   the race's place in the game's list, which how easily an opponent's hurt and bent goes
 *                                by (default: the race's own)
 *     power <t> <index>          at t seconds the player's car gets this power-up (POWERUP.TXT's order), as if picked up;
 *                                one worked by a key is used at once
 *     opower <t> <index>         the same for the other car: only what the power-up does as it's got
 *     again <s>                  every s seconds both cars go back to where they started, with the damage they have
 *     ped <name>                 a pedestrian: the race's first whose personality starts with this. The others are taken
 *                                out. It heeds nothing coming (gBlind_pedestrians), and never turns by itself
 *     ppos <x> <y> <z>           where its feet are; y is where to look for the ground from
 *     pyaw <degrees>             which way it faces, as yaw
 *     pmove <id>                 the move it plays (default 0, standing; 30 walks, 40 runs)
 *     pvel <x> <y> <z>           thrown at this speed (world) as the scenario starts, instead of standing there
 *     pspin <x> <y> <z>          and spinning like this (world, radians a second)
 *     plift <h>                  from this much higher
 *     pdead <0|1>                1: dead before it's thrown
 *     plie <0|1>                 1: killed and dropped while the race settles (give it 6 s), so a corpse lies there
 *   end
 *
 * Also <prefix>.smash.csv (what a hit broke: the smash spec, by its place in the track's list, the push that hit it, and
 * what it takes to break it) and <prefix>.objects.csv (every loose object of the track that moves, after each tick).
 *
 * Output: <prefix>.ticks.csv (state after each physics tick), <prefix>.crush.csv (each CrushAndDamageCar on
 * the player's car), <prefix>.verts.csv (body model vertices that moved, per scenario).
 */

#include "phystest.h"
#include "platform.h"

#include <SDL3/SDL.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "globvars.h"
#include "brender/brender.h"
#include "00-car.h"
#include "04-netgame.h"
#include "13-crush1.h"
#include "29-raycast.h"
#include "41-utility.h"
#include "57-drone.h"
#include "49-physics.h"
#include "53-controls.h"
#include "59-camera.h"
#include "60-phil.h"
#include "10-loading2.h"
#include "18-graphics2.h"
#include "19-font.h"
#include "72-interface.h"
#include "21-mainloop.h"
#include "30-opponent.h"
#include "61-pedestrn.h"
#include "61-pedestrn-phys.h"
#include "27-powerup.h"

extern tPhysics_object* gPHIL_list_collision_infos;
extern int gNumber_of_powerups;
extern tPowerup* gPowerup_array;

#define PT_MAX_SCENARIOS 256
#define PT_MAX_KEYS 32
#define PT_MAX_POWERS 8
#define PT_MAX_VERTS 4096

typedef struct {
    float t;
    unsigned flags;
} tPT_key;

typedef struct {
    char name[64];
    br_vector3 pos;
    int ground;
    float lift;
    float yaw;
    float roll;
    br_vector3 spin;
    float speed;
    int has_vel;
    int at_grid;
    int apo[3];
    int has_apo;
    int other;
    br_vector3 other_pos;
    float other_yaw;
    float other_speed;
    int other_player;
    int other_keep;
    br_vector3 vel;
    float time;
    int repair;
    int seed;
    char ped[32];
    br_vector3 ped_pos;
    float ped_yaw;
    int ped_move;
    int ped_thrown;
    br_vector3 ped_vel;
    br_vector3 ped_spin;
    float ped_lift;
    int ped_dead;
    int ped_lie;
    int skill;
    int rank;
    float again;
    int count_powers;
    struct {
        float t;
        int index;
        int other;
    } powers[PT_MAX_POWERS];
    int count_keys;
    tPT_key keys[PT_MAX_KEYS];
} tPT_scenario;

enum {
    kPT_acc = 1,
    kPT_dec = 2,
    kPT_left = 4,
    kPT_right = 8,
    kPT_brake = 16,
};

static int gPT_active;
static char gPT_script[512];
static char gPT_out[512] = "phystest";
static int gPT_race;
static int gPT_car;
static tU32 gPT_frame_ms = 20;
static float gPT_settle = 2.0f;
static int gPT_drones;
static tPT_scenario gPT_scenarios[PT_MAX_SCENARIOS];
static int gPT_count;

static int gPT_stepping;
static int gPT_blind;
static int gPT_clock_calls;
static int gPT_tick_count;
static int gPT_in_after_tick;
static int gPT_build_seed = 1;
static tU32 gPT_now;
static tU32 gPT_race_start;
static int gPT_current = -1;
static tU32 gPT_scenario_start;
static int gPT_frame;
static int gPT_last_tick_frame = -10;
static int gPT_pending;
static FILE* gPT_ticks;
static FILE* gPT_crush;
static FILE* gPT_verts;
static FILE* gPT_parts_file;
static FILE* gPT_log;
static FILE* gPT_probe;
static FILE* gPT_pair;
static FILE* gPT_peds;
static FILE* gPT_state;
static FILE* gPT_contacts;
static FILE* gPT_knocks;
static FILE* gPT_smash;
static FILE* gPT_objects;
static int gPT_contact_pass;
static tPedestrian* gPT_ped;
static int PT_Logging(void);
static int gPT_ped_ready;
static int gPT_ped_dropped;
static tCar_spec* gPT_other;
static int gPT_powers_given;
static int gPT_times_placed;
static br_vector3 gPT_original[PT_MAX_VERTS];
static int gPT_count_original;
static br_model* gPT_model;

int PhysTest_Active(void) {
    return gPT_active;
}

static tPT_scenario* PT_Current(void) {
    return gPT_current >= 0 && gPT_current < gPT_count ? &gPT_scenarios[gPT_current] : NULL;
}

/* From the moment the test starts the game's clock is its own: while the race loads it goes up a millisecond every 20
 * times it's asked (some of the loading waits on it), and once the race runs a frame at a time (PhysTest_Frame). So
 * two runs of a script see the same times throughout. */
int PhysTest_Clock(tU32* pNow) {
    if (gPT_active != 2) {
        return 0;
    }
    if (!gPT_stepping && ++gPT_clock_calls % 20 == 0) {
        gPT_now++;
    }
    *pNow = gPT_now;
    return 1;
}

/* Seconds of physics since the scenario's car was placed, as of the end of the tick being run or, between ticks, of
 * the last one: 0.04 after the first. */
static float PT_TickTime(void) {
    return (float)(gPT_tick_count + (gPT_in_after_tick ? 0 : gPHIL_doing_physics ? 1 : 0)) * 0.04f;
}

int PhysTest_Renders(void) {
    return gPT_active != 2 || !gPT_blind || gPT_frame < 5;
}

/* A crushed model's bounds are remade as it's drawn (JitModelUpdate), and TooFarToCrush goes by them. */
static intptr_t C2_HOOK_CDECL PT_UpdateModel(br_actor* pActor, void* pData) {
    br_model* model = pActor->model;

    (void)pData;
    if (pActor->type == BR_ACTOR_MODEL && model != NULL && (model->flags & BR_MODF_CUSTOM) && (void*)model->custom == (void*)JitModelUpdate) {
        BrModelUpdate(model, BR_MODU_VERTEX_POSITIONS);
        model->flags &= ~BR_MODF_CUSTOM;
    }
    return 0;
}

void PhysTest_UpdateModels(void) {
    if (gProgram_state.current_car.car_master_actor != NULL) {
        DRActorEnumRecurse(gProgram_state.current_car.car_master_actor, PT_UpdateModel, NULL);
    }
    if (gPT_other != NULL && gPT_other->car_master_actor != NULL) {
        DRActorEnumRecurse(gPT_other->car_master_actor, PT_UpdateModel, NULL);
    }
}

int PhysTest_CrushSeed(void) {
    tPT_scenario* s = PT_Current();

    return (s != NULL ? s->seed : 0) * 7919 + (gPT_tick_count + 1) * 40;
}

/* Added to what the game seeds its dice with from the clock, which in a race can be anything and here starts the same. */
int PhysTest_DiceSeed(void) {
    tPT_scenario* s = PT_Current();

    return gPT_active == 2 && s != NULL ? s->seed * 7919 : 0;
}

/* Which of two touching objects goes first. The game compares their addresses, and those change with every launch
 * (ASLR), so runs of two cars came out one of two ways. In the order the game loads them: the player's car, the other
 * car, everything else. */
static int PT_ObjectRank(tPhysics_object* pObject) {
    while (pObject->parent != NULL) {
        pObject = pObject->parent;
    }
    if (pObject == gProgram_state.current_car.collision_info) {
        return 0;
    }
    if (gPT_other != NULL && pObject == gPT_other->collision_info) {
        return 1;
    }
    return 2;
}

int PhysTest_ObjectBefore(tPhysics_object* pA, tPhysics_object* pB) {
    int a;
    int b;

    if (!PhysTest_Active()) {
        return pA < pB;
    }
    a = PT_ObjectRank(pA);
    b = PT_ObjectRank(pB);
    return a != b ? a < b : pA < pB;
}

static unsigned PT_ParseFlags(const char* s) {
    unsigned flags = 0;
    for (; *s; s++) {
        switch (*s) {
        case 'a': flags |= kPT_acc; break;
        case 'd': flags |= kPT_dec; break;
        case 'l': flags |= kPT_left; break;
        case 'r': flags |= kPT_right; break;
        case 'b': flags |= kPT_brake; break;
        default: break;
        }
    }
    return flags;
}

static int PT_LoadScript(const char* pPath) {
    FILE* f;
    char line[512];
    char word[64];
    char arg[256];
    tPT_scenario* s = NULL;

    f = fopen(pPath, "r");
    if (f == NULL) {
        SDL_Log("PHYSTEST: can't open %s", pPath);
        return 0;
    }
    while (fgets(line, sizeof(line), f) != NULL) {
        char* p = line;
        while (*p == ' ' || *p == '\t') {
            p++;
        }
        if (*p == '#' || *p == '\n' || *p == '\r' || *p == '\0') {
            continue;
        }
        word[0] = '\0';
        arg[0] = '\0';
        sscanf(p, "%63s %255[^\r\n]", word, arg);
        if (strcmp(word, "race") == 0) {
            gPT_race = atoi(arg);
        } else if (strcmp(word, "car") == 0) {
            gPT_car = atoi(arg);
        } else if (strcmp(word, "frame_ms") == 0) {
            gPT_frame_ms = (tU32)atoi(arg);
        } else if (strcmp(word, "drones") == 0) {
            gPT_drones = atoi(arg);
        } else if (strcmp(word, "settle") == 0) {
            gPT_settle = (float)atof(arg);
        } else if (strcmp(word, "scenario") == 0) {
            if (gPT_count >= PT_MAX_SCENARIOS) {
                break;
            }
            s = &gPT_scenarios[gPT_count++];
            memset(s, 0, sizeof(*s));
            SDL_strlcpy(s->name, arg, sizeof(s->name));
            s->ground = 1;
            s->repair = 1;
            s->time = 5.0f;
            s->seed = 1;
            s->other = -1;
            s->skill = 1;
            s->rank = -1;
        } else if (s == NULL) {
            SDL_Log("PHYSTEST: '%s' outside a scenario", word);
        } else if (strcmp(word, "pos") == 0) {
            if (strncmp(arg, "grid", 4) == 0) {
                s->at_grid = 1;
            } else {
                sscanf(arg, "%f %f %f", &s->pos.v[0], &s->pos.v[1], &s->pos.v[2]);
            }
        } else if (strcmp(word, "other") == 0) {
            s->other = atoi(arg);
        } else if (strcmp(word, "opos") == 0) {
            sscanf(arg, "%f %f %f", &s->other_pos.v[0], &s->other_pos.v[1], &s->other_pos.v[2]);
        } else if (strcmp(word, "oyaw") == 0) {
            s->other_yaw = (float)atof(arg);
        } else if (strcmp(word, "ospeed") == 0) {
            s->other_speed = (float)atof(arg);
        } else if (strcmp(word, "orepair") == 0) {
            s->other_keep = !atoi(arg);
        } else if (strcmp(word, "oplayer") == 0) {
            s->other_player = atoi(arg);
        } else if (strcmp(word, "ground") == 0) {
            s->ground = atoi(arg);
        } else if (strcmp(word, "lift") == 0) {
            s->lift = (float)atof(arg);
        } else if (strcmp(word, "yaw") == 0) {
            s->yaw = (float)atof(arg);
        } else if (strcmp(word, "roll") == 0) {
            s->roll = (float)atof(arg);
        } else if (strcmp(word, "spin") == 0) {
            sscanf(arg, "%f %f %f", &s->spin.v[0], &s->spin.v[1], &s->spin.v[2]);
        } else if (strcmp(word, "speed") == 0) {
            s->speed = (float)atof(arg);
        } else if (strcmp(word, "vel") == 0) {
            s->has_vel = 1;
            sscanf(arg, "%f %f %f", &s->vel.v[0], &s->vel.v[1], &s->vel.v[2]);
        } else if (strcmp(word, "time") == 0) {
            s->time = (float)atof(arg);
        } else if (strcmp(word, "apo") == 0) {
            s->has_apo = sscanf(arg, "%d %d %d", &s->apo[0], &s->apo[1], &s->apo[2]) == 3;
        } else if (strcmp(word, "ped") == 0) {
            SDL_strlcpy(s->ped, arg, sizeof(s->ped));
        } else if (strcmp(word, "ppos") == 0) {
            sscanf(arg, "%f %f %f", &s->ped_pos.v[0], &s->ped_pos.v[1], &s->ped_pos.v[2]);
        } else if (strcmp(word, "pyaw") == 0) {
            s->ped_yaw = (float)atof(arg);
        } else if (strcmp(word, "pmove") == 0) {
            s->ped_move = atoi(arg);
        } else if (strcmp(word, "pvel") == 0) {
            s->ped_thrown = 1;
            sscanf(arg, "%f %f %f", &s->ped_vel.v[0], &s->ped_vel.v[1], &s->ped_vel.v[2]);
        } else if (strcmp(word, "pspin") == 0) {
            sscanf(arg, "%f %f %f", &s->ped_spin.v[0], &s->ped_spin.v[1], &s->ped_spin.v[2]);
        } else if (strcmp(word, "plift") == 0) {
            s->ped_lift = (float)atof(arg);
        } else if (strcmp(word, "pdead") == 0) {
            s->ped_dead = atoi(arg);
        } else if (strcmp(word, "plie") == 0) {
            s->ped_lie = atoi(arg);
        } else if (strcmp(word, "skill") == 0) {
            s->skill = atoi(arg);
        } else if (strcmp(word, "rank") == 0) {
            s->rank = atoi(arg);
        } else if (strcmp(word, "again") == 0) {
            s->again = (float)atof(arg);
        } else if (strcmp(word, "power") == 0 || strcmp(word, "opower") == 0) {
            if (s->count_powers < PT_MAX_POWERS
                && sscanf(arg, "%f %d", &s->powers[s->count_powers].t, &s->powers[s->count_powers].index) == 2) {
                s->powers[s->count_powers].other = word[0] == 'o';
                s->count_powers++;
            }
        } else if (strcmp(word, "seed") == 0) {
            s->seed = atoi(arg);
        } else if (strcmp(word, "repair") == 0) {
            s->repair = atoi(arg);
        } else if (strcmp(word, "keys") == 0) {
            char flags[32] = "-";
            float t = 0.0f;
            sscanf(arg, "%f %31s", &t, flags);
            if (s->count_keys < PT_MAX_KEYS) {
                s->keys[s->count_keys].t = t;
                s->keys[s->count_keys].flags = PT_ParseFlags(flags);
                s->count_keys++;
            }
        } else if (strcmp(word, "end") == 0) {
            s = NULL;
        }
    }
    fclose(f);
    SDL_Log("PHYSTEST: race %d, car %d, %d scenarios", gPT_race, gPT_car, gPT_count);
    return gPT_count > 0;
}

#ifdef _WIN32
#include <windows.h>

static LONG WINAPI PT_CrashFilter(EXCEPTION_POINTERS* pInfo) {
    FILE* f;
    char path[600];
    DWORD* sp;
    HMODULE module = GetModuleHandleA(NULL);
    IMAGE_NT_HEADERS* nt = (IMAGE_NT_HEADERS*)((char*)module + ((IMAGE_DOS_HEADER*)module)->e_lfanew);
    DWORD base = (DWORD)module;
    DWORD end = base + nt->OptionalHeader.SizeOfImage;
    int i;
    int found = 0;

    /* What was logged up to here says when. */
    fflush(NULL);
    SDL_snprintf(path, sizeof(path), "%s.crash.txt", gPT_out);
    f = fopen(path, "w");
    if (f != NULL) {
        fprintf(f, "exception %08lx at %08lx (module base %08lx), address %08lx\n",
            pInfo->ExceptionRecord->ExceptionCode, (DWORD)pInfo->ExceptionRecord->ExceptionAddress, base,
            pInfo->ExceptionRecord->NumberParameters > 1 ? (DWORD)pInfo->ExceptionRecord->ExceptionInformation[1] : 0);
        sp = (DWORD*)pInfo->ContextRecord->Esp;
        for (i = 0; i < 4096 && found < 40; i++) {
            if (IsBadReadPtr(sp + i, 4)) {
                break;
            }
            if (sp[i] >= base + 0x1000 && sp[i] < end) {
                fprintf(f, "stack %08lx\n", sp[i]);
                found++;
            }
        }
        fclose(f);
    }
    return EXCEPTION_CONTINUE_SEARCH;
}
#endif

int PhysTest_ParseArgs(int* pIndex, int argc, char* argv[]) {
    int i = *pIndex;

    if (SDL_strcasecmp(argv[i], "-PHYSTEST") == 0 && i + 1 < argc) {
        SDL_strlcpy(gPT_script, argv[i + 1], sizeof(gPT_script));
        gPT_active = PT_LoadScript(gPT_script);
        /* No sound (InitSound). */
        gSound_override = 1;
#ifdef _WIN32
        SetUnhandledExceptionFilter(PT_CrashFilter);
#endif
        *pIndex = i + 1;
        return 1;
    }
    if (SDL_strcasecmp(argv[i], "-PHYSBLIND") == 0) {
        gPT_blind = 1;
        return 1;
    }
    if (SDL_strcasecmp(argv[i], "-PHYSOUT") == 0 && i + 1 < argc) {
        SDL_strlcpy(gPT_out, argv[i + 1], sizeof(gPT_out));
        *pIndex = i + 1;
        return 1;
    }
    return 0;
}

static FILE* PT_Open(const char* pSuffix) {
    char path[600];
    FILE* f;

    SDL_snprintf(path, sizeof(path), "%s.%s", gPT_out, pSuffix);
    f = fopen(path, "w");
    if (f == NULL) {
        SDL_Log("PHYSTEST: can't write %s", path);
    }
    return f;
}

int PhysTest_StartGame(void) {
    if (!gPT_active) {
        return 0;
    }
    gPT_active = 2;
    gPT_now = 100000;
    srand(gPT_build_seed);
    /* What FRONTEND_Setup loads the first time the menus open; the race's headups need it (car icons). */
    if (gFrontend_stuff_not_loaded) {
        LoadInterfaceStuff(0);
        IString_Load();
        InitPolyFonts();
        LoadMenuImages();
        FRONTEND_Setup2D();
        LoadMenuModels();
        gFrontend_stuff_not_loaded = 0;
    }
    gProgram_state.skill_level = gPT_scenarios[0].skill;
    gProgram_state.current_race_index = gPT_race;
    gProgram_state.current_car_index = gPT_car;
    gProgram_state.prog_status = eProg_game_starting;
    gPT_ticks = PT_Open("ticks.csv");
    gPT_crush = PT_Open("crush.csv");
    gPT_verts = PT_Open("verts.csv");
    gPT_parts_file = PT_Open("parts.csv");
    if (gPT_parts_file != NULL) {
        fputs("scenario,actor,verts,moved,max,mean,state,bent,car", gPT_parts_file);
        fputc(10, gPT_parts_file);
    }
    gPT_log = PT_Open("log.txt");
    gPT_probe = PT_Open("probe.csv");
    gPT_state = PT_Open("state.csv");
    if (gPT_state != NULL) {
        fputs("scenario,t,after,px,py,pz,rx,ry,rz,ux,uy,uz,fx,fy,fz,vx,vy,vz,vcx,vcy,vcz,wx,wy,wz,keys,gear,revs,target_revs,torque,acc_force,brake_force,curvature,turn_speed,oldd0,oldd1,oldd2,oldd3,traction,changed_gear,wheel_slip,bent,damage\n", gPT_state);
    }
    gPT_contacts = PT_Open("contacts.csv");
    if (gPT_contacts != NULL) {
        fputs("scenario,t,pass,car,other,px,py,pz,nx,ny,nz,push\n", gPT_contacts);
    }
    gPT_smash = PT_Open("smash.csv");
    if (gPT_smash != NULL) {
        fputs("scenario,t,spec,name,push,threshold,px,py,pz\n", gPT_smash);
    }
    gPT_objects = PT_Open("objects.csv");
    if (gPT_objects != NULL) {
        fputs("scenario,t,name,px,py,pz,vx,vy,vz,w,up,M\n", gPT_objects);
    }
    if (gPT_scenarios[0].ped[0] != '\0') {
        gPT_knocks = PT_Open("knocks.csv");
        if (gPT_knocks != NULL) {
            fputs("scenario,t,after,world,force,ny,vx,vy,vz,hp,move,frame,action,flags,severed\n", gPT_knocks);
        }
        gPT_peds = PT_Open("peds.csv");
        if (gPT_peds != NULL) {
            fputs("scenario,t,thrown,px,py,pz,vx,vy,vz,w,up,hp,move,frame,action,severed\n", gPT_peds);
        }
    }
    gPT_pair = PT_Open("pair.csv");
    if (gPT_pair != NULL) {
        /* hit: 0 the state of both after a tick, 1 a CrushAndDamageCar of either from the other (f: PHIL's force, not yet scaled) */
        fputs("scenario,t,hit,car,vx,vy,vz,px,py,pz,points,damage,wrecked,units,box,w,up,bent,split,wx,wy,wz\n", gPT_pair);
    }
    if (gPT_ticks != NULL) {
        fprintf(gPT_ticks, "scenario,t,px,py,pz,vx,vy,vz,wx,wy,wz,rx,ry,rz,ux,uy,uz,fx,fy,fz,"
                           "vcx,vcy,vcz,keys,curvature,gear,revs,acc_force,brake_force,wheels_on_ground,"
                           "oldd0,oldd1,oldd2,oldd3,"
                           "d_engine,d_trans,d_driver,d_steering,d_lf_brake,d_rf_brake,d_lr_brake,d_rr_brake,d_lf_wheel,d_rf_wheel,d_lr_wheel,d_rr_wheel,"
                           "knackered,bent,split,hanging,detached,crush_sum,crush_max,crush_moved,M,"
                           "grip0,grip1,grip2,grip3,mu0,mu1,mu2,max_force_front,max_force_rear,wheel_slip\n");
    }
    if (gPT_crush != NULL) {
        fprintf(gPT_crush, "scenario,t,other,points,px,py,pz,fx,fy,fz,cx,cy,cz,p0x,p0y,p0z,p1x,p1y,p1z,p2x,p2y,p2z,p3x,p3y,p3z,bminx,bminy,bminz,bmaxx,bmaxy,bmaxz\n");
    }
    if (gPT_verts != NULL) {
        fprintf(gPT_verts, "scenario,index,ox,oy,oz,dx,dy,dz\n");
    }
    return 1;
}

static float PT_Time(void) {
    return (float)(int)(gPT_now - gPT_scenario_start) / 1000.0f;
}

/* The model a part's crushes move (CrushModels crushes user_crush->models[0]): after a repair the actor can show
 * another copy, which then never changes. */
static br_model* PT_CrushedModel(br_actor* pActor) {
    tUser_crush_data* user_crush;

    if (pActor == NULL) {
        return NULL;
    }
    user_crush = pActor->user;
    if (pActor->type == BR_ACTOR_MODEL && user_crush != NULL && user_crush->crush_data != NULL && user_crush->models[0] != NULL) {
        return user_crush->models[0];
    }
    return pActor->model;
}

static br_model* PT_BodyModel(tCar_spec* pCar) {
    if (pCar->car_crush_spec != NULL && pCar->car_crush_spec->model_actor != NULL && PT_CrushedModel(pCar->car_crush_spec->model_actor) != NULL) {
        return PT_CrushedModel(pCar->car_crush_spec->model_actor);
    }
    return PT_CrushedModel(pCar->car_model_actor);
}

static void PT_Snapshot(tCar_spec* pCar) {
    int i;

    gPT_model = PT_BodyModel(pCar);
    gPT_count_original = 0;
    if (gPT_model == NULL || gPT_model->vertices == NULL) {
        return;
    }
    gPT_count_original = gPT_model->nvertices < PT_MAX_VERTS ? gPT_model->nvertices : PT_MAX_VERTS;
    for (i = 0; i < gPT_count_original; i++) {
        gPT_original[i] = gPT_model->vertices[i].p;
    }
}

static void PT_CrushStats(float* pSum, float* pMax, int* pMoved) {
    int i;
    br_vector3 d;
    float len;

    *pSum = 0.0f;
    *pMax = 0.0f;
    *pMoved = 0;
    if (gPT_model == NULL || gPT_model->vertices == NULL) {
        return;
    }
    for (i = 0; i < gPT_count_original && i < gPT_model->nvertices; i++) {
        BrVector3Sub(&d, &gPT_model->vertices[i].p, &gPT_original[i]);
        len = BrVector3Length(&d);
        *pSum += len;
        if (len > *pMax) {
            *pMax = len;
        }
        if (len > 0.0001f) {
            (*pMoved)++;
        }
    }
}

/* Every actor of the car's model tree with a model: its vertices as placed, to tell at the end of a scenario how far
 * each part was crushed and whether it hangs or came off. */
#define PT_MAX_PARTS 256
#define PT_MAX_PART_VERTS 131072

typedef struct {
    br_actor* actor;
    br_model* model;
    int first;
    int count;
    br_bounds bounds;
    char name[40];
    int car;
} tPT_part;

static tPT_part gPT_parts[PT_MAX_PARTS];
static int gPT_count_parts;
static br_vector3 gPT_part_verts[PT_MAX_PART_VERTS];
static int gPT_count_part_verts;

static void PT_SnapshotPart(br_actor* pActor, int pCar) {
    tPT_part* part;
    br_actor* child;
    int i;

    br_model* model = PT_CrushedModel(pActor);

    if (model != NULL && model->vertices != NULL && gPT_count_parts < PT_MAX_PARTS
        && gPT_count_part_verts + model->nvertices <= PT_MAX_PART_VERTS) {
        part = &gPT_parts[gPT_count_parts++];
        part->actor = pActor;
        part->car = pCar;
        part->model = model;
        part->first = gPT_count_part_verts;
        part->count = model->nvertices;
        part->bounds = model->bounds;
        SDL_strlcpy(part->name, pActor->identifier != NULL ? pActor->identifier : "?", sizeof(part->name));
        for (i = 0; i < part->count; i++) {
            gPT_part_verts[gPT_count_part_verts++] = model->vertices[i].p;
        }
        if (gPT_log != NULL) {
            /* Its place in its parent: the crush limits are taken in each part's own space. */
            fprintf(gPT_log, "  part %s at %.4f %.4f %.4f\n", part->name,
                pActor->t.t.mat.m[3][0], pActor->t.t.mat.m[3][1], pActor->t.t.mat.m[3][2]);
        }
    }
    for (child = pActor->children; child != NULL; child = child->next) {
        PT_SnapshotPart(child, pCar);
    }
}

/* pIndex: 0 the player's car, 1 the other. */
static void PT_SnapshotParts(tCar_spec* pCar, int pIndex) {
    if (pCar->car_model_actor != NULL) {
        PT_SnapshotPart(pCar->car_model_actor, pIndex);
    }
}

static int PT_HasParts(int pIndex) {
    int i;

    for (i = 0; i < gPT_count_parts; i++) {
        if (gPT_parts[i].car == pIndex) {
            return 1;
        }
    }
    return 0;
}

static tUser_crush_data* PT_Crushable(br_actor* pActor) {
    tUser_crush_data* user_crush = pActor->user;

    return pActor->type == BR_ACTOR_MODEL && user_crush != NULL && user_crush->crush_data != NULL && user_crush->models[0] != NULL ? user_crush : NULL;
}

static int PT_StillOnCar(tCar_spec* pCar, br_actor* pActor) {
    for (; pActor != NULL; pActor = pActor->parent) {
        if (pActor == pCar->car_model_actor || pActor == pCar->car_master_actor) {
            return 1;
        }
    }
    return 0;
}

static const char* PT_PartState(tCar_spec* pCar, br_actor* pActor) {
    tCar_crush_spec* crush = pCar->car_crush_spec;
    tUser_crush_data* user_crush;
    int i;

    if (crush == NULL) {
        return "on";
    }
    for (i = 0; i < crush->field_0x270; i++) {
        if (crush->field_0x274[i].field_0x0 == pActor) {
            return "hanging";
        }
    }
    for (i = 0; i < crush->field_0x2b0; i++) {
        if (crush->field_0x2b4[i].field_0x0 == pActor) {
            return "off";
        }
    }
    /* Gone from the car when it split: with the other half, or cut by the plane and removed (SplitCar). */
    if (crush->field_0x4b8 && !PT_StillOnCar(pCar, pActor)) {
        return "away";
    }
    /* A flap that has buckled and swings on its hinge, still on the car (BuckleTheBugger's SetFlappage). Doors
     * (kev-o-flaps) hang instead. */
    user_crush = PT_Crushable(pActor);
    if (user_crush != NULL && user_crush->crush_data->flap_data != NULL && !user_crush->crush_data->flap_data->kev_o_flap
        && user_crush->crush_data->flap_data->field_0x0) {
        return "open";
    }
    /* Knocked loose and queued to let go, a second after the last (SetBitForDetachment). */
    for (i = 0; i < gCount_crush_detach_list; i++) {
        if (gCrush_detach_list[i].actor == pActor) {
            return "loose";
        }
    }
    return "on";
}

static void PT_DumpParts(tCar_spec* pCar, int pIndex) {
    tPT_part* part;
    br_vector3 d;
    float len, sum, max;
    int i, j, moved, count;

    if (gPT_parts_file == NULL || PT_Current() == NULL) {
        return;
    }
    for (i = 0; i < gPT_count_parts; i++) {
        part = &gPT_parts[i];
        if (part->car != pIndex) {
            continue;
        }
        sum = 0.0f;
        max = 0.0f;
        moved = 0;
        count = part->model->vertices != NULL ? (part->count < part->model->nvertices ? part->count : part->model->nvertices) : 0;
        for (j = 0; j < count; j++) {
            BrVector3Sub(&d, &part->model->vertices[j].p, &gPT_part_verts[part->first + j]);
            len = BrVector3Length(&d);
            sum += len;
            if (len > max) {
                max = len;
            }
            if (len > 0.0001f) {
                moved++;
            }
        }
        fprintf(gPT_parts_file, "%s,%s,%d,%d,%.6f,%.6f,%s,%d,%d\n", PT_Current()->name, part->name, count, moved, max,
            count > 0 ? sum / count : 0.0f, PT_PartState(pCar, part->actor),
            pCar->car_crush_spec != NULL ? pCar->car_crush_spec->field_0x144 : 0, pIndex);
    }
    fflush(gPT_parts_file);
}

static void PT_DumpVerts(void) {
    int i;
    br_vector3 d;

    if (gPT_verts == NULL || gPT_model == NULL || gPT_model->vertices == NULL || PT_Current() == NULL) {
        return;
    }
    for (i = 0; i < gPT_count_original && i < gPT_model->nvertices; i++) {
        BrVector3Sub(&d, &gPT_model->vertices[i].p, &gPT_original[i]);
        if (BrVector3Length(&d) > 0.0001f) {
            fprintf(gPT_verts, "%s,%d,%.6f,%.6f,%.6f,%.6f,%.6f,%.6f\n", PT_Current()->name, i,
                gPT_original[i].v[0], gPT_original[i].v[1], gPT_original[i].v[2], d.v[0], d.v[1], d.v[2]);
        }
    }
    fflush(gPT_verts);
}

static void PT_Place(tCar_spec* pCar, tPT_scenario* pS) {
    br_actor* actor;
    br_vector3 pos;
    br_scalar above, below;
    br_model* above_model;
    br_model* below_model;
    int above_face, below_face;
    br_vector3 forward;
    int i;

    actor = pCar->car_master_actor;
    if (pS->repair) {
        TotallyRepairACar(pCar);
        /* TotallyRepairACar puts the vertices back but not the models' bounds, which a crush has shrunk (they're
         * remade as it's drawn): TooFarToCrush, going by them, would then pass over a part's crushed end, as it does
         * in the game after a repair. Each scenario is a car fresh from the start of a race. */
        for (i = 0; i < gPT_count_parts; i++) {
            if (gPT_parts[i].car == 0) {
                gPT_parts[i].model->bounds = gPT_parts[i].bounds;
            }
        }
        /* Nor the time the last part was set to let go, which the next waits a second after (SetBitForDetachment). */
        gUINT_0067be84 = 0;
    }
    if (pS->has_apo) {
        pCar->power_up_levels[0] = pS->apo[0];
        pCar->power_up_levels[1] = pS->apo[1];
        pCar->power_up_levels[2] = pS->apo[2];
    }
    SetHierarchyDoingNothingFlag(pCar->collision_info, 0);
    EnableCar(pCar);

    pos = pS->pos;
    if (pS->at_grid) {
        pos = gProgram_state.initial_position;
        pS->yaw = gProgram_state.initial_yaw;
    }
    if (pS->ground && gTrack_actor != NULL) {
        FindBestY(&pos, gTrack_actor, 10.0f, &above, &below, &above_model, &below_model, &above_face, &below_face);
        if (above != 30000.0f) {
            pos.v[1] = above;
        } else if (below != -30000.0f) {
            pos.v[1] = below;
        }
    }
    pos.v[1] += pS->lift;

    BrMatrix34Identity(&actor->t.t.mat);
    BrMatrix34PreRotateY(&actor->t.t.mat, BrDegreeToAngle(pS->yaw));
    if (pS->roll != 0.0f) {
        BrMatrix34PreRotateZ(&actor->t.t.mat, BrDegreeToAngle(pS->roll));
    }
    BrVector3Copy(&actor->t.t.translate.t, &pos);
    BrMatrix34Copy(&pCar->collision_info->transform_matrix, &actor->t.t.mat);
    BrMatrix34Copy(&pCar->old_frame_mat, &actor->t.t.mat);

    if (pS->has_vel) {
        pCar->collision_info->v = pS->vel;
    } else {
        BrVector3Set(&forward, 0.0f, 0.0f, -pS->speed);
        BrMatrix34ApplyV(&pCar->collision_info->v, &forward, &actor->t.t.mat);
    }
    BrVector3Copy(&pCar->collision_info->omega, &pS->spin);
    /* The car-space velocity and the controls' state from the last scenario would steer and change gear by it. */
    BrMatrix34TApplyV(&pCar->collision_info->velocity_car_space, &pCar->collision_info->v, &actor->t.t.mat);
    memset(&pCar->keys, 0, sizeof(pCar->keys));
    pCar->acc_force = 0.0f;
    pCar->brake_force = 0.0f;
    pCar->torque = 0.0f;
    pCar->traction_control = 1;
    pCar->just_changed_gear = 0;
    pCar->target_revs = 0.0f;
    pCar->wheel_slip = 0;
    BrVector3Negate(&pCar->direction, (br_vector3*)pCar->collision_info->transform_matrix.m[2]);
    AlignChildren(pCar->collision_info);
    PositionChildren(pCar->collision_info);
    pCar->curvature = 0.0f;
    pCar->turn_speed = 0.0f;
    for (i = 0; i < 4; i++) {
        pCar->oldd[i] = pCar->ride_height;
    }
    pCar->revs = 0.0f;
    pCar->gear = 0;
    pCar->collision_info->auto_special_volume = NULL;
    /* As SetInitialPosition: look the ground up where the car is now. Without it the first tick went by the faces round
     * where it was, and the car fell for that tick. */
    pCar->collision_info->box_face_ref = gFace_num__car - 2;
    InitialiseExternalCamera();
    PositionExternalCamera(pCar, 100);
    /* The car as it was before any crash, once: TotallyRepairACar puts the vertices back a frame or two later, so a
     * snapshot taken here after a crash would hold the last scenario's crush. */
    if (gPT_count_original == 0) {
        PT_Snapshot(pCar);
    }
    if (!PT_HasParts(0)) {
        PT_SnapshotParts(pCar, 0);
    }
    if (gPT_log != NULL && gPT_times_placed <= 1) {
        fprintf(gPT_log, "scenario %s: car %s at %.4f %.4f %.4f yaw %.2f, v %.4f %.4f %.4f, M %.4f, %d body vertices, race %d (%s)\n",
            pS->name, pCar->name, pos.v[0], pos.v[1], pos.v[2], pS->yaw,
            pCar->collision_info->v.v[0], pCar->collision_info->v.v[1], pCar->collision_info->v.v[2],
            pCar->collision_info->M, gPT_count_original, gProgram_state.current_race_index, gProgram_state.track_file_name);
        fprintf(gPT_log, "  mechanics: cmpos %.5f %.5f %.5f, cm world scale %.5f %.5f %.5f, I %.6f %.6f %.6f, wpos0 %.5f %.5f %.5f, wpos2 %.5f %.5f %.5f, ride %.5f, susp %.5f %.5f, sk %.4f %.4f, sb %.4f %.4f, mu %.5f %.5f %.5f\n",
            pCar->collision_info->cmpos.v[0], pCar->collision_info->cmpos.v[1], pCar->collision_info->cmpos.v[2],
            pCar->centre_of_mass_world_scale.v[0], pCar->centre_of_mass_world_scale.v[1], pCar->centre_of_mass_world_scale.v[2],
            pCar->collision_info->I.v[0], pCar->collision_info->I.v[1], pCar->collision_info->I.v[2],
            pCar->wpos[0].v[0], pCar->wpos[0].v[1], pCar->wpos[0].v[2], pCar->wpos[2].v[0], pCar->wpos[2].v[1], pCar->wpos[2].v[2],
            pCar->ride_height, pCar->susp_height[0], pCar->susp_height[1], pCar->sk[0], pCar->sk[1], pCar->sb[0], pCar->sb[1],
            pCar->mu.v[0], pCar->mu.v[1], pCar->mu.v[2]);
        fprintf(gPT_log, "  apo %d %d %d, skill %d, softness %.4f\n", pCar->power_up_levels[0], pCar->power_up_levels[1],
            pCar->power_up_levels[2], gProgram_state.skill_level, pCar->softness_factor);
        fprintf(gPT_log, "  rules: skill %d, race %d of %d, softness %.4f, car to car %.4f\n", gProgram_state.skill_level, gCurrent_race.index, gNumber_of_races,
            gCar_softness.initial[gProgram_state.skill_level], gCar_car_damage_multiplier.initial[gProgram_state.skill_level]);
        fflush(gPT_log);
    }
}

static int PT_DamagePoints(tCar_spec* pCar) {
    int i;
    int sum = 0;

    for (i = 0; i < 12; i++) {
        sum += pCar->damage_units[i].damage_level;
    }
    return sum;
}

static void PT_PairRow(int pHit, tCar_spec* pCar, const br_vector3* pV, const br_vector3* pP, int pPoints, float pT) {
    const br_bounds3* bb = &pCar->collision_info->bb1;
    int i;

    fprintf(gPT_pair, "%s,%.3f,%d,%d,%.5f,%.5f,%.5f,%.5f,%.5f,%.5f,%d,%d,%d,", PT_Current()->name, pT, pHit, pCar == gPT_other,
        pV->v[0], pV->v[1], pV->v[2], pP->v[0], pP->v[1], pP->v[2], pPoints, PT_DamagePoints(pCar), pCar->knackered);
    for (i = 0; i < 12; i++) {
        fprintf(gPT_pair, "%s%d", i == 0 ? "" : " ", pCar->damage_units[i].damage_level);
    }
    fprintf(gPT_pair, ",%.4f %.4f %.4f %.4f %.4f %.4f,%.5f,%.5f,%d,%d,%.5f,%.5f,%.5f\n", bb->min.v[0], bb->min.v[1], bb->min.v[2], bb->max.v[0], bb->max.v[1], bb->max.v[2],
        BrVector3Length(&pCar->collision_info->omega), pCar->collision_info->transform_matrix.m[1][1],
        pCar->car_crush_spec != NULL ? pCar->car_crush_spec->field_0x144 : 0, pCar->car_crush_spec != NULL ? pCar->car_crush_spec->field_0x4b8 : 0,
        pCar->collision_info->omega.v[0], pCar->collision_info->omega.v[1], pCar->collision_info->omega.v[2]);
}

/* The AI turns a car's physics off when it's out of the way (TurnOpponentPhysicsOff), which it may have done while the
 * race settled: the car would stand there with a speed and be driven through. Kept on while a scenario uses it. */
static void PT_KeepOtherOn(int pIndex) {
    tOpponent_spec* spec = &gProgram_state.AI_vehicles.opponents[pIndex];

    spec->cheating = 0;
    if (!spec->physics_me) {
        spec->physics_me = 1;
        SetHierarchyDoingNothingFlag(spec->car_spec->collision_info, 0);
        ForceRebuildActiveCarList();
    }
}

/* The other car: back on the track as EnableCar has it (it was taken off it as the race began), repaired and placed. */
static void PT_PlaceOther(tPT_scenario* pS) {
    tCar_spec* car;
    tPhysics_object* o;
    br_actor* actor;
    br_vector3 pos;
    br_vector3 forward;
    br_scalar above, below;
    br_model* above_model;
    br_model* below_model;
    int above_face, below_face;
    int i;

    if (gPT_other != NULL) {
        gPT_other->driver = eDriver_oppo;
        DisableCar(gPT_other);
        gPT_other = NULL;
    }
    if (pS->other < 0 || pS->other >= GetCarCount(eVehicle_opponent)) {
        return;
    }
    car = GetCarSpec(eVehicle_opponent, pS->other);
    o = car->collision_info;
    actor = car->car_master_actor;
    EnableCar(car);
    PT_KeepOtherOn(pS->other);
    if (!pS->other_keep) {
        TotallyRepairACar(car);
        car->knackered = 0;
    }
    car->driver = pS->other_player ? eDriver_net_human : eDriver_oppo;
    SetHierarchyDoingNothingFlag(o, 0);
    pos = pS->other_pos;
    FindBestY(&pos, gTrack_actor, 10.0f, &above, &below, &above_model, &below_model, &above_face, &below_face);
    if (above != 30000.0f) {
        pos.v[1] = above;
    } else if (below != -30000.0f) {
        pos.v[1] = below;
    }
    BrMatrix34Identity(&actor->t.t.mat);
    BrMatrix34PreRotateY(&actor->t.t.mat, BrDegreeToAngle(pS->other_yaw));
    BrVector3Copy(&actor->t.t.translate.t, &pos);
    BrMatrix34Copy(&o->transform_matrix, &actor->t.t.mat);
    BrMatrix34Copy(&car->old_frame_mat, &actor->t.t.mat);
    BrVector3Copy(&car->pos, &pos);
    BrVector3Set(&forward, 0.0f, 0.0f, -pS->other_speed);
    BrMatrix34ApplyV(&o->v, &forward, &actor->t.t.mat);
    BrVector3Set(&o->omega, 0.0f, 0.0f, 0.0f);
    BrVector3Copy(&o->velocity_car_space, &forward);
    memset(&car->keys, 0, sizeof(car->keys));
    car->acc_force = 0.0f;
    car->brake_force = 0.0f;
    car->torque = 0.0f;
    car->curvature = 0.0f;
    car->turn_speed = 0.0f;
    car->revs = 0.0f;
    car->gear = 0;
    BrVector3Negate(&car->direction, (br_vector3*)o->transform_matrix.m[2]);
    AlignChildren(o);
    PositionChildren(o);
    for (i = 0; i < 4; i++) {
        car->oldd[i] = car->ride_height;
    }
    o->box_face_ref = gFace_num__car - 2;
    gPT_other = car;
    if (!PT_HasParts(1)) {
        PT_SnapshotParts(car, 1);
    }
    if (gPT_log != NULL && gPT_times_placed <= 1) {
        fprintf(gPT_log, "  other: car %s at %.4f %.4f %.4f yaw %.2f, speed %.4f, M %.4f, softness %.4f, driver %d\n", car->name,
            pos.v[0], pos.v[1], pos.v[2], pS->other_yaw, pS->other_speed, o->M, car->softness_factor, car->driver);
        fflush(gPT_log);
    }
}

static tPhysics_object* PT_PedObject(void) {
    return gPT_ped->character->personality->form->simple_physicing[(tS8)gPT_ped->character->field_0x5].collision_info;
}

/* Finds the scenario's ped, and takes every other out of the race for good. */
static void PT_FindPed(tPT_scenario* pS) {
    size_t len = strlen(pS->ped);
    int i;

    for (i = 0; i < gPed_count; i++) {
        tPedestrian* ped = &gPedestrian_array[i];
        if (gPT_log != NULL && SDL_getenv("PHYSTEST_PEDS") != NULL) {
            tPhysics_object* o = ped->character->personality->form->simple_physicing[0].collision_info;
            fprintf(gPT_log, "ped %d: %s form %s M %.4f box %.3f %.3f %.3f\n", i, ped->character->personality->name, ped->character->personality->form->name, ped->character->personality->M,
                o->bb1.max.v[0] - o->bb1.min.v[0], o->bb1.max.v[1] - o->bb1.min.v[1], o->bb1.max.v[2] - o->bb1.min.v[2]);
        }
        if (gPT_ped == NULL && SDL_strncasecmp(ped->character->personality->name, pS->ped, len) == 0) {
            gPT_ped = ped;
        } else {
            ped->flags |= 0x80;
        }
    }
    if (gPT_ped == NULL && gPT_log != NULL) {
        fprintf(gPT_log, "no ped called %s in this race\n", pS->ped);
    }
}

static void PT_PedStand(tPT_scenario* pS) {
    tU32 now = GetTotalTime();
    br_vector3 pos = pS->ped_pos;
    br_vector3 face_pos;
    br_vector3 dir;
    br_scalar above, below;
    br_model* above_model;
    br_model* below_model;
    int above_face, below_face;
    int on_face, face_changed;

    FindBestY(&pos, gTrack_actor, 10.0f, &above, &below, &above_model, &below_model, &above_face, &below_face);
    if (above != 30000.0f) {
        pos.v[1] = above;
    } else if (below != -30000.0f) {
        pos.v[1] = below;
    }
    BrVector3Copy(&gPT_ped->pos, &pos);
    SetCharacterPosition(gPT_ped->character, &pos, 1);
    if (gPT_ped->field_0x0c == NULL) {
        return;
    }
    BrVector3Copy(&gPT_ped->pos, (br_vector3*)GetCharacterMatrixPtr(gPT_ped->character)->m[3]);
    RecacheAndSetFace(gPT_ped, &on_face, &face_changed, &face_pos, 1, now);
    SetPedMove(gPT_ped, pS->ped_move, -1, 0, 0, now, pS->ped_move == 30 ? ePed_action_walking : pS->ped_move == 0 ? ePed_action_walking : ePed_action_running);
    SetCharacterPosition(gPT_ped->character, &pos, 1);
    BrVector3Set(&dir, -SDL_sinf(pS->ped_yaw * 0.017453293f), 0.0f, -SDL_cosf(pS->ped_yaw * 0.017453293f));
    SetPedXZDirection(gPT_ped, &dir, 0.0f, now);
    gPT_ped->field_0x0c->next_turn_time = 0;
}

static void PT_PedThrow(tPT_scenario* pS, const br_vector3* pV, const br_vector3* pSpin, float pLift) {
    tPhysics_object* o;
    br_matrix34* mat = GetCharacterMatrixPtr(gPT_ped->character);

    if (pS->ped_dead || pS->ped_lie) {
        gPT_ped->hit_points = 0;
        SetPedMove(gPT_ped, 94, -1, 0, 0, GetTotalTime(), ePed_action_dead);
    } else {
        SetPedMove(gPT_ped, 91, -1, 0, 1, GetTotalTime(), ePed_action_impacting);
    }
    mat->m[3][1] += pLift;
    o = PT_PedObject();
    BrMatrix34Copy(&o->transform_matrix, mat);
    SetThisPedPhysicing(gPT_ped);
    BrVector3Copy(&o->v, pV);
    BrMatrix34TApplyV(&o->omega, pSpin, mat);
    o->disable_move_rotate = 0;
}

/* Every frame of a run with a ped in it. */
static void PT_PedFrame(tPT_scenario* pS) {
    gPed_overall_movement_disabled = 0;
    gBlind_pedestrians = 1;
    gPed_nearness = 1;
    /* The camera follows the car: a ped thrown far from it would vanish in the air (PedFallingForever). */
    gPed_process_distance = 1000.0f;
    gPed_process_distance_inner = 1000.0f;
    if (gPT_ped == NULL) {
        return;
    }
    if (gPT_ped->field_0x0c != NULL) {
        gPT_ped->field_0x0c->next_turn_time = 0;
    }
    if (gPT_current >= 0) {
        return;
    }
    /* While the race settles it's kept where it'll be; or it's killed and left to come to rest. */
    if (!pS->ped_lie) {
        PT_PedStand(pS);
    } else if (!(gPT_ped->flags & 0x40)) {
        PT_PedStand(pS);
    } else if (!gPT_ped_dropped && gPT_frame > 25) {
        br_vector3 v;
        br_vector3 spin;
        BrVector3Set(&v, 0.0f, 0.0f, 0.0f);
        BrVector3Set(&spin, 3.0f, 0.0f, 0.0f);
        gPT_ped_dropped = 1;
        PT_PedThrow(pS, &v, &spin, 0.05f);
    }
}

static void PT_PlacePed(tPT_scenario* pS) {
    br_matrix34* m;

    if (gPT_ped == NULL) {
        return;
    }
    if (!pS->ped_lie) {
        PT_PedStand(pS);
        if (pS->ped_thrown) {
            PT_PedThrow(pS, &pS->ped_vel, &pS->ped_spin, pS->ped_lift);
        }
    }
    if (gPT_log != NULL) {
        m = GetCharacterMatrixPtr(gPT_ped->character);
        fprintf(gPT_log, "  ped: %s feet %.5f %.5f %.5f yaw %.2f, move %d frame %d, hp %d, M %.5f, thrown %d, root %.5f %.5f %.5f axes %.5f %.5f %.5f %.5f %.5f %.5f %.5f %.5f %.5f, severed %d\n",
            gPT_ped->character->personality->name, pS->ped_pos.v[0], pS->ped_pos.v[1], pS->ped_pos.v[2], pS->ped_yaw,
            gPT_ped->character->personality->form->moves[gPT_ped->character->field_0x7].id, gPT_ped->character->field_0x1c, gPT_ped->hit_points,
            PT_PedObject()->M, !!(gPT_ped->character->field_0x14 & 0x4),
            m->m[3][0], m->m[3][1], m->m[3][2], m->m[0][0], m->m[0][1], m->m[0][2], m->m[1][0], m->m[1][1], m->m[1][2], m->m[2][0], m->m[2][1], m->m[2][2],
            gPT_ped->character->field_0xc);
        fflush(gPT_log);
    }
}

static void PT_PedRow(void) {
    br_matrix34* m = GetCharacterMatrixPtr(gPT_ped->character);
    tPhysics_object* o = PT_PedObject();
    int thrown = !!(gPT_ped->character->field_0x14 & 0x4);
    br_vector3* v = thrown ? &o->v : &gPT_ped->character->field_0xd8;
    int severed = 0;
    int i;

    for (i = 0; i < 32; i++) {
        severed += (gPT_ped->character->field_0xc >> i) & 1;
    }
    fprintf(gPT_peds, "%s,%.3f,%d,%.5f,%.5f,%.5f,%.5f,%.5f,%.5f,%.5f,%.5f,%d,%d,%d,%d,%d\n", PT_Current()->name, PT_TickTime(), thrown,
        m->m[3][0], m->m[3][1], m->m[3][2], v->v[0], v->v[1], v->v[2], thrown ? BrVector3Length(&o->omega) : 0.0f,
        gPT_ped->character->field_0x8c.m[1][1], gPT_ped->hit_points,
        gPT_ped->character->personality->form->moves[gPT_ped->character->field_0x7].id, gPT_ped->character->field_0x1c, gPT_ped->action, severed);
}

static void PT_Finish(void) {
    if (gPT_peds != NULL) {
        fclose(gPT_peds);
    }
    if (gPT_pair != NULL) {
        fclose(gPT_pair);
    }
    if (gPT_ticks != NULL) {
        fclose(gPT_ticks);
    }
    if (gPT_crush != NULL) {
        fclose(gPT_crush);
    }
    if (gPT_verts != NULL) {
        fclose(gPT_verts);
    }
    if (gPT_log != NULL) {
        fclose(gPT_log);
    }
    if (gPT_parts_file != NULL) {
        fclose(gPT_parts_file);
    }
    if (gPT_state != NULL) {
        fclose(gPT_state);
    }
    if (gPT_contacts != NULL) {
        fclose(gPT_contacts);
    }
    if (gPT_knocks != NULL) {
        fclose(gPT_knocks);
    }
    if (gPT_probe != NULL) {
        fclose(gPT_probe);
    }
    SDL_Log("PHYSTEST: done");
    SDL_Quit();
    exit(0);
}

/* PHYSTEST_POWERS set: what POWERUP.TXT has, in the log. */
static void PT_DumpPowers(void) {
    int i, j;

    if (gPT_log == NULL || SDL_getenv("PHYSTEST_POWERS") == NULL) {
        return;
    }
    for (i = 0; i < gNumber_of_powerups; i++) {
        tPowerup* p = &gPowerup_array[i];
        fprintf(gPT_log, "power %d type %d for %d uses %d net %02x '%s'", i, p->type, p->duration, p->initial_value, p->net_type, p->message);
        for (j = 0; j < p->number_of_float_params; j++) {
            fprintf(gPT_log, " %g", p->float_params[j]);
        }
        for (j = 0; j < p->number_of_integer_params; j++) {
            fprintf(gPT_log, " i%d", p->integer_params[j]);
        }
        fputc(10, gPT_log);
    }
    fflush(gPT_log);
}

static void PT_GivePowers(tCar_spec* pCar, tPT_scenario* pS) {
    int i;

    for (i = 0; i < pS->count_powers; i++) {
        int index = pS->powers[i].index;
        int got;
        br_vector3 spin[2];
        if ((gPT_powers_given & (1 << i)) || PT_Time() + 0.0005f < pS->powers[i].t || index < 0 || index >= gNumber_of_powerups) {
            continue;
        }
        gPT_powers_given |= 1 << i;
        spin[0] = pCar->collision_info->omega;
        spin[1] = gPT_other != NULL ? gPT_other->collision_info->omega : spin[0];
        if (!pS->powers[i].other) {
            got = GotPowerupX(pCar, index, 0, 0, 0);
        } else if (gPT_other != NULL && gPowerup_array[index].got_proc != NULL) {
            gPowerup_array[index].car = gPT_other;
            got = gPowerup_array[index].got_proc(&gPowerup_array[index], gPT_other);
        } else {
            got = -1;
        }
        if (gPT_log != NULL) {
            fprintf(gPT_log, "  power %d for the %s at %.3f: got %d (%s)\n", index, pS->powers[i].other ? "other" : "player", PT_Time(), got, gPowerup_array[index].message);
            /* What it drew: the mount is given the same. */
            fprintf(gPT_log, "  spun at %.3f: player %.6f %.6f %.6f", PT_Time(), pCar->collision_info->omega.v[0] - spin[0].v[0],
                pCar->collision_info->omega.v[1] - spin[0].v[1], pCar->collision_info->omega.v[2] - spin[0].v[2]);
            if (gPT_other != NULL) {
                fprintf(gPT_log, " other %.6f %.6f %.6f", gPT_other->collision_info->omega.v[0] - spin[1].v[0],
                    gPT_other->collision_info->omega.v[1] - spin[1].v[1], gPT_other->collision_info->omega.v[2] - spin[1].v[2]);
            }
            fputc(10, gPT_log);
            fflush(gPT_log);
        }
    }
}

void PhysTest_Frame(void) {
    tCar_spec* car = &gProgram_state.current_car;
    tPT_scenario* s;

    if (gPT_active != 2) {
        return;
    }
    if (!gPT_stepping) {
        /* The race's clock from a round number, every timer the main loop took before now with it, and the frame
         * smoothing (UpdateFramePeriod, from 2 s in) already settled on our frame length. */
        gPT_now = (gPT_now / 200000 + 1) * 200000;
        gPT_stepping = 1;
        gPT_race_start = gPT_now;
        gRace_start = gPT_now;
        gLast_tick_count = gPT_now;
        gActual_last_tick_count = gPT_now;
        gFrame_period = gPT_frame_ms;
        gAverage_frame_period = 10 * gPT_frame_ms;
        gPHIL_last_physics_tick = 0;
        if (gPT_settle < 2.5f) {
            gPT_settle = 2.5f;
        }
    }
    gPT_now += gPT_frame_ms;
    gPT_frame++;
    if (gPT_log != NULL && SDL_getenv("PHYSTEST_DEBUG") != NULL) {
        fprintf(gPT_log, "frame now %u last_tick %u race_start %u period %u phil %u disabled %d\n", gPT_now, gLast_tick_count, gRace_start, gFrame_period, gPHIL_last_physics_tick, gFreeze_mechanics);
    }
    gFreeze_timer = 1;
    gCountdown = 0;
    gStop_opponents_moving = 1;
    gPed_overall_movement_disabled = 1;
    /* A wrecked player's race is over 10 s later (KnackerThisCar), and the next would start in the middle of the run.
     * It stays finished, only never done with. */
    if (gRace_finished != 0 && gRace_finished < 5000) {
        gRace_finished = 5000;
    }
    if (gPT_scenarios[0].ped[0] != '\0') {
        tPT_scenario* first = &gPT_scenarios[gPT_current < 0 ? 0 : gPT_current];
        if (gPT_frame == 1) {
            /* The car goes where it'll start from, since the camera follows it and peds far from the camera don't run. */
            tPT_scenario still = *first;
            still.has_vel = 0;
            still.speed = 0.0f;
            BrVector3Set(&still.spin, 0.0f, 0.0f, 0.0f);
            PT_FindPed(first);
            PT_Place(car, &still);
        }
        PT_PedFrame(first);
    } else if (gPT_frame == 1 && SDL_getenv("PHYSTEST_TRACKPEDS") == NULL) {
        /* Nor do the track's own peds wander into the cars: they did, in 20 of the score's cases (tools/physscore). */
        int i;
        for (i = 0; i < gPed_count; i++) {
            gPedestrian_array[i].flags |= 0x80;
        }
    }

    /* airport1's 747 taxis past where its cars crash, and hits them. */
    if (!gPT_drones && gDrones_unmodified) {
        int i;
        for (i = 0; i < gCount_drones; i++) {
            StopProcessingThisDrone(&gDrone_specs[i], 1);
        }
        gDrones_unmodified = 0;
    }

    if (gPT_current < 0) {
        /* The opponents and cops go off the track, as a network game takes out a car (DisableCar). */
        {
            int category;
            int i;
            for (category = eVehicle_opponent; category <= eVehicle_rozzer; category++) {
                for (i = 0; i < GetCarCount(category); i++) {
                    tCar_spec* other = GetCarSpec(category, i);
                    if (other != NULL && other != car && !other->disabled) {
                        DisableCar(other);
                    }
                }
            }
        }
        if ((float)(int)(gPT_now - gPT_race_start) / 1000.0f < gPT_settle) {
            return;
        }
        gPT_current = 0;
        gPT_pending = 1;
    }
    s = PT_Current();
    if (!gPT_pending && gPT_other != NULL) {
        PT_KeepOtherOn(s->other);
    }
    if (!gPT_pending && PT_Time() >= s->time) {
        PT_DumpVerts();
        PT_DumpParts(car, 0);
        if (gPT_other != NULL) {
            PT_DumpParts(gPT_other, 1);
        }
        gPT_current++;
        if (PT_Current() == NULL) {
            PT_Finish();
            return;
        }
        gPT_pending = 1;
    }
    /* Place the car on a frame with no physics tick, right after one that had a tick: as in the mount (50 Hz
     * fixed updates, a 40 ms tick every other one), the keys steer twice before the first tick. */
    if (gPT_pending && gPT_last_tick_frame == gPT_frame - 1) {
        gPT_pending = 0;
        gPT_scenario_start = gPT_now;
        gPT_tick_count = 0;
        gPT_powers_given = 0;
        gPT_times_placed = 1;
        srand(PT_Current()->seed * 7919);
        gProgram_state.skill_level = PT_Current()->skill;
        if (PT_Current()->rank >= 0) {
            gCurrent_race.index = PT_Current()->rank;
        }
        PT_Place(car, PT_Current());
        PT_PlaceOther(PT_Current());
        PT_PlacePed(PT_Current());
        PT_DumpPowers();
    } else if (!gPT_pending && s->again > 0.0f && gPT_last_tick_frame == gPT_frame - 1 && PT_Time() + 0.0005f >= s->again * gPT_times_placed) {
        /* The same hit once more, on what the last ones left. */
        tPT_scenario more = *s;
        more.repair = 0;
        more.has_apo = 0;
        more.other_keep = 1;
        gPT_times_placed++;
        PT_Place(car, &more);
        PT_PlaceOther(&more);
    }
    if (!gPT_pending) {
        PT_GivePowers(car, PT_Current());
    }
}

void PhysTest_OverrideKeys(tCar_spec* pCar) {
    tPT_scenario* s = PT_Current();
    unsigned flags = 0;
    float t;
    int i;

    if (gPT_active != 2 || s == NULL || pCar != &gProgram_state.current_car) {
        return;
    }
    t = PT_Time();
    for (i = 0; i < s->count_keys; i++) {
        if (t + 0.0005f >= s->keys[i].t) {
            flags = s->keys[i].flags;
        }
    }
    memset(&pCar->keys, 0, sizeof(pCar->keys));
    pCar->keys.acc = !!(flags & kPT_acc);
    pCar->keys.dec = !!(flags & kPT_dec);
    pCar->keys.left = !!(flags & kPT_left);
    pCar->keys.right = !!(flags & kPT_right);
    if ((flags & kPT_brake) && gInstant_handbrake) {
        /* PollCarControls, which this stands in for, stops the car itself. */
        BrakeInstantly();
    } else {
        pCar->keys.brake = !!(flags & kPT_brake);
    }
    pCar->joystick.left = -1;
    pCar->joystick.right = -1;
    pCar->joystick.acc = -1;
    pCar->joystick.dec = -1;
}

/* PHYSTEST_DRONES=<file>: how near each drone (a plane taxiing about airport1, say) comes to the cars and the ped, and
 * any the physics is colliding with. */
static void PT_DroneRow(void) {
    static FILE* out;
    const char* path = SDL_getenv("PHYSTEST_DRONES");
    int i;

    if (path == NULL) {
        return;
    }
    if (out == NULL) {
        out = fopen(path, "a");
        if (out == NULL) {
            return;
        }
    }
    for (i = 0; i < gCount_drones; i++) {
        tDrone_spec* d = &gDrone_specs[i];
        br_vector3 v;
        float near_car;
        float near_other = 999.0f;
        float near_ped = 999.0f;
        BrVector3Sub(&v, &d->actor->t.t.translate.t, (br_vector3*)gProgram_state.current_car.collision_info->transform_matrix.m[3]);
        near_car = BrVector3Length(&v);
        if (gPT_other != NULL) {
            BrVector3Sub(&v, &d->actor->t.t.translate.t, (br_vector3*)gPT_other->collision_info->transform_matrix.m[3]);
            near_other = BrVector3Length(&v);
        }
        if (gPT_ped != NULL) {
            BrVector3Sub(&v, &d->actor->t.t.translate.t, (br_vector3*)GetCharacterMatrixPtr(gPT_ped->character)->m[3]);
            near_ped = BrVector3Length(&v);
        }
        fprintf(out, "%s,%.3f,%d,%d,%d,%d,%.3f,%.3f,%.3f,%.2f,%.2f,%.2f\n", PT_Current()->name, PT_TickTime(), i, d->form->type, d->current_state, d->field_0x44,
            near_car, near_other, near_ped, d->actor->t.t.translate.t.v[0], d->actor->t.t.translate.t.v[1], d->actor->t.t.translate.t.v[2]);
    }
}

/* A push on a face that can be smashed: what it came to (-1: it held). */
void PhysTest_Smash(tPhysics_object* pObject, tFace_ref* pFace, float pPush, br_vector3* pPosition, float pResult) {
    const char* name = NULL;
    int spec = -1;

    if (!PT_Logging() || gPT_smash == NULL || pObject != gProgram_state.current_car.collision_info) {
        return;
    }
    if (pFace->material != NULL && pFace->material->identifier != NULL && strlen(pFace->material->identifier) == 11 && pFace->material->identifier[5] == '|') {
        name = pFace->material->identifier;
    } else if (pFace->a != NULL && pFace->a->identifier != NULL && strlen(pFace->a->identifier) == 11 && pFace->a->identifier[5] == '|') {
        name = pFace->a->identifier;
    }
    if (name != NULL) {
        spec = (tU8)name[6] - 1;
    }
    fprintf(gPT_smash, "%s,%.3f,%d,%.5s,%.6f,%.5f,%.5f,%.5f,%.5f\n", PT_Current()->name, PT_TickTime(), spec, name != NULL ? name : "-", pPush, pResult,
        pPosition->v[0], pPosition->v[1], pPosition->v[2]);
}

static void PT_ObjectRows(void) {
    tPhysics_object* o;

    if (gPT_objects == NULL) {
        return;
    }
    for (o = gPHIL_list_collision_infos; o != NULL; o = o->next) {
        if (o->actor == NULL || o->actor->identifier == NULL || o->actor->identifier[0] != '&' || o->actor->identifier[1] < '0' || o->actor->identifier[1] > '9') {
            continue;
        }
        fprintf(gPT_objects, "%s,%.3f,%s,%.5f,%.5f,%.5f,%.5f,%.5f,%.5f,%.5f,%.5f,%.4f\n", PT_Current()->name, PT_TickTime(), o->actor->identifier,
            o->transform_matrix.m[3][0], o->transform_matrix.m[3][1], o->transform_matrix.m[3][2], o->v.v[0], o->v.v[1], o->v.v[2],
            BrVector3Length(&o->omega), o->transform_matrix.m[1][1], o->M);
    }
}

void PhysTest_AfterPhysicsTick(tU32 pTick_time) {
    tCar_spec* car = &gProgram_state.current_car;
    tPhysics_object* o;
    br_matrix34* m;
    tPT_scenario* s = PT_Current();
    float sum, max;
    int moved;
    unsigned keys;
    int i;

    (void)pTick_time;
    gPT_last_tick_frame = gPT_frame;
    if (gPT_active != 2 || gPT_pending || s == NULL || gPT_ticks == NULL || car->collision_info == NULL) {
        return;
    }
    gPT_tick_count++;
    PT_DroneRow();
    PT_ObjectRows();
    gPT_in_after_tick = 1;
    o = car->collision_info;
    m = &o->transform_matrix;
    PT_CrushStats(&sum, &max, &moved);
    keys = (car->keys.acc ? kPT_acc : 0) | (car->keys.dec ? kPT_dec : 0) | (car->keys.left ? kPT_left : 0)
        | (car->keys.right ? kPT_right : 0) | (car->keys.brake ? kPT_brake : 0);
    fprintf(gPT_ticks, "%s,%.3f,%.6f,%.6f,%.6f,%.6f,%.6f,%.6f,%.6f,%.6f,%.6f,"
                       "%.6f,%.6f,%.6f,%.6f,%.6f,%.6f,%.6f,%.6f,%.6f,"
                       "%.6f,%.6f,%.6f,%u,%.6f,%d,%.2f,%.4f,%.4f,%d,"
                       "%.6f,%.6f,%.6f,%.6f",
        s->name, PT_TickTime(),
        m->m[3][0], m->m[3][1], m->m[3][2], o->v.v[0], o->v.v[1], o->v.v[2], o->omega.v[0], o->omega.v[1], o->omega.v[2],
        m->m[0][0], m->m[0][1], m->m[0][2], m->m[1][0], m->m[1][1], m->m[1][2], -m->m[2][0], -m->m[2][1], -m->m[2][2],
        o->velocity_car_space.v[0], o->velocity_car_space.v[1], o->velocity_car_space.v[2],
        keys, car->curvature, car->gear, car->revs, car->acc_force, car->brake_force, car->number_of_wheels_on_ground,
        car->oldd[0], car->oldd[1], car->oldd[2], car->oldd[3]);
    for (i = 0; i < 12; i++) {
        fprintf(gPT_ticks, ",%d", car->damage_units[i].damage_level);
    }
    fprintf(gPT_ticks, ",%d,%d,%d,%d,%d,%.6f,%.6f,%d,%.4f", car->knackered,
        car->car_crush_spec != NULL ? car->car_crush_spec->field_0x144 : 0,
        car->car_crush_spec != NULL ? car->car_crush_spec->field_0x4b8 : 0,
        car->car_crush_spec != NULL ? car->car_crush_spec->field_0x270 : 0,
        car->car_crush_spec != NULL ? car->car_crush_spec->field_0x2b0 : 0,
        sum, max, moved, o->M);
    if (gPT_other != NULL && gPT_pair != NULL) {
        float t = PT_TickTime();
        PT_PairRow(0, car, &o->v, (br_vector3*)m->m[3], car->number_of_wheels_on_ground, t);
        PT_PairRow(0, gPT_other, &gPT_other->collision_info->v, (br_vector3*)gPT_other->collision_info->transform_matrix.m[3],
            gPT_other->number_of_wheels_on_ground, t);
    }
    for (i = 0; i < 4; i++) {
        fprintf(gPT_ticks, ",%.4f", gCurrent_race.material_modifiers[car->material_index[i]].tyre_road_friction);
    }
    fprintf(gPT_ticks, ",%.5f,%.5f,%.5f,%.5f,%.5f,%d\n", car->mu.v[0], car->mu.v[1], car->mu.v[2],
        car->max_force_front, car->max_force_rear, car->wheel_slip);
    if (gPT_ped != NULL && gPT_peds != NULL) {
        PT_PedRow();
    }
    gPT_in_after_tick = 0;
}

/* What a mine drew for the car it went off on (MungeShatMines): how fast it throws it up (car units a second) and
 * spins it about its length and across it (radians a second). The mount is given the same, or how high a mined car
 * goes compares two throws of the dice: the height goes by the square of the first, which is drawn from 1 to 5. */
void PhysTest_Mined(tCar_spec* pCar, float pUp, float pRoll, float pPitch) {
    if (gPT_log == NULL || PT_Current() == NULL) {
        return;
    }
    fprintf(gPT_log, "  mined at %.3f: %s up %.6f roll %.6f pitch %.6f\n", PT_Time(), pCar == &gProgram_state.current_car ? "player" : "other", pUp, pRoll, pPitch);
    fflush(gPT_log);
}

void PhysTest_Crush(tCar_spec* pCar, br_vector3* pPosition, br_vector3* pForce_car_space, tCar_spec* pCar2, int pCount_points, br_vector3* pPoints) {
    tPT_scenario* s = PT_Current();
    br_vector3 centre;
    int i;

    if (gPT_active == 2 && !gPT_pending && s != NULL && gPT_pair != NULL && gPT_other != NULL && pCar2 != NULL && pCar != NULL
        && (pCar == gPT_other || pCar == &gProgram_state.current_car) && pPosition != NULL) {
        PT_PairRow(1, pCar, pForce_car_space, pPosition, pCount_points,
            PT_TickTime());
    }
    if (gPT_active != 2 || gPT_pending || s == NULL || gPT_crush == NULL || pCar != &gProgram_state.current_car) {
        return;
    }
    BrVector3Set(&centre, 0.0f, 0.0f, 0.0f);
    for (i = 0; i < pCount_points && pPoints != NULL; i++) {
        BrVector3Accumulate(&centre, &pPoints[i]);
    }
    if (pCount_points > 0) {
        BrVector3InvScale(&centre, &centre, (br_scalar)pCount_points);
    }
    fprintf(gPT_crush, "%s,%.3f,%d,%d,%.6f,%.6f,%.6f,%.6f,%.6f,%.6f,%.6f,%.6f,%.6f", s->name, PT_TickTime(),
        pCar2 != NULL, pCount_points,
        pPosition != NULL ? pPosition->v[0] : 0.0f, pPosition != NULL ? pPosition->v[1] : 0.0f, pPosition != NULL ? pPosition->v[2] : 0.0f,
        pForce_car_space->v[0], pForce_car_space->v[1], pForce_car_space->v[2],
        centre.v[0], centre.v[1], centre.v[2]);
    for (i = 0; i < 4; i++) {
        if (i < pCount_points && pPoints != NULL) {
            fprintf(gPT_crush, ",%.6f,%.6f,%.6f", pPoints[i].v[0], pPoints[i].v[1], pPoints[i].v[2]);
        } else {
            fprintf(gPT_crush, ",,,");
        }
    }
    /* The crushed collision box DamageSystems takes the hit's side and place on (bb1). */
    fprintf(gPT_crush, ",%.6f,%.6f,%.6f,%.6f,%.6f,%.6f", pCar->collision_info->bb1.min.v[0], pCar->collision_info->bb1.min.v[1],
        pCar->collision_info->bb1.min.v[2], pCar->collision_info->bb1.max.v[0], pCar->collision_info->bb1.max.v[1], pCar->collision_info->bb1.max.v[2]);
    fprintf(gPT_crush, "\n");
}

static int PT_Severed(tPedestrian* pPed) {
    int severed = 0;
    int i;

    for (i = 0; i < 32; i++) {
        severed += (pPed->character->field_0xc >> i) & 1;
    }
    return severed;
}

static int PT_Logging(void) {
    return gPT_active == 2 && !gPT_pending && PT_Current() != NULL;
}

void PhysTest_State(tCar_spec* pCar, int pAfter) {
    tPhysics_object* o = pCar->collision_info;
    br_matrix34* m = &o->transform_matrix;
    int i;

    if (!PT_Logging() || gPT_state == NULL || pCar != &gProgram_state.current_car) {
        return;
    }
    gPT_contact_pass = 0;
    fprintf(gPT_state, "%s,%.3f,%d", PT_Current()->name, PT_TickTime(), pAfter);
    fprintf(gPT_state, ",%.6f,%.6f,%.6f", m->m[3][0], m->m[3][1], m->m[3][2]);
    fprintf(gPT_state, ",%.6f,%.6f,%.6f,%.6f,%.6f,%.6f,%.6f,%.6f,%.6f", m->m[0][0], m->m[0][1], m->m[0][2], m->m[1][0], m->m[1][1], m->m[1][2], -m->m[2][0], -m->m[2][1], -m->m[2][2]);
    fprintf(gPT_state, ",%.6f,%.6f,%.6f,%.6f,%.6f,%.6f,%.6f,%.6f,%.6f", o->v.v[0], o->v.v[1], o->v.v[2],
        o->velocity_car_space.v[0], o->velocity_car_space.v[1], o->velocity_car_space.v[2], o->omega.v[0], o->omega.v[1], o->omega.v[2]);
    fprintf(gPT_state, ",%d,%d,%.4f,%.4f,%.6f,%.5f,%.5f,%.7f,%.7f", pCar->keys.acc | (pCar->keys.dec << 1) | (pCar->keys.left << 2) | (pCar->keys.right << 3) | (pCar->keys.brake << 4),
        pCar->gear, pCar->revs, pCar->target_revs, pCar->torque, pCar->acc_force, pCar->brake_force, pCar->curvature, pCar->turn_speed);
    fprintf(gPT_state, ",%.6f,%.6f,%.6f,%.6f,%d,%d,%d,%d,", pCar->oldd[0], pCar->oldd[1], pCar->oldd[2], pCar->oldd[3], pCar->traction_control, pCar->just_changed_gear, pCar->wheel_slip,
        pCar->collision_info->child != NULL);
    for (i = 0; i < 12; i++) {
        fprintf(gPT_state, "%s%d", i == 0 ? "" : " ", pCar->damage_units[i].damage_level);
    }
    fputc(10, gPT_state);
}

/* The car's space for a contact with the player's car (where the other car or a ped is only a), its own otherwise. The
 * normal points into the object, and the push is the change of speed it gives it, in car units a second. */
void PhysTest_Contacts(tPhysics_joint_force* pForces, br_scalar* pImpulses, int pCount) {
    tPhysics_object* mine = gProgram_state.current_car.collision_info;
    int i;

    if (!PT_Logging() || gPT_contacts == NULL) {
        return;
    }
    gPT_contact_pass++;
    for (i = 0; i < pCount; i++) {
        tPhysics_joint_force* f = &pForces[i];
        tPhysics_object* o = f->object_a;
        tPhysics_object* with = f->object_b;
        br_vector3* point = &f->point_a;
        br_vector3* normal = &f->direction_a;
        float sign = 1.0f;
        int who;

        if (pImpulses[i] <= 0.0f || o == NULL) {
            continue;
        }
        if (with == mine) {
            with = o;
            o = mine;
            point = &f->point_b;
            normal = &f->direction_b;
            sign = -1.0f;
        }
        who = o == mine ? 0 : gPT_other != NULL && o == gPT_other->collision_info ? 1 : o->flags_0x238 >= 2 && o->flags_0x238 <= 4 ? 2 : 3;
        if (who == 3) {
            continue;
        }
        fprintf(gPT_contacts, "%s,%.3f,%d,%d,%d,%.5f,%.5f,%.5f,%.5f,%.5f,%.5f,%.5f\n", PT_Current()->name, PT_TickTime(), gPT_contact_pass, who,
            with == NULL ? 0 : with->flags_0x238 == 1 ? 1 : with->flags_0x238 >= 2 && with->flags_0x238 <= 4 ? 2 : 3,
            o->cmpos.v[0] + point->v[0], o->cmpos.v[1] + point->v[1], o->cmpos.v[2] + point->v[2],
            sign * normal->v[0], sign * normal->v[1], sign * normal->v[2], pImpulses[i] / o->M);
    }
}

static void PT_TraceObject(FILE* pF, tPhysics_object* pObject, br_vector3* pPoint) {
    br_vector3 w;

    BrMatrix34ApplyV(&w, &pObject->omega, &pObject->actor->t.t.mat);
    fprintf(pF, ",%d,%.6f,%.7f,%.7f,%.7f,%.6f,%.6f,%.6f,%.6f,%.6f,%.6f,%.6f,%.6f,%.6f,%.6f,%.6f,%.6f,%.6f,%.6f,%.6f,%.4f,%.4f,%x", (int)pObject->flags_0x238, pObject->M, pObject->I.v[0], pObject->I.v[1], pObject->I.v[2],
        pObject->cmpos.v[0], pObject->cmpos.v[1], pObject->cmpos.v[2], pPoint->v[0], pPoint->v[1], pPoint->v[2],
        pObject->v.v[0], pObject->v.v[1], pObject->v.v[2], w.v[0], w.v[1], w.v[2], pObject->velocity_car_space.v[0], pObject->velocity_car_space.v[1], pObject->velocity_car_space.v[2],
        pObject->object_friction, pObject->world_friction, (unsigned)pObject->flags);
}

void PhysTest_Friction(tPhysics_joint_force* pForce, int pAfter) {
    static FILE* f;
    tPhysics_object* mine = gProgram_state.current_car.collision_info;
    br_vector3 n;

    if (!PT_Logging() || SDL_getenv("PHYSTEST_TRACE") == NULL || (SDL_getenv("PHYSTEST_TRACE")[0] != '2' && pForce->object_a != mine && pForce->object_b != mine)) {
        return;
    }
    if (f == NULL) {
        f = PT_Open("trace.csv");
        fprintf(f, "scenario,t,after,push,nx,ny,nz,type,fx,fy,fz,a...,b...\n");
    }
    BrMatrix34ApplyV(&n, &pForce->direction_a, &pForce->object_a->transform_matrix);
    fprintf(f, "%s,%.3f,%d,%.7f,%.6f,%.6f,%.6f,%d,%.7f,%.7f,%.7f", PT_Current()->name, PT_TickTime(), pAfter, pForce->field_0x0, n.v[0], n.v[1], n.v[2], (int)pForce->type,
        pForce->field_0x44.v[0], pForce->field_0x44.v[1], pForce->field_0x44.v[2]);
    PT_TraceObject(f, pForce->object_a, &pForce->point_a);
    if (pForce->object_b != NULL) {
        PT_TraceObject(f, pForce->object_b, &pForce->point_b);
    }
    fputc(10, f);
}

/* What of the world a loose object's tick goes through: every contact, and how many of them are used. */
void PhysTest_Walls(tPhysics_object* pObject, tPhysics_joint_force* pForces, int pCount, int pUsed) {
    static FILE* f;
    br_vector3 n, at;
    int i;

    if (!PT_Logging() || SDL_getenv("PHYSTEST_TRACE") == NULL || SDL_getenv("PHYSTEST_TRACE")[0] != '2' || pObject == gProgram_state.current_car.collision_info) {
        return;
    }
    if (f == NULL) {
        f = PT_Open("walls.csv");
        fprintf(f, "scenario,t,object,i,used,wanted,type,nx,ny,nz,ax,ay,az,x,y,z,vx,vy,vz,wx,wy,wz\n");
    }
    for (i = pObject->box_face_start; i < pObject->box_face_end; i++) {
        tFace_ref* face = &gFace_list__car[i];
        fprintf(f, "%s,%.3f,face,%s,flags %x,%.4f %.4f %.4f,%.4f %.4f %.4f,%.4f %.4f %.4f,n %.4f %.4f %.4f\n", PT_Current()->name, PT_TickTime(), pObject->actor->identifier, (int)face->flags,
            face->v[0].v[0], face->v[0].v[1], face->v[0].v[2], face->v[1].v[0], face->v[1].v[1], face->v[1].v[2], face->v[2].v[0], face->v[2].v[1], face->v[2].v[2],
            face->normal.v[0], face->normal.v[1], face->normal.v[2]);
    }
    for (i = 0; i < pCount; i++) {
        BrMatrix34ApplyV(&n, &pForces[i].direction_a, &pObject->transform_matrix);
        BrMatrix34ApplyV(&at, &pForces[i].point_a, &pObject->transform_matrix);
        fprintf(f, "%s,%.3f,%s,%d,%d,%.4f,%d,%.4f,%.4f,%.4f,%.4f,%.4f,%.4f,%.4f,%.4f,%.4f,%.4f,%.4f,%.4f,%.4f,%.4f,%.4f\n", PT_Current()->name, PT_TickTime(), pObject->actor->identifier, i, i < pUsed,
            pForces[i].field_0x0, (int)pForces[i].type, n.v[0], n.v[1], n.v[2], at.v[0], at.v[1], at.v[2],
            pObject->transform_matrix.m[3][0], pObject->transform_matrix.m[3][1], pObject->transform_matrix.m[3][2],
            pObject->v.v[0], pObject->v.v[1], pObject->v.v[2], pObject->omega.v[0], pObject->omega.v[1], pObject->omega.v[2]);
    }
}

void PhysTest_PedKnock(tPhysics_object* pObject, tPhysics_object* pOther, tFace_ref* pFace, float pForce, int pAfter) {
    if (!PT_Logging() || gPT_knocks == NULL || gPT_ped == NULL || ((tPed_character_instance*)pObject->owner)->ped != gPT_ped) {
        return;
    }
    fprintf(gPT_knocks, "%s,%.3f,%d,%d,%.6f,%.4f,%.5f,%.5f,%.5f,%d,%d,%d,%d,%d,%d\n", PT_Current()->name, PT_TickTime(), pAfter, pOther == NULL, pForce,
        pOther == NULL && pFace != NULL ? pFace->normal.v[1] : 0.0f, pObject->v.v[0], pObject->v.v[1], pObject->v.v[2],
        gPT_ped->hit_points, gPT_ped->character->personality->form->moves[gPT_ped->character->field_0x7].id, gPT_ped->character->field_0x1c, gPT_ped->action, (int)gPT_ped->flags, PT_Severed(gPT_ped));
}

void PhysTest_Probe(tCar_spec* pCar, const float* pValues, int pCount) {
    tPT_scenario* s = PT_Current();
    int i;

    if (gPT_active != 2 || gPT_pending || s == NULL || gPT_probe == NULL || pCar != &gProgram_state.current_car) {
        return;
    }
    fprintf(gPT_probe, "%s,%.3f", s->name, PT_TickTime());
    for (i = 0; i < pCount; i++) {
        fprintf(gPT_probe, ",%.6f", pValues[i]);
    }
    fputc(10, gPT_probe);
}
