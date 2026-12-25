// Saves made on an older version of a map.
//
// A save holds the tiles round the player and the map's list of people, and
// Continue uses both instead of the map in the ROM. After an update that map
// may be painted with other tiles, have more people, or have a wall where the
// player stands. So every save remembers a stamp of the map it was made on.
// If the stamp does not fit, Continue walks into the map afresh, at the same
// spot, or at the nearest spot from which there is a way out.
#include "global.h"
#include "event_data.h"
#include "event_object_movement.h"
#include "field_player_avatar.h"
#include "fieldmap.h"
#include "interstellar_continue.h"
#include "malloc.h"
#include "metatile_behavior.h"
#include "overworld.h"
#include "constants/event_object_movement.h"

#if IS_FRLG

// The stamp sees the tiles and the people. Raise this when only scripts
// changed, in a way that needs the map to be entered again.
#define MAP_REVISION 1

static u32 AddToStamp(u32 stamp, u32 value)
{
    return (stamp ^ value) * 16777619;
}

static u32 GetMapStamp(void)
{
    const struct MapLayout *layout = gMapHeader.mapLayout;
    const struct MapEvents *events = gMapHeader.events;
    u32 stamp = AddToStamp(2166136261u, MAP_REVISION);
    s32 i;

    for (i = 0; i < layout->width * layout->height; i++)
        stamp = AddToStamp(stamp, layout->map[i]);
    for (i = 0; i < events->objectEventCount; i++)
    {
        const struct ObjectEventTemplate *object = &events->objectEvents[i];

        stamp = AddToStamp(stamp, object->localId | (object->graphicsId << 8));
        stamp = AddToStamp(stamp, (u16)object->x | (object->y << 16));
        stamp = AddToStamp(stamp, object->flagId | (object->movementType << 16));
    }
    stamp = (stamp ^ (stamp >> 16)) & 0xFFFF;
    return stamp == 0 ? 1 : stamp; // 0 is a save from before there were stamps
}

void Interstellar_StampSave(void)
{
    if (gMapHeader.mapLayout != NULL && gMapHeader.events != NULL)
        VarSet(VAR_INTERSTELLAR_MAP_STAMP, GetMapStamp());
}

// Needs the map header of the save.
bool32 Interstellar_IsSaveOfOlderMap(void)
{
    return VarGet(VAR_INTERSTELLAR_MAP_STAMP) != GetMapStamp();
}

static bool32 IsInsideMap(s32 x, s32 y)
{
    return x >= MAP_OFFSET && x < gMapHeader.mapLayout->width + MAP_OFFSET
        && y >= MAP_OFFSET && y < gMapHeader.mapLayout->height + MAP_OFFSET;
}

static bool32 IsBesideWarp(s32 x, s32 y)
{
    const struct MapEvents *events = gMapHeader.events;
    s32 i;

    for (i = 0; i < events->warpCount; i++)
    {
        if (abs(events->warps[i].x + MAP_OFFSET - x) + abs(events->warps[i].y + MAP_OFFSET - y) <= 1)
            return TRUE;
    }
    return FALSE;
}

static bool32 IsTaken(s32 x, s32 y)
{
    const struct MapEvents *events = gMapHeader.events;
    s32 i;

    for (i = 0; i < events->objectEventCount; i++)
    {
        const struct ObjectEventTemplate *object = &events->objectEvents[i];

        if (object->x + MAP_OFFSET == x && object->y + MAP_OFFSET == y && !FlagGet(object->flagId))
            return TRUE;
    }
    return FALSE;
}

// People who are always there and never leave their tile close it like a wall.
// Marking those tiles as seen keeps the search from walking through them.
static void MarkPeopleWhoStay(u8 *seen)
{
    const struct MapEvents *events = gMapHeader.events;
    s32 i;

    for (i = 0; i < events->objectEventCount; i++)
    {
        const struct ObjectEventTemplate *object = &events->objectEvents[i];
        s32 x = object->x + MAP_OFFSET;
        s32 y = object->y + MAP_OFFSET;

        if (object->flagId == 0 && IsInsideMap(x, y)
         && (object->movementType <= MOVEMENT_TYPE_LOOK_AROUND
          || (object->movementType >= MOVEMENT_TYPE_FACE_UP && object->movementType <= MOVEMENT_TYPE_ROTATE_CLOCKWISE)))
            seen[y * gBackupMapLayout.width + x] = TRUE;
    }
}

