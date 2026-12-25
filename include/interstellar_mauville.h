#ifndef GUARD_INTERSTELLAR_MAUVILLE_H
#define GUARD_INTERSTELLAR_MAUVILLE_H

void Interstellar_UpdateBlackout(void);
void Interstellar_SnapBlackout(void);
void Interstellar_TintPalettes(u32 startPalIndex, u32 numPalettes);
bool32 Interstellar_BackupLightsOn(void);
bool32 Interstellar_IsQuietDarkMap(u32 mapGroup, u32 mapNum);

#endif // GUARD_INTERSTELLAR_MAUVILLE_H
