#include "global.h"
#include "config/interstellar_debug.h"
#include "util.h"
#include "berry_fix_program.h"
#include "bg.h"
#include "clear_save_data_menu.h"
#include "decompress.h"
#include "event_data.h"
#include "gpu_regs.h"
#include "graphics.h"
#include "intro.h"
#include "load_save.h"
#include "m4a.h"
#include "main.h"
#include "main_menu.h"
#include "malloc.h"
#include "menu.h"
#include "new_game.h"
#include "palette.h"
#include "quickstart.h"
#include "random.h"
#include "reset_rtc_screen.h"
#include "save.h"
#include "scanline_effect.h"
#include "sound.h"
#include "task.h"
#include "trig.h"
#include "constants/rgb.h"
#include "constants/songs.h"

#if IS_FRLG

enum TitleScreenScene
{
    TITLESCREENSCENE_INIT = 0,
    TITLESCREENSCENE_FLASHSPRITE,
    TITLESCREENSCENE_FADEIN,
    TITLESCREENSCENE_RUN,
    TITLESCREENSCENE_RESTART,
    TITLESCREENSCENE_CRY
};

#if   defined(FIRERED)
#define TITLE_SPECIES SPECIES_DEOXYS
#elif defined(LEAFGREEN)
#define TITLE_SPECIES SPECIES_VENUSAUR
#endif

static EWRAM_DATA u8 sTitleScreenTimerTaskId = 0;

static void ResetGpuRegs(void);
static void CB2_TitleScreenRun(void);
static void VBlankCB(void);
static void Task_TitleScreenTimer(u8 taskId);
static void Task_TitleScreenMain(u8 taskId);
static void SetTitleScreenScene(s16 *data, u8 sceneNum);
static void SetTitleScreenScene_Init(s16 *data);
static void SetTitleScreenScene_FlashSprite(s16 *data);
static void SetTitleScreenScene_FadeIn(s16 *data);
static void SetTitleScreenScene_Run(s16 *data);
static void SetGpuRegsForTitleScreenRun(void);
static void SetTitleScreenScene_Restart(s16 *data);
static void SetTitleScreenScene_Cry(s16 *data);
static void Task_TitleScreen_BlinkPressStart(u8 taskId);
static void SignalEndTitleScreenPaletteSomethingTask(void);
static void ScheduleStopScanlineEffect(void);
static void LoadMainTitleScreenPalsAndResetBgs(void);
static void CB2_FadeOutTransitionToSaveClearScreen(void);
static void CB2_FadeOutTransitionToResetRtcScreen(void);
static void CB2_FadeOutTransitionToBerryFix(void);
static void LoadSpriteGfxAndPals(void);
#if defined(FIRERED)
static void SpriteCallback_TitleScreenFlame(struct Sprite *sprite);
static void Task_FlameSpawner(u8 taskId);
static void StopTitleEffects(void);
#elif defined(LEAFGREEN)
static void Task_TitleScreen_SlideWin0(u8 taskId);
static void UpdateScanlineEffectRegBuffer(s16 y);
static void SpriteCallback_TitleScreenLeaf(struct Sprite *sprite);
static void Task_LeafSpawner(u8 taskId);
#endif
#if defined(LEAFGREEN)
static void TitleScreen_srand(u8 taskId, u8 field, u16 seed);
static u16 TitleScreen_rand(u8 taskId, u8 field);
static u32 CreateBlankSprite(void);
static void SetPalOnOrCreateBlankSprite(bool32 hasCreatedBlankSprite);
#endif
static u8 CreateSlashSprite(void);
static void DeactivateSlashSprite(u8 spriteId);
static bool32 IsSlashSpriteDeactivated(u8 spriteId);
static void SpriteCallback_Slash(struct Sprite *sprite);

#if defined(LEAFGREEN)
static const u8 sBorderBgTiles[] = INCGFX_U8("graphics/title_screen_frlg/border_bg.png", ".4bpp.smol");
static const u8 sBorderBgMap[] = INCBIN_U8("graphics/title_screen_frlg/leafgreen/border_bg.bin.smolTM");
#endif

#if defined(FIRERED)
static const u32 sSlash_Gfx[] = INCGFX_U32("graphics/title_screen_frlg/firered/title_glint.png", ".4bpp.smol");
#else
static const u32 sSlash_Gfx[] = INCGFX_U32("graphics/title_screen_frlg/slash.png", ".4bpp.smol");
#endif

#if defined(FIRERED)
static const u16 sFlames_Pal[] = INCGFX_U16("graphics/title_screen_frlg/firered/flames.png", ".gbapal");
// Interstellar: loaded raw (not smol) — see LoadSpriteGfxAndPals.
static const u32 sFlames_Gfx[] = INCGFX_U32("graphics/title_screen_frlg/firered/flames.png", ".4bpp");

// The title picture: three 8bpp layers that share one tile sheet and one
// 256-colour palette. All of it is written by one script, see title_palette.h.
static const u16 sTitle_Pal[] = INCGFX_U16("graphics/title_screen_frlg/firered/title.pal", ".gbapal");
static const u16 sTitle_Tiles[] = INCGFX_U16("graphics/title_screen_frlg/firered/title_tiles.png", ".8bpp"); // raw, too large for the smol temp buffer
static const u16 sTitleBack_Map[] = INCBIN_U16("graphics/title_screen_frlg/firered/title_back.bin");
static const u16 sTitleDeoxys_Map[] = INCBIN_U16("graphics/title_screen_frlg/firered/title_deoxys.bin");
static const u16 sTitleLogo_Map[] = INCBIN_U16("graphics/title_screen_frlg/firered/title_logo.bin");
static const u16 sPressStart_Pal[] = INCGFX_U16("graphics/title_screen_frlg/firered/title_press_start.png", ".gbapal");
static const u32 sPressStart_Gfx[] = INCGFX_U32("graphics/title_screen_frlg/firered/title_press_start.png", ".4bpp");

enum
{
    TITLE_BACKDROP,
    TITLE_SKY,
    TITLE_STAR,
    TITLE_VOID,
    TITLE_CRACK,
    TITLE_BODY,
    TITLE_OUTLINE,
    TITLE_HALO,
    TITLE_CRYSTAL,
    TITLE_LOGO,
};

#include "../graphics/title_screen_frlg/firered/title_palette.h"
#elif defined(LEAFGREEN)
static const u16 sLeaves_Pal[] = INCGFX_U16("graphics/title_screen_frlg/leafgreen/leaves.png", ".gbapal");
static const u32 sLeaves_Gfx[] = INCGFX_U32("graphics/title_screen_frlg/leafgreen/leaves.png", ".4bpp.smol");
static const u32 sStreak_Gfx[] = INCGFX_U32("graphics/title_screen_frlg/leafgreen/streak.png", ".4bpp.smol");
#endif

#ifdef FIRERED
const u16 gTitleScreen_Slash_Pal[] = INCGFX_U16("graphics/title_screen_frlg/firered/slash.pal", ".gbapal");
#endif

#ifdef LEAFGREEN
const u16 gGraphics_TitleScreen_GameTitleLogoPals[] = INCGFX_U16("graphics/title_screen_frlg/leafgreen/game_title_logo.pal", ".gbapal");
const u8 gGraphics_TitleScreen_GameTitleLogoTiles[] = INCGFX_U8("graphics/title_screen_frlg/leafgreen/game_title_logo.png", ".8bpp.smol");
const u8 gGraphics_TitleScreen_GameTitleLogoMap[] = INCBIN_U8("graphics/title_screen_frlg/leafgreen/game_title_logo.bin.smolTM");
const u16 gGraphics_TitleScreen_BoxArtMonPals[] = INCGFX_U16("graphics/title_screen_frlg/leafgreen/box_art_mon.pal", ".gbapal");
const u8 gGraphics_TitleScreen_BoxArtMonTiles[] = INCGFX_U8("graphics/title_screen_frlg/leafgreen/box_art_mon.png", ".4bpp.smol");
const u8 gGraphics_TitleScreen_BoxArtMonMap[] = INCBIN_U8("graphics/title_screen_frlg/leafgreen/box_art_mon.bin.smolTM");
const u16 gGraphics_TitleScreen_BackgroundPals[] = INCGFX_U16("graphics/title_screen_frlg/leafgreen/background.pal", ".gbapal");
const u8 gGraphics_TitleScreen_CopyrightPressStartTiles[] = INCGFX_U8("graphics/title_screen_frlg/copyright_press_start.png", ".4bpp.smol");
const u8 gGraphics_TitleScreen_CopyrightPressStartMap[] = INCBIN_U8("graphics/title_screen_frlg/copyright_press_start.bin.smolTM");
const u16 gTitleScreen_Slash_Pal[] = INCGFX_U16("graphics/title_screen_frlg/leafgreen/slash.pal", ".gbapal");
#endif

