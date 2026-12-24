#ifndef GUARD_INTERSTELLAR_RIFT_GLOW_H
#define GUARD_INTERSTELLAR_RIFT_GLOW_H

void Interstellar_DrawRiftGlow(enum BattlerId battler, u8 *gfx, u32 size, const u16 *palette, u32 seed);
void Interstellar_LoadRiftGlowColors(enum BattlerId battler, u32 hue);
void Interstellar_ClearRiftGlow(enum BattlerId battler);
void Interstellar_ResetRiftGlow(void);
void Interstellar_UpdateRiftGlow(void);

#endif // GUARD_INTERSTELLAR_RIFT_GLOW_H
