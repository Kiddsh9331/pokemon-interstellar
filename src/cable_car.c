#include "global.h"
#include "bg.h"
#include "decompress.h"
#include "event_data.h"
#include "event_object_movement.h"
#include "field_weather.h"
#include "gpu_regs.h"
#include "graphics.h"
#include "malloc.h"
#include "main.h"
#include "menu.h"
#include "overworld.h"
#include "palette.h"
#include "random.h"
#include "scanline_effect.h"
#include "script.h"
#include "sound.h"
#include "sprite.h"
#include "task.h"
#include "trig.h"
#include "constants/event_object_movement.h"
#include "constants/event_objects.h"
#include "constants/rgb.h"
#include "constants/songs.h"
#include "constants/species.h"
#include "constants/weather.h"

#define GOING_DOWN gSpecialVar_0x8004

#define STATE_END 0xFF

// Interstellar: Mt. Chimney is a garden with a waterfall now, and the sky over it is cracked.
// All art comes from docs/visuals/build-scripts/cable-car/cc.py.
#define RIDE_FRAMES 570

#define SKY_SCROLL 23           // The mountain sinks this many pixels on the way up
#define SKY_SCROLL_FRAMES 24    // ... one every this many frames
#define SKY_MAP_HEIGHT 23

#define GROUND_SEGMENTS 3
#define GROUND_ROWS 11
#define GROUND_COLS 12
#define GROUND_TOP 12           // Row of the first ground segment

#define TEAR_X 128              // Middle of the crack, in pixels of the sky picture
#define TEAR_Y 40
#define TEAR_TIME_UP 160        // The pylons are clear of the tear and of the waterfall at these times
#define TEAR_TIME_DOWN 172

#define NUM_WATER_COLORS 8
#define NUM_FLYERS 5
#define NUM_DRIFT 14
#define NUM_MIST 3

enum {
    TAG_CABLE_CAR = 1,
    TAG_DOOR,
    TAG_CABLE,
    TAG_TEAR,
    TAG_SPRAY,
    TAG_MIST,
};

struct CableCar
{
    u8 bgTaskId;
    u8 state;
    u16 timer;
    u8 bg0HorizontalOffset;
    u8 bg0VerticalOffset;
    u8 unused0[2];
    u8 bg1HorizontalOffset;
    u8 bg1VerticalOffset;
    u8 bg2VerticalOffset;
    s8 sway; // The car shakes when the sky tears open
    u8 bg3HorizontalOffset;
    u8 bg3VerticalOffset;
    u8 unused2[2];
    u8 groundTileIdx;
    u8 groundSegmentXStart;
    u8 groundSegmentYStart;
    u8 groundTilemapOffset;
    u8 groundTimer; // Incremented, but does nothing
    u8 groundXOffset;
    u8 groundYOffset;
    u8 groundXBase;
    u8 groundYBase;
    u16 groundTileBuffer[GROUND_ROWS][GROUND_COLS];
    u8 unused3[2];
    u16 bgTilemapBuffers[4][BG_SCREEN_SIZE];
    u16 *groundTilemap;
    u16 *treesTilemap;
    u16 *bgMountainsTilemap;
    const u16 *pylonTopTilemap;
    u16 *pylonPoleTilemap;
};

static EWRAM_DATA struct CableCar *sCableCar = NULL;

static void CB2_LoadCableCar(void);
static void SetBgRegs(bool8);
static void CreateCableCarSprites(void);
static void InitGroundTilemapData(bool8);
static void Task_CableCar(u8);
static void Task_AnimateBgGoingUp(u8);
static void Task_AnimateBgGoingDown(u8);
static void VBlankCB_CableCar(void);
static void CB2_CableCar(void);
static void AnimateGroundGoingUp(void);
static void AnimateWaterAndCrack(void);
static void CreateTearAndDriftSprites(void);
static void AnimateGroundGoingDown(void);
static void SpriteCB_CableCar(struct Sprite *);
static void SpriteCB_Cable(struct Sprite *);
static void SpriteCB_Tear(struct Sprite *);
static void SpriteCB_Flyer(struct Sprite *);
static void SpriteCB_Drift(struct Sprite *);
static void SpriteCB_Mist(struct Sprite *);
static void DrawFirstGroundSegments(void);
static void DrawNextGroundSegmentGoingUp(void);
static void DrawNextGroundSegmentGoingDown(void);

static const struct BgTemplate sBgTemplates[4] = {
    {
        .bg = 0,
        .charBaseIndex = 0,
        .mapBaseIndex = 28,
        .screenSize = 0,
        .paletteMode = 0,
        .priority = 1,
        .baseTile = 0
    },
    {
        .bg = 1,
        .charBaseIndex = 0,
        .mapBaseIndex = 29,
        .screenSize = 0,
        .paletteMode = 0,
        .priority = 2,
        .baseTile = 0
    },
    {
        .bg = 2,
        .charBaseIndex = 2, // The sky and the mountain have their own tiles
        .mapBaseIndex = 30,
        .screenSize = 0,
        .paletteMode = 0,
        .priority = 3,
        .baseTile = 0
    },
    {
        .bg = 3,
        .charBaseIndex = 0,
        .mapBaseIndex = 31,
        .screenSize = 0,
        .paletteMode = 0,
        .priority = 0,
        .baseTile = 0
    },
};

static const u16 sGround_Tilemap[] = INCBIN_U16("graphics/cable_car/ground.bin.smolTM");
static const u16 sTrees_Tilemap[] = INCBIN_U16("graphics/cable_car/trees.bin.smolTM");
static const u16 sBgMountains_Tilemap[] = INCBIN_U16("graphics/cable_car/bg_mountains.bin.smolTM");
static const u16 sPylonTop_Tilemap[] = INCBIN_U16("graphics/cable_car/pylon_top.bin");
static const u16 sPylonPole_Tilemap[] = INCBIN_U16("graphics/cable_car/pylon_pole.bin.smolTM");

static const u32 sSky_Gfx[] = INCGFX_U32("graphics/cable_car/sky.png", ".4bpp.smol");
static const u32 sTear_Gfx[] = INCGFX_U32("graphics/cable_car/tear.png", ".4bpp.smol");
static const u16 sTearFire_Pal[] = INCGFX_U16("graphics/cable_car/tear.png", ".gbapal");
static const u16 sTearSnow_Pal[] = INCGFX_U16("graphics/cable_car/tear_snow.pal", ".gbapal");
static const u32 sSpray_Gfx[] = INCGFX_U32("graphics/cable_car/spray.png", ".4bpp.smol");
static const u32 sMist_Gfx[] = INCGFX_U32("graphics/cable_car/mist.png", ".4bpp.smol");
static const u16 sMist_Pal[] = INCGFX_U16("graphics/cable_car/mist.png", ".gbapal");

// Colors 1-8 of these BG palettes are the moving water, one step along this ring every few frames
static const u8 sWaterPalettes[] = {2, 6, 13, 14};
static const u16 sWaterColors[NUM_WATER_COLORS] =
{
    RGB(31, 31, 31), RGB(29, 31, 31), RGB(25, 29, 31), RGB(21, 27, 31),
    RGB(17, 25, 30), RGB(21, 27, 31), RGB(25, 29, 31), RGB(29, 31, 31),
};

