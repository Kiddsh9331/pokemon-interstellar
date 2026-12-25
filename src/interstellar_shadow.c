// Pokémon Interstellar: a very large winged shadow crosses the ground.
//
// special Interstellar_WingedShadow, VAR_0x8004 = 0 flies west, 1 flies east.
// Returns at once so that a script can run movements under it; the shadow
// needs about 75 frames and cleans up after itself.
//
// The shape is two 64x64 sprites in OBJ window mode (the upper and the lower
// wing), so nothing is drawn: the hardware darkens whatever is inside the
// shape, people, trees and water alike.
#include "global.h"
#include "event_data.h"
#include "gpu_regs.h"
#include "palette.h"
#include "sound.h"
#include "sprite.h"
#include "task.h"
#include "constants/songs.h"

#define SPEED         5
#define REACH         64 // half the length on the screen, with some to spare
#define HALF_WING     48 // from the body axis to the middle of one wing
#define CENTER_Y      76
#define DARKNESS      7
#define TOTAL_FRAMES  ((DISPLAY_WIDTH + 2 * REACH) / SPEED)

#define tTimer     data[0]
#define tSpriteA   data[1]
#define tSpriteB   data[2]
#define tEast      data[3]
#define tBldCnt    data[4]
#define tBldY      data[5]
#define tWinOut    data[6]
#define tDispCnt   data[7]

static const u32 sWings_Gfx[] = INCGFX_U32("graphics/interstellar_shadow/wings.png", ".4bpp");

static const struct OamData sOam_Wing =
{
    .affineMode = ST_OAM_AFFINE_DOUBLE,
    .objMode = ST_OAM_OBJ_WINDOW,
    .shape = SPRITE_SHAPE(64x64),
    .size = SPRITE_SIZE(64x64),
};

static const struct SpriteFrameImage sPicTable_Wing[] =
{
    {(const u8 *)sWings_Gfx + 0 * 64 * 64 / 2, 64 * 64 / 2},
    {(const u8 *)sWings_Gfx + 1 * 64 * 64 / 2, 64 * 64 / 2},
    {(const u8 *)sWings_Gfx + 2 * 64 * 64 / 2, 64 * 64 / 2},
};

static const union AnimCmd sAnim_Beat[] =
{
    ANIMCMD_FRAME(0, 14),
    ANIMCMD_FRAME(1, 6),
    ANIMCMD_FRAME(2, 8),
    ANIMCMD_FRAME(1, 6),
    ANIMCMD_JUMP(0),
};

static const union AnimCmd *const sAnims_Wing[] = {sAnim_Beat};

#define WING_AFFINE(name, x, y) \
    static const union AffineAnimCmd name[] = {AFFINEANIMCMD_FRAME(x, y, 0, 0), AFFINEANIMCMD_END}

WING_AFFINE(sAffine_WestUpper, 0x180, 0x180);
WING_AFFINE(sAffine_WestLower, 0x180, -0x180);
WING_AFFINE(sAffine_EastUpper, -0x180, 0x180);
WING_AFFINE(sAffine_EastLower, -0x180, -0x180);

static const union AffineAnimCmd *const sAffineAnims_Wing[] =
{
    sAffine_WestUpper, sAffine_WestLower, sAffine_EastUpper, sAffine_EastLower,
};

static const struct SpriteTemplate sSpriteTemplate_Wing =
{
    .tileTag = TAG_NONE,
    .paletteTag = TAG_NONE,
    .oam = &sOam_Wing,
    .anims = sAnims_Wing,
    .images = sPicTable_Wing,
    .affineAnims = sAffineAnims_Wing,
    .callback = SpriteCallbackDummy,
};

static void DestroyWing(u32 spriteId)
{
    if (spriteId != MAX_SPRITES)
    {
        FreeSpriteOamMatrix(&gSprites[spriteId]);
        DestroySprite(&gSprites[spriteId]);
    }
}

static void Task_WingedShadow(u8 taskId)
{
    s16 *data = gTasks[taskId].data;
    s32 x = -REACH + tTimer * SPEED;

    if (tTimer == 0)
    {
        // The overworld leaves window 0 and 1 on without using them outdoors.
        SetGpuReg(REG_OFFSET_WINOUT, WINOUT_WIN01_BG_ALL | WINOUT_WIN01_OBJ
                                   | WINOUT_WINOBJ_BG_ALL | WINOUT_WINOBJ_OBJ | WINOUT_WINOBJ_CLR);
        SetGpuReg(REG_OFFSET_DISPCNT, (tDispCnt & ~(DISPCNT_WIN0_ON | DISPCNT_WIN1_ON)) | DISPCNT_OBJWIN_ON);
        // Target 2 stays as it was: the small shadows under people blend with it.
        SetGpuReg(REG_OFFSET_BLDCNT, (tBldCnt & BLDCNT_TGT2_ALL) | BLDCNT_TGT1_ALL | BLDCNT_EFFECT_DARKEN);
        SetGpuReg(REG_OFFSET_BLDY, DARKNESS);
    }
    if (tTimer % 34 == 8)
        PlaySE(SE_M_WING_ATTACK);

    if (!tEast)
        x = DISPLAY_WIDTH - x;
    if (tSpriteA != MAX_SPRITES)
        gSprites[tSpriteA].x = x;
    if (tSpriteB != MAX_SPRITES)
        gSprites[tSpriteB].x = x;

    if (++tTimer > TOTAL_FRAMES)
    {
        DestroyWing(tSpriteA);
        DestroyWing(tSpriteB);
        SetGpuReg(REG_OFFSET_DISPCNT, tDispCnt);
        SetGpuReg(REG_OFFSET_WINOUT, tWinOut);
        SetGpuReg(REG_OFFSET_BLDCNT, tBldCnt);
        SetGpuReg(REG_OFFSET_BLDY, tBldY);
        DestroyTask(taskId);
    }
}

void Interstellar_WingedShadow(void)
{
    u32 taskId = CreateTask(Task_WingedShadow, 80);
    s16 *data = gTasks[taskId].data;
    s32 x = gSpecialVar_0x8004 ? -REACH : DISPLAY_WIDTH + REACH;

    tEast = gSpecialVar_0x8004;
    tBldCnt = GetGpuReg(REG_OFFSET_BLDCNT);
    tBldY = GetGpuReg(REG_OFFSET_BLDY);
    tWinOut = GetGpuReg(REG_OFFSET_WINOUT);
    tDispCnt = GetGpuReg(REG_OFFSET_DISPCNT);
    tSpriteA = CreateSprite(&sSpriteTemplate_Wing, x, CENTER_Y - HALF_WING, 0);
    tSpriteB = CreateSprite(&sSpriteTemplate_Wing, x, CENTER_Y + HALF_WING, 0);
    if (tSpriteA != MAX_SPRITES)
        StartSpriteAffineAnim(&gSprites[tSpriteA], tEast ? 2 : 0);
    if (tSpriteB != MAX_SPRITES)
        StartSpriteAffineAnim(&gSprites[tSpriteB], tEast ? 3 : 1);
}
