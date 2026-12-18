/* Builds a sphere cast parameter block and runs it on entity slot index. Returns the nearest hit
 * record, or NULL when nothing is hit. */

#include "game/collision_cast_state.h"

extern void *GetTrackEntryBase(int index);

struct unk_struct_Actor_GetRecord *EntityMgr_RunSphereCastSimple(int index, const VecFx32 *origin, const VecFx32 *direction, s32 radius)
{
    CollCastParams params = {
        .origin = origin,
        .direction = direction,
        .radius = radius,
        .directionIsUnit = 1,
    };

    return Collision_RunSphereCast(GetTrackEntryBase(index), &params);
}