// Colors 1-3 of this one are the light in the crack: core, edge, rim
#define CRACK_PALETTE 15
static const u16 sCrackColors[2][3] =
{
    { RGB(29, 31, 31), RGB(14, 27, 30), RGB(17,  9, 26) },
    { RGB(21, 30, 31), RGB( 8, 19, 28), RGB(12,  5, 20) },
};

static const struct CompressedSpriteSheet sSpriteSheets[] = {
    { gCableCar_Gfx,      0x800, TAG_CABLE_CAR },
    { gCableCarDoor_Gfx,   0x40, TAG_DOOR },
    { gCableCarCable_Gfx,  0x80, TAG_CABLE },
    { sTear_Gfx,         0x3000, TAG_TEAR },
    { sSpray_Gfx,          0x80, TAG_SPRAY },
    { sMist_Gfx,          0x400, TAG_MIST },
    { },
};

static const struct SpritePalette sSpritePalettes[] = {
    { gCableCar_Pal, TAG_CABLE_CAR },
    { sMist_Pal, TAG_SPRAY },
    { }
};

static const struct OamData sOam_CableCar =
{
    .y = 0,
    .affineMode = ST_OAM_AFFINE_DOUBLE,
    .objMode = ST_OAM_OBJ_NORMAL,
    .bpp = ST_OAM_4BPP,
    .shape = SPRITE_SHAPE(64x64),
    .x = 0,
    .size = SPRITE_SIZE(64x64),
    .tileNum = 0,
    .priority = 2,
    .paletteNum = 0,
};

static const struct OamData sOam_CableCarDoor =
{
    .y = 0,
    .affineMode = ST_OAM_AFFINE_DOUBLE,
    .objMode = ST_OAM_OBJ_NORMAL,
    .bpp = ST_OAM_4BPP,
    .shape = SPRITE_SHAPE(16x8),
    .x = 0,
    .size = SPRITE_SIZE(16x8),
    .tileNum = 0,
    .priority = 2,
    .paletteNum = 0,
};

static const struct OamData sOam_Cable =
{
    .y = 0,
    .affineMode = ST_OAM_AFFINE_DOUBLE,
    .objMode = ST_OAM_OBJ_NORMAL,
    .bpp = ST_OAM_4BPP,
    .shape = SPRITE_SHAPE(16x16),
    .x = 0,
    .size = SPRITE_SIZE(16x16),
    .tileNum = 0,
    .priority = 2,
    .paletteNum = 0,
};

static const struct SpriteTemplate sSpriteTemplates_CableCar[] =
{
    {
        .tileTag = TAG_CABLE_CAR,
        .paletteTag = TAG_CABLE_CAR,
        .oam = &sOam_CableCar,
        .callback = SpriteCB_CableCar,
    },
    {
        .tileTag = TAG_DOOR,
        .paletteTag = TAG_CABLE_CAR,
        .oam = &sOam_CableCarDoor,
        .callback = SpriteCB_CableCar,
    },
};

static const struct SpriteTemplate sSpriteTemplate_Cable =
{
    .tileTag = TAG_CABLE,
    .paletteTag = TAG_CABLE_CAR,
    .oam = &sOam_Cable,
    .callback = SpriteCB_Cable,
};

static const struct OamData sOam_Tear =
{
    .shape = SPRITE_SHAPE(64x64),
    .size = SPRITE_SIZE(64x64),
    .priority = 3, // In front of the sky, behind the jungle
};

static const struct OamData sOam_Spray =
{
    .shape = SPRITE_SHAPE(8x8),
    .size = SPRITE_SIZE(8x8),
    .priority = 1,
};

static const struct OamData sOam_Mist =
{
    .objMode = ST_OAM_OBJ_BLEND,
    .shape = SPRITE_SHAPE(64x32),
    .size = SPRITE_SIZE(64x32),
    .priority = 2,
};

#define TEAR_ANIM(n) static const union AnimCmd sAnim_Tear##n[] = { ANIMCMD_FRAME((n) * 64, 1), ANIMCMD_END }
TEAR_ANIM(0);
TEAR_ANIM(1);
TEAR_ANIM(2);
TEAR_ANIM(3);
TEAR_ANIM(4);
TEAR_ANIM(5);

static const union AnimCmd *const sAnims_Tear[] =
{
    sAnim_Tear0, sAnim_Tear1, sAnim_Tear2, sAnim_Tear3, sAnim_Tear4, sAnim_Tear5,
};

static const union AnimCmd sAnim_Drop[] =
{
    ANIMCMD_FRAME(0, 12),
    ANIMCMD_FRAME(1, 12),
    ANIMCMD_JUMP(0),
};

static const union AnimCmd sAnim_Petal[] =
{
    ANIMCMD_FRAME(2, 14),
    ANIMCMD_FRAME(3, 14),
    ANIMCMD_FRAME(2, 14, .hFlip = TRUE),
    ANIMCMD_FRAME(3, 14, .hFlip = TRUE),
    ANIMCMD_JUMP(0),
};

static const union AnimCmd *const sAnims_Spray[] =
{
    sAnim_Drop,
    sAnim_Petal,
};

static const struct SpriteTemplate sSpriteTemplate_Tear =
{
    .tileTag = TAG_TEAR,
    .paletteTag = TAG_TEAR,
    .oam = &sOam_Tear,
    .anims = sAnims_Tear,
    .callback = SpriteCB_Tear,
};

static const struct SpriteTemplate sSpriteTemplate_Spray =
{
    .tileTag = TAG_SPRAY,
    .paletteTag = TAG_SPRAY,
    .oam = &sOam_Spray,
    .anims = sAnims_Spray,
    .callback = SpriteCB_Drift,
};

static const struct SpriteTemplate sSpriteTemplate_Mist =
{
    .tileTag = TAG_MIST,
    .paletteTag = TAG_SPRAY,
    .oam = &sOam_Mist,
    .callback = SpriteCB_Mist,
};

// The tear flickers once, opens, holds, and closes. Times count from TEAR_TIME.
static const struct { u8 time; u8 frame; } sTearFrames[] =
{
    {  0, 0}, { 5, 1}, {10, 0}, {24, 1}, {28, 2}, {32, 3}, {36, 4}, {44, 5}, {52, 4}, {60, 5}, {68, 4},
    { 76, 5}, {84, 4}, {92, 5}, {100, 4}, {108, 5}, {116, 3}, {121, 2}, {126, 1}, {131, 0}, {138, 0xFF},
};

// What comes out of it. Speed in 1/16 pixel a frame, size in 1/256.
struct Flyer
{
    u8 delay;
    s8 xSpeed;
    s8 ySpeed;
    u8 bob;
    u16 size;
};

// Up: an older world, where the mountain burns and AERODACTYL never died out.
// Down: a snowed-in one, far to the north and years ahead, and its DRIFLOON.
static const struct Flyer sFlyers[2][NUM_FLYERS] =
{
    {
        {38, -29, -3, 2, 256},
        {50, -24, 11, 2, 200},
        {58,  25,  6, 2, 236},
        {70, -30, -9, 2, 220},
        {86, -21,  4, 2, 160},
    },
    {
        {38, -12,  3, 4, 256},
        {52,  -9, -4, 5, 210},
        {66,   9,  8, 4, 240},
        {78, -13,  9, 5, 230},
        {94,  -8,  2, 4, 180},
    },
};