#if defined(LEAFGREEN)
const u32 gTitleScreen_BlankSprite_Tiles[] = INCGFX_U32("graphics/title_screen_frlg/blank_sprite.png", ".4bpp.smol");
#endif

static const struct OamData sOamData_FlameOrLeaf = {
    .objMode = ST_OAM_OBJ_NORMAL,
    .shape = ST_OAM_SQUARE,
    .size = ST_OAM_SIZE_1,
    .tileNum = 0,
    .priority = 0,
    .paletteNum = 0
};

#if defined(FIRERED)
static const union AnimCmd sSpriteAnim_Flame[] = {
    ANIMCMD_FRAME(0, 3),
    ANIMCMD_FRAME(4, 6),
    ANIMCMD_FRAME(8, 6),
    ANIMCMD_FRAME(12, 6),
    ANIMCMD_FRAME(16, 6),
    ANIMCMD_FRAME(20, 6),
    ANIMCMD_FRAME(24, 6),
    ANIMCMD_FRAME(28, 6),
    ANIMCMD_FRAME(32, 6),
    ANIMCMD_FRAME(36, 6),
    ANIMCMD_END
};

static const union AnimCmd sSpriteAnim_Flame_Unused[] = {
    ANIMCMD_FRAME(24, 6),
    ANIMCMD_FRAME(28, 6),
    ANIMCMD_FRAME(32, 6),
    ANIMCMD_FRAME(36, 6),
    ANIMCMD_END
};

static const union AnimCmd *const sSpriteAnim_FlameOrLeaf[] = {
    sSpriteAnim_Flame,
    sSpriteAnim_Flame_Unused,
};

#elif defined(LEAFGREEN)
static const union AnimCmd sSpriteAnim_Leaf[] = {
    ANIMCMD_FRAME(0, 8),
    ANIMCMD_FRAME(4, 8),
    ANIMCMD_FRAME(8, 8),
    ANIMCMD_FRAME(12, 8),
    ANIMCMD_FRAME(16, 8),
    ANIMCMD_FRAME(20, 8),
    ANIMCMD_FRAME(24, 8),
    ANIMCMD_FRAME(28, 8),
    ANIMCMD_FRAME(32, 8),
    ANIMCMD_FRAME(36, 8),
    ANIMCMD_FRAME(40, 8),
    ANIMCMD_JUMP(0)
};

static const union AnimCmd *const sSpriteAnim_FlameOrLeaf[] = {
    sSpriteAnim_Leaf
};
#endif

enum {
    TILE_TAG_FLAME_OR_LEAF,
    TILE_TAG_BLANK_OR_STREAK,
    TILE_TAG_BLANK,
    TILE_TAG_SLASH,
    TILE_TAG_STARS = 0x4500,
    TILE_TAG_PRESS_START,
};

enum {
    PAL_TAG_DEFAULT,
    PAL_TAG_UNUSED,
    PAL_TAG_SLASH,
    PAL_TAG_STARS = 0x4501,
    PAL_TAG_PRESS_START,
};

#if defined(LEAFGREEN)
static const struct SpriteTemplate sSpriteTemplate_FlameOrLeaf = {
    .tileTag = TILE_TAG_FLAME_OR_LEAF,
    .paletteTag = PAL_TAG_DEFAULT,
    .oam = &sOamData_FlameOrLeaf,
    .anims = sSpriteAnim_FlameOrLeaf,
    .images = NULL,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = SpriteCallbackDummy
};

static const struct OamData sOamData_Streak = {
    .shape = SPRITE_SHAPE(32x16),
    .size = SPRITE_SIZE(32x16),
    .priority = 3
};

static const struct SpriteTemplate sSpriteTemplate_Streak = {
    .tileTag = TILE_TAG_BLANK_OR_STREAK,
    .paletteTag = PAL_TAG_DEFAULT,
    .oam = &sOamData_Streak,
    .anims = gDummySpriteAnimTable,
    .images = NULL,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = SpriteCallbackDummy
};

static const struct OamData sOamData_BlankSprite = {
    .objMode = ST_OAM_OBJ_NORMAL,
    .shape = ST_OAM_V_RECTANGLE,
    .size = ST_OAM_SIZE_3,
    .tileNum = 0,
    .priority = 0,
    .paletteNum = 0
};

static const struct SpriteTemplate sSpriteTemplate_BlankSprite = {
    .tileTag = TILE_TAG_BLANK,
    .paletteTag = PAL_TAG_SLASH,
    .oam = &sOamData_BlankSprite,
    .anims = gDummySpriteAnimTable,
    .images = NULL,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = SpriteCallbackDummy
};
#endif

static const struct OamData sOamData_SlashSprite = {
    .objMode = ST_OAM_OBJ_WINDOW,
    .shape = ST_OAM_SQUARE,
    .size = ST_OAM_SIZE_3,
    .tileNum = 0,
    .priority = 0,
    .paletteNum = 0
};

static const struct SpriteTemplate sSlashSpriteTemplate = {
    .tileTag = TILE_TAG_SLASH,
    .paletteTag = PAL_TAG_SLASH,
    .oam = &sOamData_SlashSprite,
    .anims = gDummySpriteAnimTable,
    .images = NULL,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = SpriteCallbackDummy
};

#if defined(FIRERED)
// All three layers read the same tile sheet (charblock 0 up to the maps).
static const struct BgTemplate sBgTemplates[] = {
    {
        .bg = 1, // logo
        .charBaseIndex = 0,
        .mapBaseIndex = 29,
        .screenSize = 0,
        .paletteMode = 1,
        .priority = 2,
        .baseTile = 0
    }, {
        .bg = 2, // DEOXYS
        .charBaseIndex = 0,
        .mapBaseIndex = 30,
        .screenSize = 0,
        .paletteMode = 1,
        .priority = 1,
        .baseTile = 0
    }, {
        .bg = 3, // the four regions, the broken sky, the cracks
        .charBaseIndex = 0,
        .mapBaseIndex = 31,
        .screenSize = 0,
        .paletteMode = 1,
        .priority = 3,
        .baseTile = 0
    }
};
#else
static const struct BgTemplate sBgTemplates[] = {
    {
        .bg = 0,
        .charBaseIndex = 0,
        .mapBaseIndex = 31,
        .screenSize = 0,
        .paletteMode = 1, // 8bpp
        .priority = 0,
        .baseTile = 0
    }, {
        .bg = 1,
        .charBaseIndex = 3,
        .mapBaseIndex = 30,
        .screenSize = 0,
        .paletteMode = 0, // 4bpp
        .priority = 1,
        .baseTile = 0
    }, {
        .bg = 2,
        .charBaseIndex = 3,
        .mapBaseIndex = 29,
        .screenSize = 0,
        .paletteMode = 0, // 4bpp
        .priority = 2,
        .baseTile = 0
    }, {
        .bg = 3,
        .charBaseIndex = 3,
        .mapBaseIndex = 28,
        .screenSize = 0,
        .paletteMode = 0, // 4bpp
        .priority = 3,
        .baseTile = 0
    }
};
#endif

static void (*const sSceneFuncs[])(s16 *data) = {
    [TITLESCREENSCENE_INIT]        = SetTitleScreenScene_Init,
    [TITLESCREENSCENE_FLASHSPRITE] = SetTitleScreenScene_FlashSprite,
    [TITLESCREENSCENE_FADEIN]      = SetTitleScreenScene_FadeIn,
    [TITLESCREENSCENE_RUN]         = SetTitleScreenScene_Run,
    [TITLESCREENSCENE_RESTART]     = SetTitleScreenScene_Restart,
    [TITLESCREENSCENE_CRY]         = SetTitleScreenScene_Cry
};

#if defined(FIRERED)
static const struct CompressedSpriteSheet sSpriteSheets[] = {
    {sSlash_Gfx, 0x800, TILE_TAG_SLASH}
};

// The twinkling stars and PRESS START, loaded raw.
static const struct SpriteSheet sFlamesSheetRaw = {
    (const u8 *)sFlames_Gfx, 0x500, TILE_TAG_STARS
};

static const struct SpritePalette sStarsPalRaw = {
    sFlames_Pal, PAL_TAG_STARS
};

static const struct SpriteSheet sPressStartSheet = {
    (const u8 *)sPressStart_Gfx, 0x300, TILE_TAG_PRESS_START
};

static const struct SpritePalette sPressStartPal = {
    sPressStart_Pal, PAL_TAG_PRESS_START
};

