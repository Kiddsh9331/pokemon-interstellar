#include "global.h"
#include "malloc.h"
#include "battle.h"
#include "decompress.h"
#include "interstellar_rift_glow.h"
#include "palette.h"
#include "pokemon.h"
#include "constants/pokemon.h"
#include "constants/rgb.h"

// Light rift accents on wild Pokémon: a lit edge on one side of the body and
// a few thin, jagged cracks, drawn into the decompressed battle picture.
// ApplyInterstellarRiftTint keeps the Pokémon's own colours recognisable; this
// is what makes it look wrong.
//
// Two of the fifteen colours are needed for it. The two that the picture can
// best miss are merged with their nearest neighbour. Most pictures have two
// colours they never use, so usually nothing is lost at all.
// docs/visuals/build-scripts/glow.py in the outer repo is the same thing in
// Python, for making preview sheets.

#define DARK_LINE_LIGHT 9 // out of 31; eyes, mouths and folds are darker

struct RiftGlow
{
    u8 core;    // colour slots; 0 means no glow
    u8 glow;
    u8 hue;
    u8 timer;
};

struct GlowDrawing
{
    u8 *gfx;                       // the frame being drawn
    u8 ALIGNED(4) before[MON_PIC_SIZE];     // the same frame, untouched
    u8 light[16];
    u8 core, glow;
};

static EWRAM_DATA struct RiftGlow sRiftGlow[MAX_BATTLERS_COUNT] = {0};

#define PULSE_STEPS 4
#define PULSE_FRAMES 12

// One breath runs up and down these rows. Never fast: this is on screen for
// a whole battle.
static const u16 sCoreColors[4][PULSE_STEPS] =
{
    {RGB(31, 29, 31), RGB(30, 25, 31), RGB(29, 21, 31), RGB(28, 18, 31)}, // violet
    {RGB(28, 31, 31), RGB(23, 31, 31), RGB(18, 30, 31), RGB(13, 30, 31)}, // cyan
    {RGB(31, 29, 31), RGB(31, 24, 30), RGB(31, 19, 29), RGB(31, 15, 28)}, // magenta
    {RGB(27, 31, 31), RGB(23, 29, 31), RGB(19, 27, 31), RGB(16, 25, 31)}, // blue
};
static const u16 sGlowColors[4][PULSE_STEPS] =
{
    {RGB(28, 14, 31), RGB(26, 11, 31), RGB(23, 8, 30), RGB(20, 5, 28)},
    {RGB(8, 29, 31), RGB(5, 25, 30), RGB(3, 21, 29), RGB(2, 17, 27)},
    {RGB(31, 11, 27), RGB(30, 8, 25), RGB(28, 5, 23), RGB(25, 3, 20)},
    {RGB(12, 23, 31), RGB(10, 19, 31), RGB(8, 15, 30), RGB(6, 11, 28)},
};

static u32 NextRandom(u32 *seed, u32 max)
{
    *seed = *seed * 1103515245 + 24691;
    return (*seed >> 16) % max;
}

static inline u32 PixelOffset(u32 x, u32 y)
{
    return (y / 8 * 8 + x / 8) * TILE_SIZE_4BPP + (y % 8) * 4 + (x % 8) / 2;
}

static inline u32 GetPixel(const u8 *gfx, u32 x, u32 y)
{
    u32 pair = gfx[PixelOffset(x, y)];
    return (x & 1) ? pair >> 4 : pair & 0xF;
}

static void SetPixel(u8 *gfx, u32 x, u32 y, u32 color)
{
    u8 *pair = &gfx[PixelOffset(x, y)];
    if (x & 1)
        *pair = (*pair & 0x0F) | (color << 4);
    else
        *pair = (*pair & 0xF0) | color;
}

static bool32 IsBody(const struct GlowDrawing *drawing, s32 x, s32 y)
{
    return x >= 0 && x < MON_PIC_WIDTH && y >= 0 && y < MON_PIC_HEIGHT
        && GetPixel(drawing->before, x, y) != 0;
}

static void DrawLight(struct GlowDrawing *drawing, s32 x, s32 y, u32 color)
{
    if (IsBody(drawing, x, y)
     && GetPixel(drawing->gfx, x, y) != drawing->core
     && drawing->light[GetPixel(drawing->before, x, y)] >= DARK_LINE_LIGHT)
        SetPixel(drawing->gfx, x, y, color);
}