static void Task_LoadCableCar(u8 taskId)
{
    if (!gPaletteFade.active)
    {
        SetMainCallback2(CB2_LoadCableCar);
        DestroyTask(taskId);
    }
}

void CableCar(void)
{
    LockPlayerFieldControls();
    CreateTask(Task_LoadCableCar, 1);
    BeginNormalPaletteFade(PALETTES_ALL, 0, 0, 16, RGB_BLACK);
}

static void CB2_LoadCableCar(void)
{
    u16 imebak;
    u8 i = 0;
    u32 sizeOut = 0;

    switch (gMain.state)
    {
    case 0:
    default:
        SetVBlankCallback(NULL);
        SetBgRegs(FALSE);
        ScanlineEffect_Stop();
        DmaFillLarge16(3, 0, (void *)VRAM, VRAM_SIZE, 0x1000);
        DmaFill32Defvars(3, 0, (void *)OAM, OAM_SIZE);
        DmaFill16Defvars(3, 0, (void *)PLTT, PLTT_SIZE);
        sCableCar = AllocZeroed(sizeof(*sCableCar));
        gMain.state++;
        break;
    case 1:
        ResetSpriteData();
        ResetTasks();
        FreeAllSpritePalettes();
        ResetPaletteFade();
        ResetTempTileDataBuffers();
        StartWeather();
        for (i = 0; i < NUM_ASH_SPRITES; i++)
            gWeatherPtr->sprites.s2.ashSprites[i] = NULL;

        InitMapMusic();
        ResetMapMusic();
        ResetBgsAndClearDma3BusyFlags(0);
        InitBgsFromTemplates(0, sBgTemplates, ARRAY_COUNT(sBgTemplates));
        SetBgTilemapBuffer(0, sCableCar->bgTilemapBuffers[0]);
        SetBgTilemapBuffer(1, sCableCar->bgTilemapBuffers[1]);
        SetBgTilemapBuffer(2, sCableCar->bgTilemapBuffers[2]);
        SetBgTilemapBuffer(3, sCableCar->bgTilemapBuffers[3]);
        gSpriteCoordOffsetX = gSpriteCoordOffsetY = 0;
        gMain.state++;
        break;
    case 2:
        for (i = 0; i < ARRAY_COUNT(sSpriteSheets) - 1; i++)
            LoadCompressedSpriteSheet(&sSpriteSheets[i]);

        LoadSpritePalettes(sSpritePalettes);
        sCableCar->groundTilemap = malloc_and_decompress(sGround_Tilemap, &sizeOut);
        sCableCar->treesTilemap = malloc_and_decompress(sTrees_Tilemap, &sizeOut);
        sCableCar->bgMountainsTilemap = malloc_and_decompress(sBgMountains_Tilemap, &sizeOut);
        sCableCar->pylonPoleTilemap = malloc_and_decompress(sPylonPole_Tilemap, &sizeOut);
        sCableCar->pylonTopTilemap = sPylonTop_Tilemap;
        DecompressAndCopyTileDataToVram(0, gCableCarBg_Gfx, 0, 0, 0);
        DecompressAndCopyTileDataToVram(2, sSky_Gfx, 0, 0, 0);
        gMain.state++;
        break;
    case 3:
        if (!FreeTempTileDataBuffersIfPossible())
        {
            LoadPalette(gCableCarBg_Pal, BG_PLTT_ID(0), BG_PLTT_SIZE);
            gMain.state++;
        }
        break;
    case 4:
        CreateCableCarSprites();
        RunTasks();
        gMain.state++;
        break;
    case 5:
        gMain.state++;
        break;
    case 6:
        CopyToBgTilemapBufferRect_ChangePalette(1, sCableCar->treesTilemap, 0, 17, 32, 15, 17);
        CopyToBgTilemapBufferRect_ChangePalette(2, sCableCar->bgMountainsTilemap, 0, 0, 30, SKY_MAP_HEIGHT, 17);
        CopyToBgTilemapBufferRect_ChangePalette(3, sCableCar->pylonTopTilemap, 0, 0, 5, 2, 17);
        CopyToBgTilemapBufferRect_ChangePalette(3, sCableCar->pylonPoleTilemap, 0, 2, 2, 20, 17);
        gMain.state++;
        break;
    case 7:
        InitGroundTilemapData(GOING_DOWN);
        DrawFirstGroundSegments();
        gMain.state++;
        break;
    case 8:
        BeginNormalPaletteFade(PALETTES_ALL, 3, 16, 0, RGB_BLACK);
        FadeInNewBGM(MUS_CABLE_CAR, 1);
        SetBgRegs(TRUE);
        gMain.state++;
        break;
    case 9:
        imebak = REG_IME;
        REG_IME = 0;
        REG_IE |= INTR_FLAG_VBLANK;
        REG_IME = imebak;
        SetVBlankCallback(VBlankCB_CableCar);
        SetMainCallback2(CB2_CableCar);
        CreateTask(Task_CableCar, 0);
        if (!GOING_DOWN)
            sCableCar->bgTaskId = CreateTask(Task_AnimateBgGoingUp, 1);
        else
            sCableCar->bgTaskId = CreateTask(Task_AnimateBgGoingDown, 1);
        break;
    }
}

static void CB2_CableCar(void)
{
    RunTasks();
    AnimateSprites();
    BuildOamBuffer();
    UpdatePaletteFade();
    MapMusicMain();
}

static void CB2_EndCableCar(void)
{
    u8 i = 0;

    HideBg(0);
    HideBg(1);
    HideBg(2);
    HideBg(3);
    SetBgRegs(FALSE);
    gSpriteCoordOffsetX = 0;
    SetCurrentAndNextWeatherNoDelay(WEATHER_NONE);
    for (i = 0; i < NUM_ASH_SPRITES; i++)
        gWeatherPtr->sprites.s2.ashSprites[i] = NULL;

    ResetTasks();
    ResetSpriteData();
    ResetPaletteFade();
    UnsetBgTilemapBuffer(0);
    UnsetBgTilemapBuffer(1);
    UnsetBgTilemapBuffer(2);
    UnsetBgTilemapBuffer(3);
    ResetBgsAndClearDma3BusyFlags(0);
    sCableCar->pylonTopTilemap = NULL;
    FREE_AND_SET_NULL(sCableCar->pylonPoleTilemap);
    FREE_AND_SET_NULL(sCableCar->bgMountainsTilemap);
    FREE_AND_SET_NULL(sCableCar->treesTilemap);
    FREE_AND_SET_NULL(sCableCar->groundTilemap);
    FREE_AND_SET_NULL(sCableCar);
    DmaFillLarge16(3, 0, (void *)VRAM, VRAM_SIZE, 0x1000);
    DmaFill32Defvars(3, 0, (void *)OAM, OAM_SIZE);
    DmaFill16Defvars(3, 0, (void *)PLTT, PLTT_SIZE);
    WarpIntoMap();
    gFieldCallback = NULL;
    SetMainCallback2(CB2_LoadMap);
}