static bool32 IsWater(s32 x, s32 y)
{
    return MetatileBehavior_IsSurfableWaterOrUnderwater(MapGridGetMetatileBehaviorAt(x, y));
}

// Can somebody on this tile walk to a door or to the next map? Tiles that were
// already found to lead nowhere are marked in `seen`.
static bool32 HasWayOut(s32 x, s32 y, u8 *seen, u16 *queue)
{
    static const s8 sSteps[][2] = {
        [DIR_SOUTH] = {0, 1}, [DIR_NORTH] = {0, -1}, [DIR_WEST] = {-1, 0}, [DIR_EAST] = {1, 0},
    };
    s32 width = gBackupMapLayout.width;
    bool32 canSwim = IsWater(x, y) || PartyHasMonWithSurf();
    u32 head = 0, tail = 0;

    if (!IsInsideMap(x, y) || MapGridGetCollisionAt(x, y) || seen[y * width + x])
        return FALSE;
    seen[y * width + x] = TRUE;
    queue[tail++] = y * width + x;
    while (head < tail)
    {
        x = queue[head] % width;
        y = queue[head++] / width;
        if (IsBesideWarp(x, y))
            return TRUE;
        for (enum Direction dir = DIR_SOUTH; dir <= DIR_EAST; dir++)
        {
            s32 nextX = x + sSteps[dir][0];
            s32 nextY = y + sSteps[dir][1];

            if (GetLedgeJumpDirection(nextX, nextY, dir) != DIR_NONE)
            {
                nextX += sSteps[dir][0];
                nextY += sSteps[dir][1];
            }
            if (MapGridGetCollisionAt(nextX, nextY))
                continue;
            if (!IsInsideMap(nextX, nextY))
                return TRUE;
            if (seen[nextY * width + nextX] || (!canSwim && IsWater(nextX, nextY)))
                continue;
            seen[nextY * width + nextX] = TRUE;
            queue[tail++] = nextY * width + nextX;
        }
    }
    return FALSE;
}

// The saved spot, or the nearest one on foot from which the player can leave.
// Needs the map of the ROM in gBackupMapLayout.
struct Coords16 Interstellar_GetSpotForOlderSave(void)
{
    struct Coords16 spot = gSaveBlock1Ptr->pos;
    s32 x = spot.x + MAP_OFFSET;
    s32 y = spot.y + MAP_OFFSET;
    u32 size = gBackupMapLayout.width * gBackupMapLayout.height;
    u8 *seen = AllocZeroed(size);
    u16 *queue = Alloc(size * sizeof(u16));

    if (seen != NULL)
        MarkPeopleWhoStay(seen);
    if (seen != NULL && queue != NULL && (IsTaken(x, y) || !HasWayOut(x, y, seen, queue)))
    {
        s32 distance, dx, dy, side;

        memset(seen, 0, size);
        MarkPeopleWhoStay(seen);
        for (distance = 1; distance < gBackupMapLayout.width + gBackupMapLayout.height; distance++)
        {
            for (dy = -distance; dy <= distance; dy++)
            {
                for (side = -1; side <= 1; side += 2)
                {
                    dx = (distance - abs(dy)) * side;
                    if (IsInsideMap(x + dx, y + dy) && !IsWater(x + dx, y + dy) && !IsTaken(x + dx, y + dy)
                     && HasWayOut(x + dx, y + dy, seen, queue))
                    {
                        spot.x += dx;
                        spot.y += dy;
                        goto done;
                    }
                }
            }
        }
    }
done:
    Free(seen);
    Free(queue);
    return spot;
}

#endif // IS_FRLG