static u32 GetColorDistance(u16 a, u16 b)
{
    s32 red = GET_R(a) - GET_R(b);
    s32 green = GET_G(a) - GET_G(b);
    s32 blue = GET_B(a) - GET_B(b);
    return red * red + green * green + blue * blue;
}

// Takes one colour out of the picture and returns its slot.
static u32 FreeColorSlot(u8 *gfx, u32 size, const u16 *palette, u32 taken)
{
    u32 uses[16] = {0};
    u32 lowestCost = 0xFFFFFFFF;
    u32 slot = 1, substitute = 1;

    for (u32 i = 0; i < size; i++)
    {
        uses[gfx[i] & 0xF]++;
        uses[gfx[i] >> 4]++;
    }

    for (u32 i = 1; i < 16 && lowestCost != 0; i++)
    {
        if (i == taken)
            continue;
        for (u32 j = 1; j < 16; j++)
        {
            u32 cost;
            if (j == i || j == taken)
                continue;
            cost = uses[i] * GetColorDistance(palette[i], palette[j]);
            if (cost < lowestCost)
            {
                lowestCost = cost;
                slot = i;
                substitute = j;
            }
        }
    }

    if (uses[slot] != 0)
    {
        for (u32 i = 0; i < size; i++)
        {
            u32 low = gfx[i] & 0xF, high = gfx[i] >> 4;
            if (low == slot)
                low = substitute;
            if (high == slot)
                high = substitute;
            gfx[i] = low | (high << 4);
        }
    }
    return slot;
}

static void DrawLitEdge(struct GlowDrawing *drawing, s32 side, u32 phase)
{
    for (s32 y = 0; y < MON_PIC_HEIGHT; y++)
    {
        if (((y + phase) & 15) >= 11) // broken off here and there
            continue;
        for (s32 x = 0; x < MON_PIC_WIDTH; x++)
        {
            if (IsBody(drawing, x, y) && !IsBody(drawing, x + side, y))
                SetPixel(drawing->gfx, x, y, drawing->glow);
        }
    }
}

static void DrawCrack(struct GlowDrawing *drawing, u32 seed, s32 side, s32 y, s32 width)
{
    s32 x = (side > 0) ? MON_PIC_WIDTH - 1 : 0;
    s32 length = max(6, width * (3 + (s32)NextRandom(&seed, 2)) / 10);
    s32 drift = NextRandom(&seed, 2) ? 1 : -1;

    while (x >= 0 && x < MON_PIC_WIDTH && !IsBody(drawing, x, y))
        x -= side;

    for (s32 i = 0; i < length; i++)
    {
        u32 step;

        DrawLight(drawing, x, y, i < length * 3 / 4 ? drawing->core : drawing->glow);
        DrawLight(drawing, x, y + drift, drawing->glow);
        if (i & 1)
            DrawLight(drawing, x, y - drift, drawing->glow);

        if (i == length / 2) // a short branch
        {
            for (s32 j = 1; j < 2 + length / 3; j++)
                DrawLight(drawing, x - side * (j / 2), y - drift * j, j < length / 6 ? drawing->core : drawing->glow);
        }

        step = NextRandom(&seed, 4);
        if (step < 3)
            x -= side;
        if (step > 1)
            y += drift;
        if (NextRandom(&seed, 5) == 0)
            drift = -drift;
    }
}

static void DrawGlowOnFrame(struct GlowDrawing *drawing, u32 seed)
{
    s32 top = MON_PIC_HEIGHT, bottom = 0, left = MON_PIC_WIDTH, right = 0;
    s32 side = (seed & 1) ? 1 : -1;
    u32 area = 0, cracks;

    CpuCopy32(drawing->gfx, drawing->before, MON_PIC_SIZE);
    for (s32 y = 0; y < MON_PIC_HEIGHT; y++)
    {
        for (s32 x = 0; x < MON_PIC_WIDTH; x++)
        {
            if (!IsBody(drawing, x, y))
                continue;
            area++;
            top = min(top, y);
            bottom = max(bottom, y);
            left = min(left, x);
            right = max(right, x);
        }
    }
    if (area == 0)
        return;

    DrawLitEdge(drawing, side, seed >> 1);

    // Below the top third, which is where most faces are. Each crack has its
    // own seed, so both frames of the picture get the same ones.
    cracks = (area > 1100) ? 4 : 3;
    for (u32 i = 0; i < cracks; i++)
    {
        u32 crackSeed = seed ^ (i * 0x9E3779B9);
        s32 y = top + (bottom - top) * (6 + (s32)i * 3) / 16 + (s32)NextRandom(&crackSeed, 5) - 2;
        DrawCrack(drawing, crackSeed, (i == 1) ? -side : side, y, right - left);
    }
}