static void SetCyclingColor(u32 index, u32 color)
{
    gPlttBufferUnfaded[index] = color;
    if (!gPaletteFade.active)
        gPlttBufferFaded[index] = color;
}

static void AnimateWaterAndCrack(void)
{
    u32 i, j;

    if ((sCableCar->timer % 4) == 0)
    {
        u32 step = sCableCar->timer / 4;

        for (i = 0; i < ARRAY_COUNT(sWaterPalettes); i++)
        {
            for (j = 0; j < NUM_WATER_COLORS; j++)
                SetCyclingColor(BG_PLTT_ID(sWaterPalettes[i]) + 1 + j, sWaterColors[(j + step) % NUM_WATER_COLORS]);
        }
    }

    if ((sCableCar->timer % 32) == 0)
    {
        for (i = 0; i < ARRAY_COUNT(sCrackColors[0]); i++)
            SetCyclingColor(BG_PLTT_ID(CRACK_PALETTE) + 1 + i, sCrackColors[(sCableCar->timer / 32) % 2][i]);
    }
}

static void Task_CableCar(u8 taskId)
{
    sCableCar->timer++;
    AnimateWaterAndCrack();
    switch (sCableCar->state)
    {
    case 0:
        // Wait to fade out
        if (sCableCar->timer == RIDE_FRAMES)
        {
            sCableCar->state = 1;
            BeginNormalPaletteFade(PALETTES_ALL, 3, 0, 16, RGB_BLACK);
            FadeOutBGM(4);
        }
        break;
    case 1:
        // Wait for fade out
        if (!gPaletteFade.active)
            sCableCar->state = STATE_END;
        break;
    case STATE_END:
        SetVBlankCallback(NULL);
        DestroyTask(taskId);
        DestroyTask(sCableCar->bgTaskId);
        SetMainCallback2(CB2_EndCableCar);
        break;
    }
}

static void Task_AnimateBgGoingUp(u8 taskId)
{
    if (sCableCar->state != STATE_END)
    {
        sCableCar->bg3HorizontalOffset--;
        if ((sCableCar->timer % 2) == 0)
            sCableCar->bg3VerticalOffset--;

        if ((sCableCar->timer % 8) == 0)
        {
            sCableCar->bg1HorizontalOffset--;
            sCableCar->bg1VerticalOffset--;
        }
        if ((sCableCar->timer % SKY_SCROLL_FRAMES) == 0 && sCableCar->bg2VerticalOffset != 0)
            sCableCar->bg2VerticalOffset--;

        switch (sCableCar->bg3HorizontalOffset)
        {
        case 175:
            FillBgTilemapBufferRect(3, 0, 0, 22, 2, 10, 17);
            break;
        case 40:
            FillBgTilemapBufferRect(3, 0, 3, 0, 2, 2, 17);
            break;
        case 32:
            FillBgTilemapBufferRect(3, 0, 2, 0, 1, 2, 17);
            break;
        case 16:
            CopyToBgTilemapBufferRect_ChangePalette(3, sCableCar->pylonTopTilemap, 0, 0, 5,  2, 17);
            CopyToBgTilemapBufferRect_ChangePalette(3, sCableCar->pylonPoleTilemap, 0, 2, 2, 30, 17);
            sCableCar->bg3VerticalOffset = 64;
            break;
        }
    }

    AnimateGroundGoingUp();
}

static void Task_AnimateBgGoingDown(u8 taskId)
{
    if (sCableCar->state != STATE_END)
    {
        sCableCar->bg3HorizontalOffset++;
        if ((sCableCar->timer % 2) == 0)
            sCableCar->bg3VerticalOffset++;

        if ((sCableCar->timer % 8) == 0)
        {
            sCableCar->bg1HorizontalOffset++;
            sCableCar->bg1VerticalOffset++;
        }
        if ((sCableCar->timer % SKY_SCROLL_FRAMES) == 0 && sCableCar->bg2VerticalOffset < SKY_SCROLL)
            sCableCar->bg2VerticalOffset++;

        switch (sCableCar->bg3HorizontalOffset)
        {
        case 176:
            CopyToBgTilemapBufferRect_ChangePalette(3, sCableCar->pylonPoleTilemap, 0, 2, 2, 30, 17);
            break;
        case 16:
            FillBgTilemapBufferRect(3, 0, 2,  0, 3,  2, 17);
            FillBgTilemapBufferRect(3, 0, 0, 22, 2, 10, 17);
            sCableCar->bg3VerticalOffset = 192;
            break;
        case 32:
            FillBgTilemapBufferRect(3, sCableCar->pylonTopTilemap[2], 2, 0, 1, 1, 17);
            FillBgTilemapBufferRect(3, sCableCar->pylonTopTilemap[3], 3, 0, 1, 1, 17);
            FillBgTilemapBufferRect(3, sCableCar->pylonTopTilemap[7], 2, 1, 1, 1, 17);
            FillBgTilemapBufferRect(3, sCableCar->pylonTopTilemap[8], 3, 1, 1, 1, 17);
            break;
        case 40:
            FillBgTilemapBufferRect(3, sCableCar->pylonTopTilemap[4], 4, 0, 1, 1, 17);
            FillBgTilemapBufferRect(3, sCableCar->pylonTopTilemap[9], 4, 1, 1, 1, 17);
            break;
        }
    }

    AnimateGroundGoingDown();
}

static void VBlankCB_CableCar(void)
{
    CopyBgTilemapBufferToVram(0);
    CopyBgTilemapBufferToVram(3);
    SetGpuReg(REG_OFFSET_BG3HOFS, sCableCar->bg3HorizontalOffset);
    SetGpuReg(REG_OFFSET_BG3VOFS, sCableCar->bg3VerticalOffset);
    SetGpuReg(REG_OFFSET_BG2VOFS, sCableCar->bg2VerticalOffset);
    SetGpuReg(REG_OFFSET_BG1HOFS, sCableCar->bg1HorizontalOffset);
    SetGpuReg(REG_OFFSET_BG1VOFS, sCableCar->bg1VerticalOffset);
    SetGpuReg(REG_OFFSET_BG0HOFS, sCableCar->bg0HorizontalOffset);
    SetGpuReg(REG_OFFSET_BG0VOFS, sCableCar->bg0VerticalOffset);
    LoadOam();
    ProcessSpriteCopyRequests();
    TransferPlttBuffer();
}

static void SpriteCB_Cable(struct Sprite *sprite)
{

}

#define sXPos  data[0]
#define sYPos  data[1]

static void SpriteCB_CableCar(struct Sprite *sprite)
{
    if (sCableCar->state != STATE_END)
    {
        if (!GOING_DOWN)
        {
            sprite->x = sprite->sXPos - (u8)(0.14f * S16TOPOSFLOAT(sCableCar->timer));
            sprite->y = sprite->sYPos - (u8)(0.067f * S16TOPOSFLOAT(sCableCar->timer)) + sCableCar->sway;
        }
        else
        {
            sprite->x = sprite->sXPos + (u8)(0.14f * S16TOPOSFLOAT(sCableCar->timer));
            sprite->y = sprite->sYPos + (u8)(0.067f * S16TOPOSFLOAT(sCableCar->timer)) + sCableCar->sway;
        }
    }
}