// Behind DEOXYS and the logo, in front of the sky.
static const struct OamData sOamData_Star = {
    .shape = SPRITE_SHAPE(16x16),
    .size = SPRITE_SIZE(16x16),
    .priority = 3,
};

static const struct SpriteTemplate sSpriteTemplate_Star = {
    .tileTag = TILE_TAG_STARS,
    .paletteTag = PAL_TAG_STARS,
    .oam = &sOamData_Star,
    .anims = sSpriteAnim_FlameOrLeaf,
    .images = NULL,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = SpriteCallbackDummy
};

static const struct OamData sOamData_PressStart = {
    .shape = SPRITE_SHAPE(32x16),
    .size = SPRITE_SIZE(32x16),
    .priority = 0,
};

static const union AnimCmd sSpriteAnim_PressStart0[] = {ANIMCMD_FRAME(0, 1), ANIMCMD_END};
static const union AnimCmd sSpriteAnim_PressStart1[] = {ANIMCMD_FRAME(8, 1), ANIMCMD_END};
static const union AnimCmd sSpriteAnim_PressStart2[] = {ANIMCMD_FRAME(16, 1), ANIMCMD_END};

static const union AnimCmd *const sSpriteAnims_PressStart[] = {
    sSpriteAnim_PressStart0,
    sSpriteAnim_PressStart1,
    sSpriteAnim_PressStart2,
};

static const struct SpriteTemplate sSpriteTemplate_PressStart = {
    .tileTag = TILE_TAG_PRESS_START,
    .paletteTag = PAL_TAG_PRESS_START,
    .oam = &sOamData_PressStart,
    .anims = sSpriteAnims_PressStart,
    .images = NULL,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = SpriteCallbackDummy
};

static const struct SpritePalette sSpritePals[] = {
    {gTitleScreen_Slash_Pal, PAL_TAG_SLASH},
    {}
};

// Open sky and open space, clear of the cracks, of DEOXYS and of the logo.
static const u8 sStarPositions[][2] = {
    {160, 73}, {79, 75}, {76, 62}, {8, 101}, {227, 90}, {48, 19}, {60, 28}, {48, 90},
    {52, 67}, {146, 107}, {112, 139}, {142, 77}, {194, 8}, {233, 102}, {39, 6}, {191, 85},
    {36, 100}, {153, 122}, {168, 86}, {91, 67}, {24, 84}, {173, 7}, {214, 82}, {65, 134},
    {174, 63}, {196, 22}, {59, 81}, {75, 116}, {180, 94}, {19, 8}, {149, 63}, {78, 137},
    {160, 6}, {233, 6}, {11, 85}, {106, 127}, {213, 6}, {40, 73}, {89, 6}, {169, 140},
    {91, 100}, {53, 6}, {6, 6}, {119, 6}, {179, 79}, {65, 69}, {136, 61},
};

#elif defined(LEAFGREEN)
static const struct CompressedSpriteSheet sSpriteSheets[] = {
    {sLeaves_Gfx,                    0x580, TILE_TAG_FLAME_OR_LEAF},
    {sStreak_Gfx,                    0x100, TILE_TAG_BLANK_OR_STREAK},
    {gTitleScreen_BlankSprite_Tiles, 0x400, TILE_TAG_BLANK},
    {sSlash_Gfx,                     0x800, TILE_TAG_SLASH}
};

static const struct SpritePalette sSpritePals[] = {
    {sLeaves_Pal,            PAL_TAG_DEFAULT},
    {gTitleScreen_Slash_Pal, PAL_TAG_SLASH},
    {}
};

static const u16 sStreakYPositions[] = {
    40, 80, 110, 60, 90, 70, 100, 50
};
#endif

static const u32 sUnused_Tilemap1[] = INCGFX_U32("graphics/title_screen_frlg/unused1.bin", ".smolTM");
static const u32 sUnused_Tilemap2[] = INCGFX_U32("graphics/title_screen_frlg/unused2.bin", ".smolTM");
static const u32 sUnused_Tilemap3[] = INCGFX_U32("graphics/title_screen_frlg/unused3.bin", ".smolTM");
static const u32 sUnused_Tilemap4[] = INCGFX_U32("graphics/title_screen_frlg/unused4.bin", ".smolTM");
static const u32 sUnused_Tilemap5[] = INCGFX_U32("graphics/title_screen_frlg/unused5.bin", ".smolTM");
static const u32 sUnused_Tilemap6[] = INCGFX_U32("graphics/title_screen_frlg/unused6.bin", ".smolTM");

static const u32 *const sUnused_Tilemaps[] = {
    sUnused_Tilemap1,
    sUnused_Tilemap2,
    sUnused_Tilemap3,
    sUnused_Tilemap4,
    sUnused_Tilemap5,
    sUnused_Tilemap6,
};

void CB2_InitTitleScreenFrlg(void)
{
    switch (gMain.state)
    {
    default:
        gMain.state = 0;
        // fallthrough
    case 0:
        SetVBlankCallback(NULL);
        StartTimer1();
        InitHeap(gHeap, HEAP_SIZE);
        ResetTasks();
        ResetSpriteData();
        FreeAllSpritePalettes();
        ResetPaletteFade();
        ResetGpuRegs();
        DmaFill16(3, 0, (void *)VRAM, VRAM_SIZE);
        DmaFill32(3, 0, (void *)OAM, OAM_SIZE);
        DmaFill16(3, 0, (void *)PLTT, PLTT_SIZE);
        ResetBgsAndClearDma3BusyFlags(FALSE);
        InitBgsFromTemplates(0, sBgTemplates, NELEMS(sBgTemplates));
        SetGpuRegBits(REG_OFFSET_DISPCNT, DISPCNT_OBJ_1D_MAP | DISPCNT_OBJ_ON);
        sTitleScreenTimerTaskId = TASK_NONE;
        break;
    case 1:
#if defined(FIRERED)
        LoadPalette(sTitle_Pal, BG_PLTT_ID(0), sizeof(sTitle_Pal));
        DmaCopy16(3, sTitle_Tiles, (void *)BG_CHAR_ADDR(0), sizeof(sTitle_Tiles));
        DmaCopy16(3, sTitleLogo_Map, (void *)BG_SCREEN_ADDR(29), sizeof(sTitleLogo_Map));
        DmaCopy16(3, sTitleDeoxys_Map, (void *)BG_SCREEN_ADDR(30), sizeof(sTitleDeoxys_Map));
        DmaCopy16(3, sTitleBack_Map, (void *)BG_SCREEN_ADDR(31), sizeof(sTitleBack_Map));
#else
        LoadPalette(gGraphics_TitleScreen_GameTitleLogoPals, BG_PLTT_ID(0), 13 * PLTT_SIZE_4BPP);
        DecompressAndCopyTileDataToVram(0, gGraphics_TitleScreen_GameTitleLogoTiles, 0, 0, 0);
        DecompressAndCopyTileDataToVram(0, gGraphics_TitleScreen_GameTitleLogoMap, 0, 0, 1);
        LoadPalette(gGraphics_TitleScreen_BoxArtMonPals, BG_PLTT_ID(13), PLTT_SIZE_4BPP);
        DecompressAndCopyTileDataToVram(1, gGraphics_TitleScreen_BoxArtMonTiles, 0, 0, 0);
        DecompressAndCopyTileDataToVram(1, gGraphics_TitleScreen_BoxArtMonMap, 0, 0, 1);
        LoadPalette(gGraphics_TitleScreen_BackgroundPals, BG_PLTT_ID(15), PLTT_SIZE_4BPP);
        DecompressAndCopyTileDataToVram(2, gGraphics_TitleScreen_CopyrightPressStartTiles, 0, 0, 0);
        DecompressAndCopyTileDataToVram(2, gGraphics_TitleScreen_CopyrightPressStartMap, 0, 0, 1);
        LoadPalette(gGraphics_TitleScreen_BackgroundPals, BG_PLTT_ID(14), PLTT_SIZE_4BPP);
        DecompressAndCopyTileDataToVram(3, sBorderBgTiles, 0, 0, 0);
        DecompressAndCopyTileDataToVram(3, sBorderBgMap, 0, 0, 1);
#endif
        LoadSpriteGfxAndPals();
        break;
    case 2:
        if (!FreeTempTileDataBuffersIfPossible())
        {
            BlendPalettes(PALETTES_BG, 16, RGB_BLACK);
            CreateTask(Task_TitleScreenMain, 4);
            sTitleScreenTimerTaskId = CreateTask(Task_TitleScreenTimer, 2);
            SetVBlankCallback(VBlankCB);
            SetMainCallback2(CB2_TitleScreenRun);
            m4aSongNumStart(MUS_TITLE);
        }
        return;
    }
    gMain.state++;
}