void Interstellar_ClearRiftGlow(enum BattlerId battler)
{
    sRiftGlow[battler].core = 0;
}

// Call with the picture freshly decompressed and the palette still clean.
void Interstellar_DrawRiftGlow(enum BattlerId battler, u8 *gfx, u32 size, const u16 *palette, u32 seed)
{
    struct GlowDrawing *drawing = Alloc(sizeof(*drawing));

    Interstellar_ClearRiftGlow(battler);
    if (drawing == NULL)
        return;

    size = min(size, MON_PIC_SIZE * MAX_MON_PIC_FRAMES);
    drawing->core = FreeColorSlot(gfx, size, palette, 0);
    drawing->glow = FreeColorSlot(gfx, size, palette, drawing->core);
    for (u32 i = 0; i < 16; i++)
        drawing->light[i] = (GET_R(palette[i]) * 2 + GET_G(palette[i]) * 5 + GET_B(palette[i])) / 8;

    for (u32 offset = 0; offset + MON_PIC_SIZE <= size; offset += MON_PIC_SIZE)
    {
        drawing->gfx = &gfx[offset];
        DrawGlowOnFrame(drawing, seed);
    }

    sRiftGlow[battler].core = drawing->core;
    sRiftGlow[battler].glow = drawing->glow;
    sRiftGlow[battler].timer = 0;
    Free(drawing);
}

// Call after the tint, with the same hue.
void Interstellar_LoadRiftGlowColors(enum BattlerId battler, u32 hue)
{
    struct RiftGlow *glow = &sRiftGlow[battler];
    u32 offset = OBJ_PLTT_ID(battler);

    if (glow->core == 0)
        return;
    glow->hue = hue % ARRAY_COUNT(sCoreColors);
    gPlttBufferUnfaded[offset + glow->core] = gPlttBufferFaded[offset + glow->core] = sCoreColors[glow->hue][0];
    gPlttBufferUnfaded[offset + glow->glow] = gPlttBufferFaded[offset + glow->glow] = sGlowColors[glow->hue][0];
}

static bool32 IsPulseColor(const u16 *colors, u16 color)
{
    for (u32 i = 0; i < PULSE_STEPS; i++)
    {
        if (colors[i] == color)
            return TRUE;
    }
    return FALSE;
}

static void PulseColor(u32 index, const u16 *colors, u32 step)
{
    u16 old = gPlttBufferUnfaded[index];

    // A substitute or a blend has the palette now: stay out of it.
    if (!IsPulseColor(colors, old))
        return;
    // A fade or a flash works from the unfaded colour and undoes itself.
    if (gPlttBufferFaded[index] == old)
        gPlttBufferFaded[index] = colors[step];
    gPlttBufferUnfaded[index] = colors[step];
}

void Interstellar_UpdateRiftGlow(void)
{
    if (gPaletteFade.active)
        return;

    for (enum BattlerId battler = 0; battler < gBattlersCount; battler++)
    {
        struct RiftGlow *glow = &sRiftGlow[battler];
        u32 phase, step;

        if (glow->core == 0)
            continue;
        if (++glow->timer >= PULSE_FRAMES * PULSE_STEPS * 2)
            glow->timer = 0;
        if (glow->timer % PULSE_FRAMES != 0)
            continue;

        phase = glow->timer / PULSE_FRAMES;
        step = (phase < PULSE_STEPS) ? phase : PULSE_STEPS * 2 - 1 - phase;
        PulseColor(OBJ_PLTT_ID(battler) + glow->core, sCoreColors[glow->hue], step);
        PulseColor(OBJ_PLTT_ID(battler) + glow->glow, sGlowColors[glow->hue], step);
    }
}

void Interstellar_ResetRiftGlow(void)
{
    memset(sRiftGlow, 0, sizeof(sRiftGlow));
}
