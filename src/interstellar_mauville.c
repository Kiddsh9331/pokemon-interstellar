// Mauville's blackout (badge three): the dark tint over the city and its
// rooms, the lights that fail and come back, the emergency lights, the power
// cable on the floor, and the service lift between the gym and New Mauville.
#include "global.h"
#include "event_data.h"
#include "event_object_movement.h"
#include "field_camera.h"
#include "field_weather.h"
#include "fieldmap.h"
#include "overworld.h"
#include "palette.h"
#include "script.h"
#include "sound.h"
#include "sprite.h"
#include "task.h"
#include "constants/event_objects.h"
#include "constants/map_groups.h"
#include "constants/layouts.h"
#include "constants/maps.h"
#include "constants/rgb.h"
#include "constants/songs.h"
#include "interstellar_mauville.h"

#if IS_FRLG

#include "data/interstellar_mauville.h"

#define LEVEL_CITY      16
#define LEVEL_ROOM      8
#define LEVEL_GYM       10
#define LEVEL_BELOW     6 // New Mauville
#define LEVEL_LIGHTS_ON 12 // Emergency lights show from here up (outdoors).

// The dark level, 0 (normal) to 16 (only the emergency lights stand out).
// Negative levels are too bright instead: the generator surging.
static EWRAM_DATA s8 sLevel = 0;
static EWRAM_DATA u8 sFxActive = 0;

static s32 GetTargetLevel(void)
{
    if (!FlagGet(FLAG_INTERSTELLAR_MAUVILLE_DARK))
        return 0;

    switch ((gSaveBlock1Ptr->location.mapGroup << 8) | gSaveBlock1Ptr->location.mapNum)
    {
    case MAP_MAUVILLE_CITY:
        return LEVEL_CITY;
    case MAP_MAUVILLE_CITY_GYM:
        return VarGet(VAR_INTERSTELLAR_STATE) < 12 ? LEVEL_GYM : 0;
    case MAP_MAUVILLE_CITY_BIKE_SHOP:
    case MAP_MAUVILLE_CITY_HOUSE1:
    case MAP_MAUVILLE_CITY_GAME_CORNER:
    case MAP_MAUVILLE_CITY_HOUSE2:
    case MAP_MAUVILLE_CITY_POKEMON_CENTER_1F:
    case MAP_MAUVILLE_CITY_POKEMON_CENTER_2F:
    case MAP_MAUVILLE_CITY_MART:
        return LEVEL_ROOM;
    case MAP_NEW_MAUVILLE_INSIDE:
        return FlagGet(FLAG_INTERSTELLAR_NM_GENERATOR_OFF) ? 0 : LEVEL_BELOW;
    default:
        return 0;
    }
}

// The city's own music stops with its lamps. The CENTER and the MART keep theirs.
bool32 Interstellar_IsQuietDarkMap(u32 mapGroup, u32 mapNum)
{
    if (!FlagGet(FLAG_INTERSTELLAR_MAUVILLE_DARK))
        return FALSE;

    switch ((mapGroup << 8) | mapNum)
    {
    case MAP_MAUVILLE_CITY_GYM:
        return VarGet(VAR_INTERSTELLAR_STATE) < 12;
    case MAP_MAUVILLE_CITY:
    case MAP_MAUVILLE_CITY_BIKE_SHOP:
    case MAP_MAUVILLE_CITY_HOUSE1:
    case MAP_MAUVILLE_CITY_GAME_CORNER:
    case MAP_MAUVILLE_CITY_HOUSE2:
        return TRUE;
    default:
        return FALSE;
    }
}

bool32 Interstellar_BackupLightsOn(void)
{
    if (sFxActive || sLevel <= 0)
        return FALSE;
    return sLevel >= min(LEVEL_LIGHTS_ON, GetTargetLevel());
}

// Called at the end of every overworld palette pass. gPlttBufferFaded holds the
// finished colours, before any screen fade is mixed in.
void Interstellar_TintPalettes(u32 startPalIndex, u32 numPalettes)
{
    u32 pal, i;
    s32 level = sLevel;

    if (level == 0)
        return;

    for (pal = startPalIndex; pal < startPalIndex + numPalettes; pal++)
    {
        u16 *faded = &gPlttBufferFaded[PLTT_ID(pal)];
        const u16 *unfaded = &gPlttBufferUnfaded[PLTT_ID(pal)];

        if (pal >= 13 && pal < 16) // text boxes
            continue;
        if (pal >= 16 && IS_BLEND_IMMUNE_TAG(GetSpritePaletteTagByPaletteNum(pal - 16)))
            continue;

        for (i = 0; i < 16; i++)
        {
            s32 r = GET_R(faded[i]);
            s32 g = GET_G(faded[i]);
            s32 b = GET_B(faded[i]);

            if (level > 0)
            {
                // Moonlight without a moon: red goes first, blue stays longest.
                r += (GET_R(unfaded[i]) * 87 / 256 - r) * level / 16;
                g += (GET_G(unfaded[i]) * 98 / 256 - g) * level / 16;
                b += (GET_B(unfaded[i]) * 144 / 256 - b) * level / 16;
            }
            else
            {
                r += (31 - r) * -level / 16;
                g += (31 - g) * -level / 16;
                b += (24 - b) * -level / 16;
                b = max(b, 0);
            }
            faded[i] = RGB2(r, g, b);
        }
    }
}

