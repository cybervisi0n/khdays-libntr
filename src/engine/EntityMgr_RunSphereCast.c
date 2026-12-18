/* Builds a sphere-cast argument block and runs Collision_RunSphereCast on entity slot index.
 * Returns the nearest hit record, or NULL when nothing is hit. */

#include "game/collision_cast_state.h"

extern void *GetTrackEntryBase(int index);

struct unk_struct_Actor_GetRecord *EntityMgr_RunSphereCast(int index, const VecFx32 *origin, const VecFx32 *direction, s32 radius, void *exclude)
{
    CollCastParams params = {
        .origin = origin,
        .direction = direction,
        .radius = radius,
        .exclude = exclude,
    };

    return Collision_RunSphereCast(GetTrackEntryBase(index), &params);
}
