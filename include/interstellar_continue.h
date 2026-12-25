#ifndef GUARD_INTERSTELLAR_CONTINUE_H
#define GUARD_INTERSTELLAR_CONTINUE_H

#if IS_FRLG
void Interstellar_StampSave(void);
bool32 Interstellar_IsSaveOfOlderMap(void);
struct Coords16 Interstellar_GetSpotForOlderSave(void);
#else
static inline void Interstellar_StampSave(void) {}
static inline bool32 Interstellar_IsSaveOfOlderMap(void) { return FALSE; }
static inline struct Coords16 Interstellar_GetSpotForOlderSave(void) { return gSaveBlock1Ptr->pos; }
#endif

#endif // GUARD_INTERSTELLAR_CONTINUE_H