static void SetLevel(s32 level)
{
    if (sLevel != level)
    {
        sLevel = level;
        ApplyWeatherColorMapIfIdle(gWeatherPtr->colorMapIndex);
    }
}

// Before a screen fades in.
void Interstellar_SnapBlackout(void)
{
    if (!sFxActive)
        sLevel = GetTargetLevel();
}

// Every frame: walking across a map border changes the light gradually.
void Interstellar_UpdateBlackout(void)
{
    s32 target;

    if (sFxActive || gWeatherPtr->palProcessingState != WEATHER_PAL_STATE_IDLE || gPaletteFade.active)
        return;
    target = GetTargetLevel();
    if (sLevel != target && (gMain.vblankCounter1 & 1))
        SetLevel(sLevel + (sLevel < target ? 1 : -1));
}

struct PowerStep
{
    s8 level;
    u8 frames; // for the whole step
    u8 hold;   // afterwards
    u16 se;    // at the start
};

// Slow enough to stay easy on the eyes: never more than two dips in a second.
static const struct PowerStep sPowerDips[] =
{
    {   7, 10,  8, SE_M_CHARGE },
    {   0, 16, 20, 0 },
    { 0, 0, 0, 0 }, // end
};

static const struct PowerStep sPowerFails[] =
{
    {   9, 12, 10, SE_M_CHARGE },
    {   2, 14, 24, 0 },
    {  12, 12, 14, SE_M_CHARGE },
    {   5, 12, 34, 0 },
    {  16,  6, 60, SE_PC_OFF },
    { 0, 0, 0, 0 },
};

static const struct PowerStep sPowerReturns[] =
{
    {  10, 10, 10, SE_SWITCH },
    {  14, 10, 30, 0 },
    {   6, 10, 16, SE_SWITCH },
    {   9, 10, 24, 0 },
    {   0, 20, 20, SE_PC_ON },
    { 0, 0, 0, 0 },
};

static const struct PowerStep sPowerSurges[] =
{
    {  -9, 12,  6, SE_M_THUNDERBOLT },
    {   6, 18, 10, 0 },
    { -12, 14,  8, SE_M_THUNDERBOLT },
    {   0, 30, 10, 0 },
    { 0, 0, 0, 0 },
};

static const struct PowerStep sPowerWindsDown[] =
{
    {   9, 40, 50, SE_PC_OFF },
    {   0, 50, 10, SE_SWITCH },
    { 0, 0, 0, 0 },
};

static const struct PowerStep *const sPowerFx[] =
{
    sPowerDips,
    sPowerFails,
    sPowerReturns,
    sPowerSurges,
    sPowerWindsDown,
};

#define tFx    data[0]
#define tStep  data[1]
#define tTimer data[2]
#define tFrom  data[3]

static void Task_PowerFx(u8 taskId)
{
    s16 *data = gTasks[taskId].data;
    const struct PowerStep *step = &sPowerFx[tFx][tStep];

    if (step->frames == 0)
    {
        sFxActive = FALSE;
        DestroyTask(taskId);
        ScriptContext_Enable();
        return;
    }
    if (tTimer == 0)
    {
        tFrom = sLevel;
        if (step->se)
            PlaySE(step->se);
    }
    tTimer++;
    if (tTimer <= step->frames)
        SetLevel(tFrom + (step->level - tFrom) * tTimer / step->frames);
    if (tTimer >= step->frames + step->hold)
    {
        tTimer = 0;
        tStep++;
    }
}

// VAR_0x8004: 0 the lights dip once, 1 the power fails, 2 the power comes back,
// 3 the generator surges, 4 the generator winds down. Waits until it is over.
void Interstellar_PowerFx(void)
{
    u8 taskId = CreateTask(Task_PowerFx, 80);

    gTasks[taskId].tFx = min(gSpecialVar_0x8004, ARRAY_COUNT(sPowerFx) - 1);
    gTasks[taskId].tStep = 0;
    gTasks[taskId].tTimer = 0;
    sFxActive = TRUE;
    if (gSpecialVar_0x8004 == 1)
        FlagSet(FLAG_INTERSTELLAR_MAUVILLE_DARK);
    else if (gSpecialVar_0x8004 == 2)
        FlagClear(FLAG_INTERSTELLAR_MAUVILLE_DARK);
}