static void ResetGpuRegs(void)
{
    SetGpuReg(REG_OFFSET_DISPCNT,  0);
    SetGpuReg(REG_OFFSET_BLDCNT,   0);
    SetGpuReg(REG_OFFSET_BLDALPHA, 0);
    SetGpuReg(REG_OFFSET_BLDY,     0);
    SetGpuReg(REG_OFFSET_BG0HOFS,  0);
    SetGpuReg(REG_OFFSET_BG0VOFS,  0);
    SetGpuReg(REG_OFFSET_BG1HOFS,  0);
    SetGpuReg(REG_OFFSET_BG1VOFS,  0);
    SetGpuReg(REG_OFFSET_BG2HOFS,  0);
    SetGpuReg(REG_OFFSET_BG2VOFS,  0);
    SetGpuReg(REG_OFFSET_BG3HOFS,  0);
    SetGpuReg(REG_OFFSET_BG3VOFS,  0);
}

static void CB2_TitleScreenRun(void)
{
    RunTasks();
    AnimateSprites();
    BuildOamBuffer();
    UpdatePaletteFade();
}

static void VBlankCB(void)
{
    LoadOam();
    ProcessSpriteCopyRequests();
    TransferPlttBuffer();
    ScanlineEffect_InitHBlankDmaTransfer();

    if (sTitleScreenTimerTaskId != TASK_NONE)
        gTasks[sTitleScreenTimerTaskId].data[0]++;
}

static void Task_TitleScreenTimer(u8 taskId)
{
    s16 *data = gTasks[taskId].data;

    if (data[0] >= 2700)
    {
        sTitleScreenTimerTaskId = TASK_NONE;
        DestroyTask(taskId);
    }
}

// task data for Task_TitleScreenMain and the scenes
#define tSceneNum              data[0]
#define tState                 data[1]
#define tHasCreatedBlankSprite data[5]
#define tSlashSpriteId         data[6]

static void Task_TitleScreenMain(u8 taskId)
{
    s16 *data = gTasks[taskId].data;

    if (JOY_NEW(A_BUTTON | B_BUTTON | START_BUTTON)
        && tSceneNum != TITLESCREENSCENE_RUN
        && tSceneNum != TITLESCREENSCENE_RESTART
        && tSceneNum != TITLESCREENSCENE_CRY)
    {
        ScheduleStopScanlineEffect();
        LoadMainTitleScreenPalsAndResetBgs();
#if defined(LEAFGREEN)
        SetPalOnOrCreateBlankSprite(tHasCreatedBlankSprite);
#endif
        SetTitleScreenScene(data, TITLESCREENSCENE_RUN);
    }
    else
        sSceneFuncs[tSceneNum](data);
}

static void SetTitleScreenScene(s16 *data, u8 sceneNum)
{
    tState = 0;
    tSceneNum = sceneNum;
}

#if defined(FIRERED)
// ============================================================================
// Pokémon Interstellar title
// dark space -> the crystal lights -> cracks run outward, the four regions
// appear in story order -> DEOXYS turns from silhouette to colour -> logo ->
// cry, flash and shock wave -> PRESS START. Then a calm idle: a pulse of light
// runs out through the cracks, stars twinkle, DEOXYS floats.
//
// Everything but the logo's cross-fade is palette work. title_palette.h tells
// for each of the 256 colours what it belongs to and when it wakes up. Rings
// of cracks further out have a later start; the idle pulse uses the same
// numbers. Any button skips the opening (Task_TitleScreenMain).
// ============================================================================

#define RGB_TITLE_SPACE RGB(1, 0, 3)
#define RGB_TITLE_SPARK RGB(29, 27, 31)
#define RGB_TITLE_FLASH RGB(26, 24, 31)

#define TITLE_CRACK_START  14 // start of the innermost ring
#define TITLE_LOGO_START   72
#define TITLE_LOGO_FRAMES  16
#define TITLE_FLASH_START  91
#define TITLE_FLASH_UP     5
#define TITLE_FLASH_DOWN   15
#define TITLE_OPENING_END  (TITLE_FLASH_START + TITLE_FLASH_UP + TITLE_FLASH_DOWN)

#define TITLE_CRYSTAL_Y    91
#define TITLE_SHOCK_FRAMES 30
#define TITLE_PULSE_PERIOD 176
#define TITLE_PULSE_FRAMES 64

// weight 0 = a, 32 = b
static u16 MixColors(u32 a, u32 b, u32 weight)
{
    a = (a | (a << 16)) & 0x03E07C1F;
    b = (b | (b << 16)) & 0x03E07C1F;
    a = ((a * (32 - weight) + b * weight) >> 5) & 0x03E07C1F;
    return a | (a >> 16);
}

static u32 Ramp(s32 frame, u32 length)
{
    if (frame <= 0)
        return 0;
    if (frame >= length)
        return 32;
    return frame * 32 / length;
}

static u32 GetTitleOpeningColor(u32 i, s32 frame)
{
    u32 color = sTitle_Pal[i];
    s32 age = frame - sTitleColorStart[i];

    switch (sTitleColorKind[i])
    {
    case TITLE_CRACK:
        if (age < 4)
            return MixColors(RGB_TITLE_SPACE, RGB_TITLE_SPARK, Ramp(age + 1, 4));
        return MixColors(RGB_TITLE_SPARK, color, Ramp(age - 4, 20));
    case TITLE_VOID:
        return MixColors(RGB_TITLE_SPACE, color, Ramp(age, 18));
    case TITLE_SKY:
        return MixColors(RGB_TITLE_SPACE, color, Ramp(age, 24));
    case TITLE_STAR:
        return MixColors(RGB_TITLE_SPACE, color, Ramp(age, 10));
    case TITLE_BODY:
        return MixColors(RGB_TITLE_SPACE, color, Ramp(age, 22));
    case TITLE_HALO:
        if (age < 6)
            return MixColors(RGB_TITLE_SPACE, RGB_TITLE_SPARK, Ramp(age, 6));
        return MixColors(RGB_TITLE_SPARK, color, Ramp(age - 6, 18));
    case TITLE_CRYSTAL:
        color = MixColors(color, RGB_WHITE, 12 - Ramp(age - 44, 20) * 3 / 8);
        return MixColors(RGB_TITLE_SPACE, color, Ramp(age, 8));
    case TITLE_OUTLINE: // part of the silhouette until DEOXYS gets its colours
        return MixColors(RGB_TITLE_SPACE, color, Ramp(frame - 52, 22));
    case TITLE_BACKDROP:
        return RGB_TITLE_SPACE;
    default:
        return color;
    }
}

// The shock wave: lines of the background slide sideways, first at the height
// of the crystal, then further and further away from it.
static void Task_TitleShock(u8 taskId)
{
    s32 age = ++gTasks[taskId].data[0];
    u16 *offsets = gScanlineEffectRegBuffers[gScanlineEffect.srcBuffer];
    s32 y, distance;
    s32 strength = max(0, TITLE_SHOCK_FRAMES - age);

    for (y = 0; y < DISPLAY_HEIGHT; y++)
    {
        distance = abs(y - TITLE_CRYSTAL_Y);
        if (distance < age * 8)
            offsets[y] = Sin((distance * 7 - age * 22) & 0xFF, strength / 4);
        else
            offsets[y] = 0;
    }
    if (age >= TITLE_SHOCK_FRAMES + 2) // both buffers are flat by now
    {
        gScanlineEffect.state = 3;
        DestroyTask(taskId);
    }
}

static void StartTitleShock(void)
{
    struct ScanlineEffectParams params;

    if (FuncIsActiveTask(Task_TitleShock))
        return;
    ScanlineEffect_Clear();
    params.dmaDest = (volatile void *)REG_ADDR_BG3HOFS;
    params.dmaControl = SCANLINE_EFFECT_DMACNT_16BIT;
    params.initState = 1;
    params.unused9 = 0;
    ScanlineEffect_SetParams(params);
    CreateTask(Task_TitleShock, 6);
}

// Colours that breathe in the idle. A pulse of light leaves the crystal every
// TITLE_PULSE_PERIOD frames and runs out through the rings of cracks.
#define tFrame data[0]
#define tFlare data[1]