#define sState data[2]
#define sTimer data[3]

static void SpriteCB_Player(struct Sprite *sprite)
{
    if (sCableCar->state != STATE_END)
    {
        // Move along with cable car
        if (!GOING_DOWN)
        {
            sprite->x = sprite->sXPos - (u8)(0.14f * S16TOPOSFLOAT(sCableCar->timer));
            sprite->y = sprite->sYPos - (u8)(0.067f * S16TOPOSFLOAT(sCableCar->timer)) + sCableCar->sway;
        }
        else
        {
            sprite->x = sprite->sXPos + (u8)(0.14f * S16TOPOSFLOAT(sCableCar->timer));
            sprite->y = sprite->sYPos + (u8)(0.067f * S16TOPOSFLOAT(sCableCar->timer)) + sCableCar->sway;
        }

        // Bounce up and down
        switch (sprite->sState)
        {
        case 0:
            sprite->y2 = 17;
            if (sprite->sTimer++ > 9)
            {
                sprite->sTimer = 0;
                sprite->sState++;
            }
            break;
        default:
            sprite->y2 = 16;
            if (sprite->sTimer++ > 9)
            {
                sprite->sTimer = 0;
                sprite->sState = 0;
            }
            break;
        }
    }
}

#undef sState
#undef sTimer

#define sTimer      data[0]
#define sSameDir    data[1] // Whether or not the hiker is headed the same dir as the Cable Car
#define sDelay      data[2]

static void SpriteCB_HikerGoingUp(struct Sprite *sprite)
{
    if (sprite->sTimer == 0)
    {
        sprite->x += 2 * sprite->centerToCornerVecX;
        sprite->y += 16 + sprite->centerToCornerVecY;
    }

    if (++sprite->sTimer >= sprite->sDelay)
    {
        switch (sprite->sSameDir)
        {
        case FALSE:
            sprite->x++;
            if ((sprite->sTimer % 4) == 0)
                sprite->y++;
            break;
        case TRUE:
            // Hiker moves slower if travelling with the Cable Car
            if ((sprite->sTimer % 2) != 0)
            {
                sprite->x++;
                if ((sprite->x % 4) == 0)
                    sprite->y++;
            }
            break;
        }

        if (sprite->y > DISPLAY_HEIGHT)
            DestroySprite(sprite);
    }
}

static void SpriteCB_HikerGoingDown(struct Sprite *sprite)
{
    if (sprite->sTimer == 0)
        sprite->y += 16 + sprite->centerToCornerVecY;

    if (++sprite->sTimer >= sprite->sDelay)
    {
        switch (sprite->sSameDir)
        {
        case FALSE:
            sprite->x--;
            if ((sprite->sTimer % 4) == 0)
                sprite->y--;
            break;
        case TRUE:
            // Hiker moves slower if travelling with the Cable Car
            if ((sprite->sTimer % 2) != 0)
            {
                sprite->x--;
                if ((sprite->x % 4) == 0)
                    sprite->y--;
            }
            break;
        }

        if (sprite->y < 80)
            DestroySprite(sprite);
    }
}

#undef sTimer

static void SetBgRegs(bool8 active)
{
    switch (active)
    {
    case FALSE:
    default:
        SetGpuReg(REG_OFFSET_WININ, 0);
        SetGpuReg(REG_OFFSET_WINOUT, 0);
        SetGpuReg(REG_OFFSET_WIN0H, 0);
        SetGpuReg(REG_OFFSET_WIN1H, 0);
        SetGpuReg(REG_OFFSET_WIN0V, 0);
        SetGpuReg(REG_OFFSET_WIN1V, 0);
        SetGpuReg(REG_OFFSET_DISPCNT, 0);
        SetGpuReg(REG_OFFSET_BG3CNT, 0);
        SetGpuReg(REG_OFFSET_BG2CNT, 0);
        SetGpuReg(REG_OFFSET_BG1CNT, 0);
        SetGpuReg(REG_OFFSET_BG0CNT, 0);
        SetGpuReg(REG_OFFSET_BG3HOFS, 0);
        SetGpuReg(REG_OFFSET_BG3VOFS, 0);
        SetGpuReg(REG_OFFSET_BG2HOFS, 0);
        SetGpuReg(REG_OFFSET_BG2VOFS, 0);
        SetGpuReg(REG_OFFSET_BG1HOFS, 0);
        SetGpuReg(REG_OFFSET_BG1VOFS, 0);
        SetGpuReg(REG_OFFSET_BG0HOFS, 0);
        SetGpuReg(REG_OFFSET_BG0VOFS, 0);
        SetGpuReg(REG_OFFSET_BLDCNT, 0);
        SetGpuReg(REG_OFFSET_BLDALPHA, 0);
        break;
    case TRUE:
        SetGpuReg(REG_OFFSET_WININ, 0);
        SetGpuReg(REG_OFFSET_WINOUT, 0);
        SetGpuReg(REG_OFFSET_WIN0H, 0);
        SetGpuReg(REG_OFFSET_WIN1H, 0);
        SetGpuReg(REG_OFFSET_WIN0V, 0);
        SetGpuReg(REG_OFFSET_WIN1V, 0);
        if (!GOING_DOWN)
        {
            sCableCar->bg3HorizontalOffset = 176;
            sCableCar->bg3VerticalOffset = 16;
            sCableCar->bg1HorizontalOffset = 0;
            sCableCar->bg1VerticalOffset = 80;
            sCableCar->bg2VerticalOffset = SKY_SCROLL;
            sCableCar->bg0VerticalOffset = 0;
            sCableCar->bg0VerticalOffset = 0;
        }
        else
        {
            sCableCar->bg3HorizontalOffset = 96;
            sCableCar->bg3VerticalOffset = 232;
            sCableCar->bg1HorizontalOffset = 0;
            sCableCar->bg1VerticalOffset = 4;
            sCableCar->bg2VerticalOffset = 0;
            sCableCar->bg0VerticalOffset = 0;
            sCableCar->bg0VerticalOffset = 0;
        }

        SetGpuReg(REG_OFFSET_BG3HOFS, sCableCar->bg3HorizontalOffset);
        SetGpuReg(REG_OFFSET_BG3VOFS, sCableCar->bg3VerticalOffset);
        SetGpuReg(REG_OFFSET_BG2HOFS, 0);
        SetGpuReg(REG_OFFSET_BG2VOFS, sCableCar->bg2VerticalOffset);
        SetGpuReg(REG_OFFSET_BG1HOFS, sCableCar->bg1HorizontalOffset);
        SetGpuReg(REG_OFFSET_BG1VOFS, sCableCar->bg1VerticalOffset);
        SetGpuReg(REG_OFFSET_BG0HOFS, sCableCar->bg0HorizontalOffset);
        SetGpuReg(REG_OFFSET_BG0VOFS, sCableCar->bg0VerticalOffset);
        SetGpuReg(REG_OFFSET_DISPCNT, DISPCNT_OBJ_ON | DISPCNT_OBJ_1D_MAP);
        CopyBgTilemapBufferToVram(1);
        CopyBgTilemapBufferToVram(2);
        ShowBg(0);
        ShowBg(1);
        ShowBg(2);
        ShowBg(3);
        SetGpuReg(REG_OFFSET_BLDCNT, BLDCNT_TGT2_ALL);
        SetGpuReg(REG_OFFSET_BLDALPHA, BLDALPHA_BLEND(9, 9));
        break;
    }
}