#undef tFx
#undef tStep
#undef tTimer
#undef tFrom

// The cable WATTSON's crew ran through the city and the gym. For the map
// scripts' ON_LOAD; the maps themselves are stored without it.
void Interstellar_LayPowerCable(void)
{
    u32 i;

    if (gMapHeader.mapLayoutId == LAYOUT_MAUVILLE_CITY)
    {
        for (i = 0; i < ARRAY_COUNT(sCityCable); i++)
            MapGridSetMetatileIdAt(sCityCable[i].x + MAP_OFFSET, sCityCable[i].y + MAP_OFFSET, sCityCable[i].metatile);
    }
    else if (gMapHeader.mapLayoutId == LAYOUT_MAUVILLE_CITY_GYM)
    {
        for (i = 0; i < ARRAY_COUNT(sGymCable); i++)
            MapGridSetMetatileIdAt(sGymCable[i].x + MAP_OFFSET, sGymCable[i].y + MAP_OFFSET, sGymCable[i].metatile);
    }
}

// ---------------------------------------------------------------------------
// The service lift: the platform stands still and the shaft runs past it.
// ---------------------------------------------------------------------------

#define SHAFT_PHASES 6 // 8 pixels each, 48 in all

#define tUp     data[0]
#define tTimer  data[1]
#define tSpeed  data[2] // frames per phase; smaller is faster
#define tPhase  data[3]
#define tStop   data[4]
#define tSteps  data[5]

static void DrawShaft(u32 phase)
{
    u32 x, y;

    for (y = 0; y < gMapHeader.mapLayout->height; y++)
    {
        for (x = 0; x < ARRAY_COUNT(sShaftColumns[0]); x++)
        {
            if (x >= 1 && x <= 4 && (y == 5 || y == 6)) // the platform
                continue;
            MapGridSetMetatileIdAt(x + 4 + MAP_OFFSET, y + MAP_OFFSET,
                (sShaftColumns[y < 7 ? 0 : 1][x] + (y * 2 + phase) % SHAFT_PHASES) | MAPGRID_IMPASSABLE);
        }
    }
    DrawWholeMapView();
}

static void Task_Lift(u8 taskId)
{
    s16 *data = gTasks[taskId].data;

    if (++tTimer < tSpeed)
        return;
    tTimer = 0;
    tPhase = (tPhase + (tUp ? SHAFT_PHASES - 1 : 1)) % SHAFT_PHASES;
    DrawShaft(tPhase);
    tSteps++;
    // One pixel of rattle.
    SetCameraPanning(0, (tSteps & 4) && !tStop ? 1 : 0);

    if (!tStop)
    {
        if (tSpeed > 2 && (tSteps % 3) == 0)
            tSpeed--;
        if ((tSteps % 40) == 1)
            PlaySE(SE_ELEVATOR);
    }
    else if (++tStop > 5)
    {
        if (tSpeed < 7)
        {
            tSpeed++;
            tStop = 3;
        }
        else
        {
            SetCameraPanning(0, 0);
            InstallCameraPanAheadCallback();
            PlaySE(SE_BANG);
            DestroyTask(taskId);
            ScriptContext_Enable();
        }
    }
}

// VAR_0x8004: 0 down, 1 up. Runs until Interstellar_LiftStop.
void Interstellar_LiftStart(void)
{
    u8 taskId = CreateTask(Task_Lift, 80);

    gTasks[taskId].tUp = gSpecialVar_0x8004;
    gTasks[taskId].tSpeed = 8;
    SetCameraPanningCallback(NULL);
}

// Slows down and stops. Waits until the platform stands.
void Interstellar_LiftStop(void)
{
    u8 taskId = FindTaskIdByFunc(Task_Lift);

    if (taskId == TASK_NONE)
        ScriptContext_Enable();
    else
        gTasks[taskId].tStop = 1;
}

#else

void Interstellar_UpdateBlackout(void) {}
void Interstellar_SnapBlackout(void) {}
void Interstellar_TintPalettes(u32 startPalIndex, u32 numPalettes) {}
bool32 Interstellar_BackupLightsOn(void) { return FALSE; }
bool32 Interstellar_IsQuietDarkMap(u32 mapGroup, u32 mapNum) { return FALSE; }
void Interstellar_PowerFx(void) {}
void Interstellar_LayPowerCable(void) {}
void Interstellar_LiftStart(void) {}
void Interstellar_LiftStop(void) {}

#endif // IS_FRLG