static void Task_TitleIdle(u8 taskId)
{
    s16 *data = gTasks[taskId].data;
    s32 i, age, glow;
    u32 pulse = (tFrame + TITLE_PULSE_PERIOD - 24) % TITLE_PULSE_PERIOD;
    u32 color, light;

    for (i = 0; i < ARRAY_COUNT(sTitle_Pal); i++)
    {
        light = RGB_TITLE_SPARK;
        glow = 0;
        age = pulse;
        switch (sTitleColorKind[i])
        {
        case TITLE_CRACK:
        case TITLE_VOID:
            age -= (sTitleColorStart[i] - TITLE_CRACK_START) * 5 / 2;
            break;
        case TITLE_HALO:
            age -= 24;
            break;
        case TITLE_CRYSTAL:
            break;
        case TITLE_STAR: // twinkle out of step
            light = RGB_TITLE_SPACE;
            glow = 10 - Cos((tFrame + i * 90) & 0xFF, 10);
            break;
        default:
            continue;
        }
        if (light == RGB_TITLE_SPARK)
        {
            if (age >= 0 && age < TITLE_PULSE_FRAMES)
                glow = Sin(age * 128 / TITLE_PULSE_FRAMES, 15);
            glow = max(glow, tFlare);
            if (sTitleColorKind[i] == TITLE_VOID)
            {
                light = RGB(18, 7, 31);
                glow = glow * 3 / 8;
            }
        }
        color = MixColors(sTitle_Pal[i], light, glow);
        gPlttBufferUnfaded[i] = color;
        gPlttBufferFaded[i] = color;
    }

    if (tFlare > 0)
        tFlare--;
    // DEOXYS floats: two pixels up and back in about four seconds
    SetGpuReg(REG_OFFSET_BG2VOFS, (256 + 128 - Cos(tFrame & 0xFF, 256)) >> 8);
    tFrame++;
    if (tFrame == TITLE_PULSE_PERIOD * 256)
        tFrame = 0;
}

static void FlareTitle(void)
{
    u32 taskId = FindTaskIdByFunc(Task_TitleIdle);

    if (taskId != TASK_NONE)
        gTasks[taskId].tFlare = 28;
    StartTitleShock();
}

#undef tFrame
#undef tFlare

// Called before anything fades the screen or leaves it.
static void StopTitleEffects(void)
{
    u32 taskId;

    if ((taskId = FindTaskIdByFunc(Task_TitleIdle)) != TASK_NONE)
        DestroyTask(taskId);
    if ((taskId = FindTaskIdByFunc(Task_TitleShock)) != TASK_NONE)
        DestroyTask(taskId);
    ScheduleStopScanlineEffect();
    SetGpuReg(REG_OFFSET_BG3HOFS, 0);
}

static void SetTitleScreenScene_Init(s16 *data)
{
    ShowBg(3);
    ShowBg(2);
    data[2] = 0;
    PlaySE(SE_WARP_IN);
    CreateTask(Task_FlameSpawner, 5);
    SetTitleScreenScene(data, TITLESCREENSCENE_FADEIN);
    SetTitleScreenScene_FadeIn(data);
}

static void SetTitleScreenScene_FlashSprite(s16 *data)
{
    SetTitleScreenScene(data, TITLESCREENSCENE_FADEIN); // vanilla scene, not used here
}

static void SetTitleScreenScene_FadeIn(s16 *data)
{
    s32 frame = data[2];
    s32 i, flash;

    if (frame < TITLE_FLASH_START + TITLE_FLASH_UP)
        flash = Ramp(frame - TITLE_FLASH_START + 1, TITLE_FLASH_UP);
    else
        flash = 32 - Ramp(frame - TITLE_FLASH_START - TITLE_FLASH_UP + 1, TITLE_FLASH_DOWN);
    flash = flash * 3 / 4;

    for (i = 0; i < ARRAY_COUNT(sTitle_Pal); i++)
        gPlttBufferFaded[i] = MixColors(GetTitleOpeningColor(i, frame), RGB_TITLE_FLASH, flash);

    if (frame == TITLE_LOGO_START)
    {
        SetGpuReg(REG_OFFSET_BLDCNT, BLDCNT_TGT1_BG1 | BLDCNT_EFFECT_BLEND | BLDCNT_TGT2_BG3);
        SetGpuReg(REG_OFFSET_BLDALPHA, BLDALPHA_BLEND(0, 16));
        ShowBg(1);
    }
    if (frame >= TITLE_LOGO_START && frame < TITLE_LOGO_START + TITLE_LOGO_FRAMES)
    {
        i = TITLE_LOGO_FRAMES - 1 - (frame - TITLE_LOGO_START); // frames to go
        SetGpuReg(REG_OFFSET_BLDALPHA, BLDALPHA_BLEND(16 - i, i));
        SetGpuReg(REG_OFFSET_BG1VOFS, i * i * 10 / (TITLE_LOGO_FRAMES * TITLE_LOGO_FRAMES));
        if (i == 0)
            SetGpuReg(REG_OFFSET_BLDCNT, 0);
    }
    if (frame == TITLE_FLASH_START)
    {
        PlayCry_Normal(SPECIES_DEOXYS, 0);
        StartTitleShock();
    }
    if (frame == TITLE_FLASH_START + TITLE_FLASH_UP)
        CreateTask(Task_TitleScreen_BlinkPressStart, 0);
    if (frame >= TITLE_FLASH_START + TITLE_FLASH_UP)
        BlendPalette(OBJ_PLTT_ID(IndexOfSpritePaletteTag(PAL_TAG_PRESS_START)), 16, flash / 2, RGB_TITLE_FLASH);

    if (++data[2] > TITLE_OPENING_END)
        SetTitleScreenScene(data, TITLESCREENSCENE_RUN);
}

#else // vanilla scenes (LEAFGREEN)
static void SetTitleScreenScene_Init(s16 *data)
{
    struct ScanlineEffectParams params;

    HideBg(0);
    ShowBg(1);
    ShowBg(2);
    ShowBg(3);

    params.dmaDest = (volatile void *)REG_ADDR_BLDY;
    params.dmaControl = SCANLINE_EFFECT_DMACNT_16BIT;
    params.initState = 1;
    params.unused9 = 0;

    CpuFill16(0, gScanlineEffectRegBuffers[0], 0x140);
    CpuFill16(0, gScanlineEffectRegBuffers[1], 0x140);

    ScanlineEffect_SetParams(params);

    SetTitleScreenScene(data, TITLESCREENSCENE_FLASHSPRITE);
}

static void SetTitleScreenScene_FlashSprite(s16 *data)
{
    switch (tState)
    {
    case 0:
        SetGpuReg(REG_OFFSET_BLDCNT, BLDCNT_TGT1_BG1 | BLDCNT_EFFECT_LIGHTEN);
        SetGpuReg(REG_OFFSET_BLDY, 0);
        data[2] = 128;
        UpdateScanlineEffectRegBuffer(data[2]);
        tState++;
        break;
    case 1:
        data[2] -= 4;
        UpdateScanlineEffectRegBuffer(data[2]);
        if (data[2] < 0)
        {
            gScanlineEffect.state = 3;
            tState++;
        }
        break;
    case 2:
        SetGpuReg(REG_OFFSET_BLDCNT, 0);
        SetGpuReg(REG_OFFSET_BLDY, 0);
        SetTitleScreenScene(data, TITLESCREENSCENE_FADEIN);
    }
}

static void SetTitleScreenScene_FadeIn(s16 *data)
{
    switch (tState)
    {
    case 0:
        data[2] = 0;
        tState++;
        break;
    case 1:
        data[2]++;
        if (data[2] > 10)
        {
            TintPalette_GrayScale2(&gPlttBufferUnfaded[BG_PLTT_ID(13)], 16);
            BeginNormalPaletteFade(1 << 13, 9, 16, 0, RGB_BLACK);
            tState++;
        }
        break;
    case 2:
        if (!gPaletteFade.active)
        {
            data[2] = 0;
            tState++;
        }
        break;
    case 3:
        data[2]++;
        if (data[2] > 36)
        {
            CreateTask(Task_TitleScreen_SlideWin0, 3);
            BlendPalettesGradually(1 << 13, -4, 1, 16, RGB(30, 30, 31), 0, 0);
            data[2] = 0;
            tState++;
        }
        break;
    case 4:
        if (!IsBlendPalettesGraduallyTaskActive(0))
        {
            BlendPalettesGradually(1 << 13, -4, 15, 0, RGB(30, 30, 31), 0, 0);
            tState++;
        }
        break;
    case 5:
        data[2]++;
        if (data[2] > 20)
        {
            data[2] = 0;
            BlendPalettesGradually(1 << 13, -4, 1, 16, RGB(30, 30, 31), 0, 0);
            tState++;
        }
        break;
    case 6:
        if (!IsBlendPalettesGraduallyTaskActive(0))
        {
            BlendPalettesGradually(1 << 13, -4, 15, 0, RGB(30, 30, 31), 0, 0);
            tState++;
        }
        break;
    case 7:
        data[2]++;
        if (data[2] > 20)
        {
            data[2] = 0;
            BlendPalettesGradually(1 << 13, -3, 0, 16, RGB(30, 30, 31), 0, 0);
            tState++;
        }
        break;
    case 8:
        if (!IsBlendPalettesGraduallyTaskActive(0))
        {
            u32 palettes;
            tHasCreatedBlankSprite = TRUE;
            palettes = (PALETTES_BG & ~(1 << 13) & ~(1 << 14) & ~(1 << 15)) | (0x10000 << CreateBlankSprite());
            BlendPalettes(palettes, 16, RGB(30, 30, 31));
            BeginNormalPaletteFade(palettes, 1, 16, 0, RGB(30, 30, 31));
            ShowBg(0);
            CpuCopy16(gGraphics_TitleScreen_BoxArtMonPals, &gPlttBufferUnfaded[BG_PLTT_ID(13)], PLTT_SIZE_4BPP);
            BlendPalettesGradually(1 << 13, 1, 15, 0, RGB(30, 30, 31), 0, 0);
            tState++;
        }
        break;
    case 9:
        if (!IsBlendPalettesGraduallyTaskActive(0) && !gPaletteFade.active)
        {
            SetTitleScreenScene(data, TITLESCREENSCENE_RUN);
        }
        break;
    }
}