#define sTimer data[0]
#define sIndex data[1]
#define sStep  data[2]

static u32 GetTearTime(void)
{
    return GOING_DOWN ? TEAR_TIME_DOWN : TEAR_TIME_UP;
}

static void SpriteCB_Tear(struct Sprite *sprite)
{
    static const s8 sSway[] = {-1, -2, -1, 1, 2, 1, -1, -1, 1, 1, 0};
    u32 start = GetTearTime();

    if (sCableCar->state == STATE_END)
        return;

    sprite->y = TEAR_Y - sCableCar->bg2VerticalOffset;
    if (sCableCar->timer < start)
        return;

    if (sprite->sTimer == 0)
        PlaySE(SE_THUNDER);
    else if (sprite->sTimer == 28)
        PlaySE(SE_M_TELEPORT);
    else if (sprite->sTimer == 46)
        PlayCry_Normal(GOING_DOWN ? SPECIES_DRIFLOON : SPECIES_AERODACTYL, 0);

    if (sprite->sTimer / 3 < ARRAY_COUNT(sSway))
        sCableCar->sway = sSway[sprite->sTimer / 3];

    if (sprite->sStep < ARRAY_COUNT(sTearFrames) && sprite->sTimer >= sTearFrames[sprite->sStep].time)
    {
        u32 frame = sTearFrames[sprite->sStep++].frame;

        sprite->invisible = (frame == 0xFF);
        if (!sprite->invisible)
            StartSpriteAnim(sprite, frame);
    }
    sprite->sTimer++;
}

// Grows out of the tear and crosses the sky
static void SpriteCB_Flyer(struct Sprite *sprite)
{
    const struct Flyer *flyer = &sFlyers[GOING_DOWN][sprite->sIndex];
    s32 t = sCableCar->timer - GetTearTime() - flyer->delay;
    s32 size, scale;

    if (sCableCar->state == STATE_END || t < 0 || sprite->sTimer)
        return;

    size = min(flyer->size, 48 + t * 6);
    scale = 0x10000 / size;
    SetOamMatrix(sprite->oam.matrixNum, flyer->xSpeed > 0 ? -scale : scale, 0, 0, scale);
    sprite->x = TEAR_X + ((flyer->xSpeed * t) >> 4);
    sprite->y = TEAR_Y + 2 - sCableCar->bg2VerticalOffset + ((flyer->ySpeed * t) >> 4) + ((gSineTable[(t * 3) & 0xFF] * flyer->bob) >> 8);
    sprite->invisible = FALSE;
    if (sprite->x < -24 || sprite->x > DISPLAY_WIDTH + 24)
    {
        sprite->invisible = TRUE;
        sprite->sTimer = TRUE; // Gone
    }
}

// Petals all the way, spray from the falls near the top
static void SpriteCB_Drift(struct Sprite *sprite)
{
    s32 i = sprite->sIndex;
    s32 t = sCableCar->timer;
    s32 speed = 10 + (i * 5) % 7;
    s32 x = i * 53 + ((GOING_DOWN ? -t : t) * speed) / 16;
    s32 y = i * 37 + (t * (4 + i % 3)) / 16 + (gSineTable[(t * 2 + i * 40) & 0xFF] >> 6);

    if (sCableCar->state == STATE_END)
        return;

    sprite->x = (x & 0xFF) - 8;
    sprite->y = (y % 176) - 8;
    if (i >= NUM_DRIFT / 3)
    {
        bool32 nearTop = GOING_DOWN ? t < 250 : t > 330;

        // Only change off the screen's edge, so that no drop pops in or out
        if (sprite->x <= -4 || sprite->x >= DISPLAY_WIDTH + 4 || sprite->y <= -4 || (GOING_DOWN && t <= 1))
            sprite->invisible = !nearTop;
    }
}

static void SpriteCB_Mist(struct Sprite *sprite)
{
    static const s16 sStart[2][NUM_MIST] = {{-300, -400, -470}, {30, 130, 226}};
    static const u8 sY[NUM_MIST] = {96, 118, 84};
    s32 i = sprite->sIndex;

    if (sCableCar->state == STATE_END)
        return;

    if (GOING_DOWN)
        sprite->x = max(-40, sStart[1][i] - sCableCar->timer * (3 + i) / 6);
    else
        sprite->x = max(-40, sStart[0][i] + sCableCar->timer * (6 + i) / 6);
    sprite->y = sY[i] + (gSineTable[(sCableCar->timer + i * 80) & 0xFF] >> 7);
}

static void CreateTearAndDriftSprites(void)
{
    struct SpritePalette palette = {GOING_DOWN ? sTearSnow_Pal : sTearFire_Pal, TAG_TEAR};
    u32 species = GOING_DOWN ? SPECIES_DRIFLOON : SPECIES_AERODACTYL;
    u32 i, spriteId;

    LoadSpritePalette(&palette);
    spriteId = CreateSprite(&sSpriteTemplate_Tear, TEAR_X, TEAR_Y, 0x70);
    if (spriteId != MAX_SPRITES)
        gSprites[spriteId].invisible = TRUE;

    for (i = 0; i < NUM_FLYERS; i++)
    {
        u32 matrixNum;

        spriteId = CreateObjectGraphicsSprite(species + OBJ_EVENT_MON, SpriteCB_Flyer, TEAR_X, TEAR_Y, 0x69 + i);
        if (spriteId == MAX_SPRITES)
            continue;
        matrixNum = AllocOamMatrix();
        if (matrixNum == 0xFF)
        {
            DestroySprite(&gSprites[spriteId]);
            continue;
        }
        SetSubspriteTables(&gSprites[spriteId], NULL);
        gSprites[spriteId].subspriteMode = SUBSPRITES_OFF;
        gSprites[spriteId].oam.affineMode = ST_OAM_AFFINE_NORMAL;
        gSprites[spriteId].oam.matrixNum = matrixNum;
        gSprites[spriteId].affineAnims = gDummySpriteAffineAnimTable;
        gSprites[spriteId].affineAnimPaused = TRUE;
        gSprites[spriteId].oam.priority = 2;
        gSprites[spriteId].invisible = TRUE;
        gSprites[spriteId].sTimer = 0;
        gSprites[spriteId].sIndex = i;
        StartSpriteAnim(&gSprites[spriteId], ANIM_STD_GO_WEST);
    }

    for (i = 0; i < NUM_DRIFT; i++)
    {
        spriteId = CreateSprite(&sSpriteTemplate_Spray, 0, 0, 0x60);
        if (spriteId != MAX_SPRITES)
        {
            gSprites[spriteId].sIndex = i;
            gSprites[spriteId].invisible = (i >= NUM_DRIFT / 3) && !GOING_DOWN;
            StartSpriteAnim(&gSprites[spriteId], i < NUM_DRIFT / 3);
        }
    }

    for (i = 0; i < NUM_MIST; i++)
    {
        spriteId = CreateSprite(&sSpriteTemplate_Mist, -40, 0, 0x6F);
        if (spriteId != MAX_SPRITES)
            gSprites[spriteId].sIndex = i;
    }
}

