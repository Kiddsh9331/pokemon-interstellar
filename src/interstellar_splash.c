// Pokémon Interstellar — full-screen painted region arrival cards.
// Modeled on diploma.c, but a single 8bpp background with the text baked
// into the art (no text windows). Entered from scripts via
// Interstellar_ShowSplashCard with the card id in gSpecialVar_0x8004;
// dismissed by A/B/START or automatically after a few seconds.
#include "global.h"
#include "palette.h"
#include "main.h"
#include "gpu_regs.h"
#include "scanline_effect.h"
#include "task.h"
#include "bg.h"
#include "overworld.h"
#include "event_data.h"
#include "constants/rgb.h"

enum
{
    SPLASH_CARD_KANTO,
    SPLASH_CARD_HOENN,
    SPLASH_CARD_COUNT,
};

#define SPLASH_TILE_SIZE (30 * 20 * 64) // 600 8bpp tiles
#define SPLASH_HOLD_FRAMES 240

static const u16 sSplashPal_Kanto[] = INCGFX_U16("graphics/interstellar_splash/kanto.pal", ".gbapal");
static const u16 sSplashTiles_Kanto[] = INCGFX_U16("graphics/interstellar_splash/kanto.png", ".8bpp");
static const u16 sSplashPal_Hoenn[] = INCGFX_U16("graphics/interstellar_splash/hoenn.pal", ".gbapal");
static const u16 sSplashTiles_Hoenn[] = INCGFX_U16("graphics/interstellar_splash/hoenn.png", ".8bpp");
static const u16 sSplashMap[] = INCBIN_U16("graphics/interstellar_splash/map.bin");

static const struct
{
    const u16 *tiles;
    const u16 *palette;
} sSplashCards[SPLASH_CARD_COUNT] =
{
    [SPLASH_CARD_KANTO] = { sSplashTiles_Kanto, sSplashPal_Kanto },
    [SPLASH_CARD_HOENN] = { sSplashTiles_Hoenn, sSplashPal_Hoenn },
};

static const struct BgTemplate sSplashBgTemplate = {
    .bg = 0,
    .charBaseIndex = 0,
    .mapBaseIndex = 31,
    .screenSize = 0,
    .paletteMode = 1, // 8bpp
    .priority = 0,
    .baseTile = 0,
};

static void MainCB2(void)
{
    RunTasks();
    UpdatePaletteFade();
}

static void VBlankCB(void)
{
    LoadOam();
    ProcessSpriteCopyRequests();
    TransferPlttBuffer();
}

static void Task_SplashFadeIn(u8 taskId);
static void Task_SplashWait(u8 taskId);
static void Task_SplashFadeOut(u8 taskId);

void CB2_ShowInterstellarSplash(void)
{
    u32 card = gSpecialVar_0x8004;

    if (card >= SPLASH_CARD_COUNT)
        card = SPLASH_CARD_KANTO;

    SetVBlankCallback(NULL);
    SetGpuReg(REG_OFFSET_DISPCNT, DISPCNT_MODE_0);
    SetGpuReg(REG_OFFSET_BG0CNT, 0);
    SetGpuReg(REG_OFFSET_BG0HOFS, 0);
    SetGpuReg(REG_OFFSET_BG0VOFS, 0);
    DmaFill16(3, 0, VRAM, VRAM_SIZE);
    DmaFill32(3, 0, OAM, OAM_SIZE);
    DmaFill16(3, 0, PLTT, PLTT_SIZE);
    ScanlineEffect_Stop();
    ResetTasks();
    ResetSpriteData();
    ResetPaletteFade();
    FreeAllSpritePalettes();

    ResetBgsAndClearDma3BusyFlags(0);
    InitBgsFromTemplates(0, &sSplashBgTemplate, 1);
    SetGpuReg(REG_OFFSET_DISPCNT, 0);
    SetGpuReg(REG_OFFSET_BLDCNT, 0);
    SetGpuReg(REG_OFFSET_BLDALPHA, 0);
    SetGpuReg(REG_OFFSET_BLDY, 0);

    LoadPalette(sSplashCards[card].palette, BG_PLTT_ID(0), PLTT_SIZE_8BPP);
    LoadBgTiles(0, sSplashCards[card].tiles, SPLASH_TILE_SIZE, 0);
    LoadBgTilemap(0, sSplashMap, sizeof(sSplashMap), 0);
    ShowBg(0);

    BlendPalettes(PALETTES_ALL, 16, RGB_BLACK);
    BeginNormalPaletteFade(PALETTES_ALL, 1, 16, 0, RGB_BLACK);
    EnableInterrupts(1);
    SetVBlankCallback(VBlankCB);
    SetMainCallback2(MainCB2);
    CreateTask(Task_SplashFadeIn, 0);
}

static void Task_SplashFadeIn(u8 taskId)
{
    if (!gPaletteFade.active)
    {
        gTasks[taskId].data[0] = 0;
        gTasks[taskId].func = Task_SplashWait;
    }
}

static void Task_SplashWait(u8 taskId)
{
    if (JOY_NEW(A_BUTTON | B_BUTTON | START_BUTTON)
        || ++gTasks[taskId].data[0] > SPLASH_HOLD_FRAMES)
    {
        BeginNormalPaletteFade(PALETTES_ALL, 1, 0, 16, RGB_BLACK);
        gTasks[taskId].func = Task_SplashFadeOut;
    }
}

static void Task_SplashFadeOut(u8 taskId)
{
    if (!gPaletteFade.active)
    {
        DestroyTask(taskId);
        SetMainCallback2(CB2_ReturnToFieldFadeFromBlack);
    }
}