#endif

#define KEYSTROKE_DELSAVE (B_BUTTON | SELECT_BUTTON | DPAD_UP)
#define KEYSTROKE_RESET_RTC (B_BUTTON | SELECT_BUTTON | DPAD_LEFT)
#define KEYSTROKE_BERRY_FIX (B_BUTTON | SELECT_BUTTON)

static void SetTitleScreenScene_Run(s16 *data)
{
    switch (tState)
    {
    case 0:
        if (QUICKSTART && QUICKSTART_HUD)
            CreateQuickstartHud();
#if defined(FIRERED)
        if (!FuncIsActiveTask(Task_TitleScreen_BlinkPressStart))
            CreateTask(Task_TitleScreen_BlinkPressStart, 0);
        CreateTask(Task_TitleIdle, 5);
#elif defined(LEAFGREEN)
        CreateTask(Task_TitleScreen_BlinkPressStart, 0);
        CreateTask(Task_LeafSpawner, 5);
#endif
        SetGpuRegsForTitleScreenRun();
        tSlashSpriteId = CreateSlashSprite();
        tState++;
        // fallthrough
    case 1:
        if (JOY_HELD(KEYSTROKE_DELSAVE) == KEYSTROKE_DELSAVE)
        {
            DeactivateSlashSprite(tSlashSpriteId);
            DestroyTask(FindTaskIdByFunc(Task_TitleScreenMain));
#if defined(FIRERED)
            StopTitleEffects();
#endif
            SetMainCallback2(CB2_FadeOutTransitionToSaveClearScreen);
        }
        else if (JOY_HELD(KEYSTROKE_RESET_RTC) == KEYSTROKE_RESET_RTC && CanResetRTC() == TRUE)
        {
            DeactivateSlashSprite(tSlashSpriteId);
            DestroyTask(FindTaskIdByFunc(Task_TitleScreenMain));
#if defined(FIRERED)
            StopTitleEffects();
#endif
            SetMainCallback2(CB2_FadeOutTransitionToResetRtcScreen);
        }
        else if (JOY_HELD(KEYSTROKE_BERRY_FIX) == KEYSTROKE_BERRY_FIX)
        {
            DeactivateSlashSprite(tSlashSpriteId);
            DestroyTask(FindTaskIdByFunc(Task_TitleScreenMain));
#if defined(FIRERED)
            StopTitleEffects();
#endif
            SetMainCallback2(CB2_FadeOutTransitionToBerryFix);
        }
        else if (JOY_NEW(A_BUTTON | START_BUTTON))
        {
            SetTitleScreenScene(data, TITLESCREENSCENE_CRY);
        }
        else if (QUICKSTART && (JOY_NEW(SELECT_BUTTON)
              || (INTERSTELLAR_DEBUG_ACT2_START && ++data[7] > 300)))
        {
#if defined(FIRERED)
            StopTitleEffects();
#endif
            Quickstart();
        }
        else if (!FuncIsActiveTask(Task_TitleScreenTimer))
        {
            SetTitleScreenScene(data, TITLESCREENSCENE_RESTART);
        }
        break;
    }
}

static void CB2_FadeOutTransitionToResetRtcScreen(void)
{
    if (!UpdatePaletteFade())
    {
        m4aMPlayAllStop();
        SetMainCallback2(CB2_InitResetRtcScreen);
    }
}

static void SetGpuRegsForTitleScreenRun(void)
{
    SetGpuRegBits(REG_OFFSET_DISPCNT, DISPCNT_OBJWIN_ON);
    SetGpuReg(REG_OFFSET_WINOUT, WINOUT_WIN01_BG_ALL | WINOUT_WIN01_OBJ | WINOUT_WINOBJ_ALL);
#if defined(FIRERED)
    SetGpuReg(REG_OFFSET_BLDCNT, BLDCNT_TGT1_BG1 | BLDCNT_EFFECT_LIGHTEN); // the glint runs over the logo only
    SetGpuReg(REG_OFFSET_BLDY, 9);
#else
    SetGpuReg(REG_OFFSET_BLDCNT, BLDCNT_TGT1_BG0 | BLDCNT_EFFECT_LIGHTEN);
    SetGpuReg(REG_OFFSET_BLDY, 13);
#endif
}

static void SetTitleScreenScene_Restart(s16 *data)
{
    switch (tState)
    {
    case 0:
        DeactivateSlashSprite(tSlashSpriteId);
        tState++;
        break;
    case 1:
        if (!gPaletteFade.active && !IsSlashSpriteDeactivated(tSlashSpriteId))
        {
#if defined(FIRERED)
            StopTitleEffects();
#endif
            FadeOutMapMusic(10);
            BeginNormalPaletteFade(PALETTES_ALL, 3, 0, 0x10, RGB_BLACK);
            SignalEndTitleScreenPaletteSomethingTask();
            data[1]++;
        }
        break;
    case 2:
        if (IsNotWaitingForBGMStop() && !gPaletteFade.active)
        {
            DestroyTask(FindTaskIdByFunc(Task_TitleScreen_BlinkPressStart));
            data[2] = 0;
            tState++;
        }
        break;
    case 3:
        data[2]++;
        if (data[2] >= 20)
        {
            DestroyTask(FindTaskIdByFunc(Task_TitleScreen_BlinkPressStart));
            tState++;
        }
        break;
    case 4:
        DestroyTask(FindTaskIdByFunc(Task_TitleScreenMain));
        SetMainCallback2(CB2_InitCopyrightScreenAfterTitleScreen);
        break;
    }
}

static void SetTitleScreenScene_Cry(s16 *data)
{
    switch (tState)
    {
    case 0:
        if (!gPaletteFade.active)
        {
            PlayCry_Normal(TITLE_SPECIES, 0);
#if defined(FIRERED)
            FlareTitle();
#endif
            DeactivateSlashSprite(tSlashSpriteId);
            data[2] = 0;
            tState++;
        }
        break;
    case 1:
        if (data[2] < 90)
            data[2]++;
        else if (!IsSlashSpriteDeactivated(tSlashSpriteId))
        {
#if defined(FIRERED)
            StopTitleEffects();
#endif
            BeginNormalPaletteFade((PALETTES_ALL & ~(1 << 0x1C) & ~(1 << 0x1D) & ~(1 << 0x1E) & ~(1 << 0x1F)), 0, 0, 16, RGB_WHITE);
            SignalEndTitleScreenPaletteSomethingTask();
            FadeOutBGM(4);
            tState++;
        }
        break;
    case 2:
        if (!gPaletteFade.active)
        {
            SetMainCallback2(CB2_InitMainMenu);
            DestroyTask(FindTaskIdByFunc(Task_TitleScreenMain));
        }
        break;
    }
}

#undef tSceneNum
#undef tState
#undef tHasCreatedBlankSprite
#undef tSlashSpriteId