#undef sTimer
#undef sIndex
#undef sStep

static void CreateCableCarSprites(void)
{
    u8 spriteId;
    u8 i;

    u16 playerGraphicsIds[2] = {
        [MALE]   = IS_FRLG ? OBJ_EVENT_GFX_RED_NORMAL : OBJ_EVENT_GFX_RIVAL_BRENDAN_NORMAL,
        [FEMALE] = IS_FRLG ? OBJ_EVENT_GFX_GREEN_NORMAL : OBJ_EVENT_GFX_RIVAL_MAY_NORMAL
    };
    u16 rval = Random();
    u16 hikerGraphicsIds[4] = {
        OBJ_EVENT_GFX_HIKER,
        OBJ_EVENT_GFX_CAMPER,
        OBJ_EVENT_GFX_PICNICKER,
        OBJ_EVENT_GFX_ZIGZAGOON_1
    };
    s16 hikerCoords[2][2] = {
        {   0,  80 }, // Going up
        { 240, 146 }  // Going down
    };
    u8 hikerMovementDelayTable[4] = { 0, 60, 120, 170};
    void (*hikerCallbacks[2])(struct Sprite *) = {
        SpriteCB_HikerGoingUp,
        SpriteCB_HikerGoingDown
    };

    switch (GOING_DOWN)
    {
    case FALSE:
    default:
        // Create player sprite
        spriteId = CreateObjectGraphicsSprite(playerGraphicsIds[gSaveBlock2Ptr->playerGender], SpriteCB_Player, 200, 73, 102);
        if (spriteId != MAX_SPRITES)
        {
            gSprites[spriteId].oam.priority = 2;
            gSprites[spriteId].x2 = 8;
            gSprites[spriteId].y2 = 16;
            gSprites[spriteId].sXPos = 200;
            gSprites[spriteId].sYPos = 73;
        }
        // Create car sprite
        spriteId = CreateSprite(&sSpriteTemplates_CableCar[0], 176, 43, 0x67);
        gSprites[spriteId].x2 = gSprites[spriteId].y2 = 32;
        gSprites[spriteId].sXPos = 176;
        gSprites[spriteId].sYPos = 43;
        // Create door sprite
        spriteId = CreateSprite(&sSpriteTemplates_CableCar[1], 200, 99, 0x65);
        gSprites[spriteId].x2 = 8;
        gSprites[spriteId].y2 = 4;
        gSprites[spriteId].sXPos = 200;
        gSprites[spriteId].sYPos = 99;
        break;
    case TRUE:
        // Create player sprite
        spriteId = CreateObjectGraphicsSprite(playerGraphicsIds[gSaveBlock2Ptr->playerGender], SpriteCB_Player, 128, 39, 102);
        if (spriteId != MAX_SPRITES)
        {
            gSprites[spriteId].oam.priority = 2;
            gSprites[spriteId].x2 = 8;
            gSprites[spriteId].y2 = 16;
            gSprites[spriteId].sXPos = 128;
            gSprites[spriteId].sYPos = 39;
        }
        // Create car sprite
        spriteId = CreateSprite(&sSpriteTemplates_CableCar[0], 104, 9, 0x67);
        gSprites[spriteId].x2 = gSprites[spriteId].y2 = 32;
        gSprites[spriteId].sXPos = 104;
        gSprites[spriteId].sYPos = 9;
        // Create door sprite
        spriteId = CreateSprite(&sSpriteTemplates_CableCar[1], 128, 65, 0x65);
        gSprites[spriteId].x2 = 8;
        gSprites[spriteId].y2 = 4;
        gSprites[spriteId].sXPos = 128;
        gSprites[spriteId].sYPos = 65;
        break;
    }
    SetCurrentAndNextWeatherNoDelay(WEATHER_SUNNY);
    CreateTearAndDriftSprites();

    for (i = 0; i < 9; i++)
    {
        spriteId = CreateSprite(&sSpriteTemplate_Cable, 16 * i + 96, 8 * i - 8, 0x68);
        gSprites[spriteId].x2 = 8;
        gSprites[spriteId].y2 = 8;
    }

    // 1/64 chance for an NPC to appear hiking on the ground below the Cable Car
    if ((rval % 64) == 0)
    {
        // BUGFIX: The - 1 in the below ARRAY_COUNT means the Zigzagoon is never used
#ifdef BUGFIX
        spriteId = CreateObjectGraphicsSprite(hikerGraphicsIds[rval % ARRAY_COUNT(hikerGraphicsIds)], hikerCallbacks[GOING_DOWN], hikerCoords[GOING_DOWN][0], hikerCoords[GOING_DOWN][1], 106);
#else
        spriteId = CreateObjectGraphicsSprite(hikerGraphicsIds[rval % (ARRAY_COUNT(hikerGraphicsIds) - 1)], hikerCallbacks[GOING_DOWN], hikerCoords[GOING_DOWN][0], hikerCoords[GOING_DOWN][1], 106);
#endif
        if (spriteId != MAX_SPRITES)
        {
            gSprites[spriteId].oam.priority = 2;
            gSprites[spriteId].x2 = -gSprites[spriteId].centerToCornerVecX;
            gSprites[spriteId].y2 = -gSprites[spriteId].centerToCornerVecY;

            // Randomly choose which direction the NPC is going
            if (!GOING_DOWN)
            {
                if (rval % 2)
                {
                    StartSpriteAnim(&gSprites[spriteId], ANIM_STD_GO_WEST);
                    gSprites[spriteId].sSameDir = TRUE;
                    gSprites[spriteId].y += 2;
                }
                else
                {
                    StartSpriteAnim(&gSprites[spriteId], ANIM_STD_GO_EAST);
                    gSprites[spriteId].sSameDir = FALSE;
                }
            }
            else
            {
                if (rval % 2)
                {
                    StartSpriteAnim(&gSprites[spriteId], ANIM_STD_GO_EAST);
                    gSprites[spriteId].sSameDir = TRUE;
                    gSprites[spriteId].y += 2;
                }
                else
                {
                    StartSpriteAnim(&gSprites[spriteId], ANIM_STD_GO_WEST);
                    gSprites[spriteId].sSameDir = FALSE;
                }
            }
            gSprites[spriteId].sDelay = hikerMovementDelayTable[rval % ARRAY_COUNT(hikerMovementDelayTable)];
        }
    }
}

// The slope is GROUND_SEGMENTS pieces that only fit together in order, each GROUND_COLS wide and 3 rows lower than the last
static const u16 *GetGroundSegment(u32 segment)
{
    return &sCableCar->groundTilemap[segment * GROUND_ROWS * GROUND_COLS];
}

static void DrawFirstGroundSegments(void)
{
    u32 i, row, col;
    u32 numRows = GOING_DOWN ? 32 : 21; // On the way up the map wraps: what hangs below the screen would come back at the top

    for (i = 0; i < GROUND_SEGMENTS; i++)
    {
        for (row = 0; row < GROUND_ROWS; row++)
        {
            for (col = 0; col < GROUND_COLS; col++)
            {
                u32 x = i * GROUND_COLS + col;
                u32 y = GROUND_TOP + i * 3 + row;

                if (x < 32 && y < numRows)
                    FillBgTilemapBufferRect(0, GetGroundSegment(i)[row * GROUND_COLS + col], x, y, 1, 1, 17);
            }
        }
    }
}

static void BufferNextGroundSegment(void)
{
    CpuCopy16(GetGroundSegment(sCableCar->groundTilemapOffset), sCableCar->groundTileBuffer, sizeof(sCableCar->groundTileBuffer));
    if (GOING_DOWN)
        sCableCar->groundTilemapOffset = (sCableCar->groundTilemapOffset + 1) % GROUND_SEGMENTS;
    else
        sCableCar->groundTilemapOffset = (sCableCar->groundTilemapOffset + GROUND_SEGMENTS - 1) % GROUND_SEGMENTS;
}

static void AnimateGroundGoingUp(void)
{
    sCableCar->groundTimer = (sCableCar->groundTimer + 1) % 96;
    sCableCar->bg0HorizontalOffset = sCableCar->groundXBase - sCableCar->groundXOffset;
    sCableCar->bg0VerticalOffset = sCableCar->groundYBase - sCableCar->groundYOffset;
    sCableCar->groundXOffset++;
    if ((sCableCar->groundXOffset % 4) == 0)
        sCableCar->groundYOffset++;

    if (sCableCar->groundXOffset > 16)
        DrawNextGroundSegmentGoingUp();
}

static void AnimateGroundGoingDown(void)
{
    sCableCar->groundTimer = (sCableCar->groundTimer + 1) % 96;
    sCableCar->bg0HorizontalOffset = sCableCar->groundXBase + sCableCar->groundXOffset;
    sCableCar->bg0VerticalOffset = sCableCar->groundYBase + sCableCar->groundYOffset;
    sCableCar->groundXOffset++;
    if ((sCableCar->groundXOffset % 4) == 0)
        sCableCar->groundYOffset++;

    if (sCableCar->groundXOffset > 16)
        DrawNextGroundSegmentGoingDown();
}

static void DrawNextGroundSegmentGoingUp(void)
{
    u8 i = 0;
    u8 groundX_Up = 0;
    u8 groundY_Up = 0;
    u8 groundSegmentY_Up = 0;

    sCableCar->groundXOffset = sCableCar->groundYOffset = 0;
    sCableCar->groundXBase = sCableCar->bg0HorizontalOffset;
    sCableCar->groundYBase = sCableCar->bg0VerticalOffset;
    sCableCar->groundSegmentXStart = (sCableCar->groundSegmentXStart + 30) % 32;
    sCableCar->groundTileIdx -= 2;
    groundSegmentY_Up = (sCableCar->groundSegmentYStart + 23) % 32;

    // Draw next segment
    for (i = 0; i < ARRAY_COUNT(sCableCar->groundTileBuffer); i++)
    {
        groundX_Up = sCableCar->groundSegmentXStart;
        groundY_Up = (groundSegmentY_Up + i) % 32;
        FillBgTilemapBufferRect(0, sCableCar->groundTileBuffer[i][sCableCar->groundTileIdx], groundX_Up, groundY_Up, 1, 1, 17);
        groundX_Up = (groundX_Up + 1) % 32;
        FillBgTilemapBufferRect(0, sCableCar->groundTileBuffer[i][sCableCar->groundTileIdx + 1], groundX_Up, groundY_Up, 1, 1, 17);
    }

    // Erase old segment
    groundX_Up = (sCableCar->groundSegmentXStart + 30) % 32;
    FillBgTilemapBufferRect(0, 0, groundX_Up, 0, 2, 32, 17);
    if (sCableCar->groundTileIdx == 0)
    {
        sCableCar->groundSegmentYStart = (sCableCar->groundSegmentYStart + 29) % 32;
        sCableCar->groundTileIdx = 12;
        BufferNextGroundSegment();
        groundX_Up = (sCableCar->groundSegmentYStart + GROUND_ROWS - 8) % 32;
        FillBgTilemapBufferRect(0, 0, 0, groundX_Up, 32, 9, 17);
    }
}

static void DrawNextGroundSegmentGoingDown(void)
{
    u8 i = 0;
    u8 groundX_Down = 0;
    u8 groundY_Down = 0;
    u8 groundSegmentY_Down = 0;

    sCableCar->groundXOffset = sCableCar->groundYOffset = 0;
    sCableCar->groundXBase = sCableCar->bg0HorizontalOffset;
    sCableCar->groundYBase = sCableCar->bg0VerticalOffset;
    sCableCar->groundSegmentXStart = (sCableCar->groundSegmentXStart + 2) % 32;
    sCableCar->groundTileIdx += 2;
    groundSegmentY_Down = sCableCar->groundSegmentYStart;

    // Draw next segment
    for (i = 0; i < ARRAY_COUNT(sCableCar->groundTileBuffer); i++)
    {
        groundX_Down = sCableCar->groundSegmentXStart;
        groundY_Down = (groundSegmentY_Down + i) % 32;
        FillBgTilemapBufferRect(0, sCableCar->groundTileBuffer[i][sCableCar->groundTileIdx], groundX_Down, groundY_Down, 1, 1, 17);
        groundX_Down = (groundX_Down + 1) % 32;
        FillBgTilemapBufferRect(0, sCableCar->groundTileBuffer[i][sCableCar->groundTileIdx + 1], groundX_Down, groundY_Down, 1, 1, 17);
    }

    // Erase old segment
    groundY_Down = (sCableCar->groundSegmentYStart + 23) % 32;
    FillBgTilemapBufferRect(0, 0, sCableCar->groundSegmentXStart, groundY_Down, 2, 9, 17);
    if (sCableCar->groundTileIdx == 10)
    {
        sCableCar->groundSegmentYStart = (sCableCar->groundSegmentYStart + 3) % 32;
        sCableCar->groundTileIdx = -2;
        BufferNextGroundSegment();
    }
}

static void InitGroundTilemapData(bool8 goingDown)
{
    switch (goingDown)
    {
    case FALSE:
    default:
        sCableCar->groundTilemapOffset = 2;
        sCableCar->groundSegmentXStart = 0;
        sCableCar->groundSegmentYStart = GROUND_TOP + 6;
        sCableCar->groundTileIdx = 12;
        BufferNextGroundSegment();
        DrawNextGroundSegmentGoingUp();
        break;
    case TRUE:
        sCableCar->groundTilemapOffset = 2;
        sCableCar->groundSegmentXStart = 28;
        sCableCar->groundSegmentYStart = GROUND_TOP + 6;
        sCableCar->groundTileIdx = 4;
        BufferNextGroundSegment();
        DrawNextGroundSegmentGoingDown();
        break;
    }

    sCableCar->groundTimer = 0;
}