#if defined(LEAFGREEN)
static void Task_TitleScreen_SlideWin0(u8 taskId)
{
    s16 *data = gTasks[taskId].data;

    switch (data[0])
    {
    case 0:
        SetGpuRegBits(REG_OFFSET_DISPCNT, DISPCNT_WIN0_ON);
        SetGpuReg(REG_OFFSET_WININ, WININ_WIN0_ALL);
        SetGpuReg(REG_OFFSET_WINOUT, WINOUT_WIN01_BG0 | WINOUT_WIN01_BG1 | WINOUT_WIN01_BG2 | WINOUT_WIN01_OBJ | WINOUT_WIN01_CLR);
        SetGpuReg(REG_OFFSET_WIN0V, WIN_RANGE(0, DISPLAY_HEIGHT));
        SetGpuReg(REG_OFFSET_WIN0H, WIN_RANGE(0, 0));
        BlendPalettes(1 << 0xE, 0, RGB_BLACK);
        data[0]++;
        break;
    case 1:
        data[1] += 24 << 4;
        data[2] = data[1] >> 4;
        if (data[2] >= DISPLAY_WIDTH)
        {
            data[2] = DISPLAY_WIDTH;
            data[0]++;
        }
        SetGpuReg(REG_OFFSET_WIN0H, WIN_RANGE(0, data[2]));
        break;
    case 2:
        data[3]++;
        if (data[3] >= 10)
        {
            data[3] = 0;
            data[0]++;
        }
        break;
    case 3:
        SetGpuReg(REG_OFFSET_WINOUT, WINOUT_WIN01_BG0 | WINOUT_WIN01_BG1 | WINOUT_WIN01_BG3 | WINOUT_WIN01_OBJ | WINOUT_WIN01_CLR);
        SetGpuReg(REG_OFFSET_WIN0H, WIN_RANGE(DISPLAY_WIDTH, DISPLAY_WIDTH));
        ChangeBgX(2, -0xF000, 0);
        BlendPalettes(1 << 0xF, 0, RGB_BLACK);
        data[1] = 10 * 24 << 4;
        data[0]++;
        break;
    case 4:
        data[1] -= 24 << 4;
        data[2] = data[1] >> 4;
        if (data[2] <= 0)
        {
            data[2] = 0;
            data[0]++;
        }
        ChangeBgX(2, -data[2] << 8, 0);
        SetGpuReg(REG_OFFSET_WIN0H, WIN_RANGE(data[2], DISPLAY_WIDTH));
        break;
    case 5:
        ClearGpuRegBits(REG_OFFSET_DISPCNT, DISPCNT_WIN0_ON);
        DestroyTask(taskId);
        break;
    }
}

static void Task_TitleScreen_BlinkPressStart(u8 taskId)
{
    s16 *data = gTasks[taskId].data;
    s32 i;

    if (data[15] && gPaletteFade.active)
        data[14] = 1;
    if (data[14] && !gPaletteFade.active)
        DestroyTask(taskId);
    else
    {
        if (!data[1])
            data[2] = 60;
        else
            data[2] = 30;
        data[0]++;
        if (data[0] >= data[2])
        {
            data[0] = 0;
            data[1] ^= 1;
            if (data[1])
            {
                for (i = 0; i < 5; i++)
                {
                    gPlttBufferUnfaded[BG_PLTT_ID(15) + 1 + i] = gGraphics_TitleScreen_BackgroundPals[6];
                    gPlttBufferFaded[BG_PLTT_ID(15) + 1 + i] = gGraphics_TitleScreen_BackgroundPals[6];
                }
            }
            else
            {
                for (i = 0; i < 5; i++)
                {
                    gPlttBufferUnfaded[BG_PLTT_ID(15) + 1 + i] = gGraphics_TitleScreen_BackgroundPals[1 + i];
                    gPlttBufferFaded[BG_PLTT_ID(15) + 1 + i] = gGraphics_TitleScreen_BackgroundPals[1 + i];
                }
            }
            if (data[14])
            {
                BlendPalettes(0x00008000, gPaletteFade.y, gPaletteFade.blendColor);
            }
        }
    }
}

#endif // LEAFGREEN

static void SignalEndTitleScreenPaletteSomethingTask(void)
{
    u8 taskId = FindTaskIdByFunc(Task_TitleScreen_BlinkPressStart);
    gTasks[taskId].data[15] = TRUE;
}

#if defined(LEAFGREEN)
static void UpdateScanlineEffectRegBuffer(s16 y)
{
    s32 i;

    if (y >= 0)
        gScanlineEffectRegBuffers[gScanlineEffect.srcBuffer][y] = 16;

    for (i = 0; i < 16; i++)
    {
        if (y + i >= 0)
            gScanlineEffectRegBuffers[gScanlineEffect.srcBuffer][y + i] = 15 - i;

        if (y - i >= 0)
            gScanlineEffectRegBuffers[gScanlineEffect.srcBuffer][y - i] = 15 - i;

    }

    for (i = y + 16; i < 160; i++)
    {
        if (i >= 0)
            gScanlineEffectRegBuffers[gScanlineEffect.srcBuffer][i] = 0;
    }

    for (i = y - 16; i >= 0; i--)
    {
        if (i >= 0)
            gScanlineEffectRegBuffers[gScanlineEffect.srcBuffer][i] = 0;
    }
}

#endif // LEAFGREEN

static void ScheduleStopScanlineEffect(void)
{
    if (gScanlineEffect.state)
        gScanlineEffect.state = 3;
    SetGpuReg(REG_OFFSET_BLDCNT, 0);
    SetGpuReg(REG_OFFSET_BLDY, 0);
}

#if defined(FIRERED)
static void LoadMainTitleScreenPalsAndResetBgs(void)
{
    StopTitleEffects();
    ResetPaletteFadeControl();
    LoadPalette(sTitle_Pal, BG_PLTT_ID(0), sizeof(sTitle_Pal));
    LoadPalette(sPressStart_Pal, OBJ_PLTT_ID(IndexOfSpritePaletteTag(PAL_TAG_PRESS_START)), PLTT_SIZE_4BPP);
    ResetBgPositions();
    SetGpuReg(REG_OFFSET_BLDALPHA, 0);
    ShowBg(1);
    ShowBg(2);
    ShowBg(3);
}
#else
static void LoadMainTitleScreenPalsAndResetBgs(void)
{
    u8 taskId;

    taskId = FindTaskIdByFunc(Task_TitleScreen_SlideWin0);
    if (taskId != TASK_NONE)
        DestroyTask(taskId);

    DestroyBlendPalettesGraduallyTask();
    ResetPaletteFadeControl();
    LoadPalette(gGraphics_TitleScreen_GameTitleLogoPals, BG_PLTT_ID(0), 13 * PLTT_SIZE_4BPP);
    LoadPalette(gGraphics_TitleScreen_BoxArtMonPals, BG_PLTT_ID(13), PLTT_SIZE_4BPP);
    LoadPalette(gGraphics_TitleScreen_BackgroundPals, BG_PLTT_ID(15), PLTT_SIZE_4BPP);
    LoadPalette(gGraphics_TitleScreen_BackgroundPals, BG_PLTT_ID(14), PLTT_SIZE_4BPP);
    ResetBgPositions();
    ClearGpuRegBits(REG_OFFSET_DISPCNT, DISPCNT_WIN0_ON | DISPCNT_WIN1_ON | DISPCNT_OBJWIN_ON);
    ShowBg(1);
    ShowBg(2);
    ShowBg(0);
    ShowBg(3);
}
#endif

static void CB2_FadeOutTransitionToSaveClearScreen(void)
{
    if (!UpdatePaletteFade())
        SetMainCallback2(CB2_InitClearSaveDataScreen);
}

static void CB2_FadeOutTransitionToBerryFix(void)
{
    if (!UpdatePaletteFade())
    {
        m4aMPlayAllStop();
        SetMainCallback2(CB2_InitBerryFixProgram);
    }
}

static void LoadSpriteGfxAndPals(void)
{
    s32 i;

    for (i = 0; i < NELEMS(sSpriteSheets); i++)
        LoadCompressedSpriteSheet(&sSpriteSheets[i]);
#if defined(FIRERED)
    LoadSpriteSheet(&sFlamesSheetRaw);
    LoadSpritePalette(&sStarsPalRaw);
    LoadSpriteSheet(&sPressStartSheet);
    LoadSpritePalette(&sPressStartPal);
#endif
    LoadSpritePalettes(sSpritePals);
}

#if defined(FIRERED)

// PRESS START: three sprites, one second on, half a second off.
#define tTimer     data[0]
#define tHidden    data[1]
#define tSpriteIds 3

static void Task_TitleScreen_BlinkPressStart(u8 taskId)
{
    s16 *data = gTasks[taskId].data;
    u32 i;

    if (!data[2])
    {
        for (i = 0; i < 3; i++)
        {
            data[tSpriteIds + i] = CreateSprite(&sSpriteTemplate_PressStart, 80 + 16 + i * 32, 146 + 8, 0);
            if (data[tSpriteIds + i] != MAX_SPRITES)
                StartSpriteAnim(&gSprites[data[tSpriteIds + i]], i);
        }
        data[2] = TRUE;
    }
    if (gPaletteFade.active) // the title is on its way out
        return;
    if (++tTimer >= (tHidden ? 30 : 60))
    {
        tTimer = 0;
        tHidden ^= 1;
        for (i = 0; i < 3; i++)
        {
            if (data[tSpriteIds + i] != MAX_SPRITES)
                gSprites[data[tSpriteIds + i]].invisible = tHidden;
        }
    }
}

#undef tTimer
#undef tHidden
#undef tSpriteIds

// Stars: each plays the glint animation once and vanishes. Many in the dark
// space of the opening, a quiet few afterwards.
static void SpriteCallback_TitleScreenFlame(struct Sprite *sprite)
{
    if (sprite->animEnded)
        DestroySprite(sprite);
}

#define tFrame data[0]
#define tDelay data[1]
#define tPlace data[2]

static void Task_FlameSpawner(u8 taskId)
{
    s16 *data = gTasks[taskId].data;
    u32 spriteId;

    if (tFrame < 40)
        tFrame++;
    if (--tDelay > 0)
        return;

    tDelay = tFrame < 40 ? 3 : 14 + (tPlace & 15);
    tPlace = (tPlace + 17) % ARRAY_COUNT(sStarPositions);
    spriteId = CreateSprite(&sSpriteTemplate_Star, sStarPositions[tPlace][0], sStarPositions[tPlace][1], 0);
    if (spriteId != MAX_SPRITES)
        gSprites[spriteId].callback = SpriteCallback_TitleScreenFlame;
}

#undef tFrame
#undef tDelay
#undef tPlace

#elif defined(LEAFGREEN)

#define sPosX        data[0]
#define sSpeedX      data[1]
#define sPosY        data[2]
#define sSpeedY      data[3]

static void SpriteCallback_TitleScreenLeaf(struct Sprite *sprite)
{
    s16 *data = sprite->data;
    sprite->sPosX -= sSpeedX;
    sprite->x = sprite->sPosX >> 4;
    if (sprite->x < -8)
    {
        DestroySprite(sprite);
        return;
    }
    sPosY += sSpeedY;
    sprite->y = sPosY >> 4;
    if (sprite->y < 16 || sprite->y > 200)
    {
        DestroySprite(sprite);
        return;
    }
    if (!data[5])
    { // meaningless, since data[5] and data[6] are never used outside this block
        s32 r2;
        s32 r1;
        data[6]++;
        r2 = sSpeedX * data[6];
        r1 = sSpeedY * data[6];
        r2 = (r2 * r2) >> 4;
        r1 = (r1 * r1) >> 4;
        if (r2 + r1 >= 81 << 4)
            data[5] = TRUE;
    }
}

static void CreateLeafSprite(s32 y, s32 xspeed, s32 yspeed)
{
    u8 spriteId = CreateSprite(&sSpriteTemplate_FlameOrLeaf, DISPLAY_WIDTH, y, 0);
    if (spriteId != MAX_SPRITES)
    {
        gSprites[spriteId].sPosX = DISPLAY_WIDTH * 16;
        gSprites[spriteId].sSpeedX = xspeed;
        gSprites[spriteId].sPosY = y * 16;
        gSprites[spriteId].sSpeedY = yspeed;
        gSprites[spriteId].callback = SpriteCallback_TitleScreenLeaf;
    }
}

#undef sPosX
#undef sSpeedX
#undef sPosY
#undef sSpeedY

static void SpriteCallback_Streak(struct Sprite *sprite)
{
    sprite->x -= 7;
    if (sprite->x < -16)
    {
        sprite->x = DISPLAY_WIDTH + 16;
        sprite->data[7]++;
        if (sprite->data[7] >= ARRAY_COUNT(sStreakYPositions))
            sprite->data[7] = 0;
        sprite->y = sStreakYPositions[sprite->data[7]];
    }
}

static void CreateStreakSprites(void)
{
    int i;
    u8 spriteId;
    for (i = 0; i < 4; i++)
    {
        spriteId = CreateSprite(&sSpriteTemplate_Streak, DISPLAY_WIDTH + 16 + 40 * i, sStreakYPositions[i], 0xFF);
        if (spriteId != MAX_SPRITES)
        {
            gSprites[spriteId].data[7] = i;
            gSprites[spriteId].callback = SpriteCallback_Streak;
        }
    }
}

#define tState       data[0]
#define tTimer       data[1]
#define tDelay       data[2]
#define tOff_Seed       3   // data[3] and data[4]

static void Task_LeafSpawner(u8 taskId)
{
    s16 *data = gTasks[taskId].data;
    s32 rval;
    s32 xspeed;
    s32 yspeed;
    s32 y;

    switch (tState)
    {
    case 0:
        CreateStreakSprites();
        TitleScreen_srand(taskId, tOff_Seed, 30840);
        tState++;
        break;
    case 1:
        tTimer++;
        if (tTimer >= tDelay)
        {
            tTimer = 0;
            tDelay = (TitleScreen_rand(taskId, tOff_Seed) % 6) + 6;
            rval = TitleScreen_rand(taskId, tOff_Seed) % 30;
            xspeed = 16;
            if (rval >= 6)
            {
                xspeed = 48;
                if (rval < 12)
                    xspeed = 24;
            }
            yspeed = (TitleScreen_rand(taskId, tOff_Seed) % 4) - 2;
            y = (TitleScreen_rand(taskId, tOff_Seed) % 88) + 32;
            CreateLeafSprite(y, xspeed, yspeed);
        }
        break;
    }
}

#undef tState
#undef tData1
#undef tData2
#undef tData3And4

static void TitleScreen_srand(u8 taskId, u8 field, u16 seed)
{
    SetWordTaskArg(taskId, field, seed);
}

static u16 TitleScreen_rand(u8 taskId, u8 field)
{
    u32 rngval;

    rngval = GetWordTaskArg(taskId, field);
    rngval = ISO_RANDOMIZE1(rngval);
    SetWordTaskArg(taskId, field, rngval);
    return rngval >> 16;
}

static u32 CreateBlankSprite(void)
{
    CreateSprite(&sSpriteTemplate_BlankSprite, 24, 144, 0);
    return IndexOfSpritePaletteTag(PAL_TAG_SLASH);
}

static void SetPalOnOrCreateBlankSprite(bool32 hasCreatedBlankSprite)
{
    u32 palIdx;

    if (hasCreatedBlankSprite)
    {
        palIdx = IndexOfSpritePaletteTag(PAL_TAG_SLASH);
        LoadPalette(gTitleScreen_Slash_Pal, OBJ_PLTT_ID(palIdx), PLTT_SIZE_4BPP);
    }
    else
        CreateBlankSprite();
}

#endif //FRLG

#define sState       data[0]
#define sTimer       data[1]
#define sDeactivate  data[2]

static u8 CreateSlashSprite(void)
{
    u8 spriteId = CreateSprite(&sSlashSpriteTemplate, -32, 27, 1);
    if (spriteId != MAX_SPRITES)
    {
        gSprites[spriteId].callback = SpriteCallback_Slash;
#if defined(FIRERED)
        gSprites[spriteId].sTimer = 90; // the first glint follows the opening
#else
        gSprites[spriteId].sTimer = 540;
#endif
    }
    return spriteId;
}

static void DeactivateSlashSprite(u8 spriteId)
{
    if (spriteId != MAX_SPRITES)
        gSprites[spriteId].sDeactivate = TRUE;
}

static bool32 IsSlashSpriteDeactivated(u8 spriteId)
{
    if (spriteId != MAX_SPRITES)
        return gSprites[spriteId].sState ^ 2 ? TRUE : FALSE;
    else
        return FALSE;
}

static void SpriteCallback_Slash(struct Sprite *sprite)
{
    switch (sprite->sState)
    {
    case 0:
        if (sprite->sDeactivate)
        {
            sprite->invisible = TRUE;
            sprite->sState = 2;
        }
        sprite->sTimer--;
        if (sprite->sTimer == 0)
        {
            sprite->invisible = FALSE;
            sprite->sState = 1;
        }
        break;
    case 1:
        sprite->x += 9;
        if (sprite->x == 67)
            sprite->y -= 7;

        if (sprite->x == 148)
            sprite->y += 7;

        if (sprite->x > DISPLAY_WIDTH + 32)
        {
            sprite->invisible = TRUE;
            if (sprite->sDeactivate)
                sprite->sState = 2;
            else
            {
                sprite->x = -32;
                sprite->sTimer = 540;
                sprite->sState = 0;
            }
        }
        break;
    case 2:
        break;
    }
}

#undef sState
#undef sTimer
#undef sDeactivate

#endif // !IS_FRLG
