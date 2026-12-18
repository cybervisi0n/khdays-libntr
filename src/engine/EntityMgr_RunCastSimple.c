/* Builds a cast parameter block and runs the collision cast on entity slot index. Returns the
 * nearest hit record, or NULL when nothing is hit. */

#include "game/collision_cast_state.h"

extern void *GetTrackEntryBase(int index);

struct unk_struct_Actor_GetRecord *EntityMgr_RunCastSimple(int index, const VecFx32 *origin, const VecFx32 *direction, void *exclude)
{
    CollCastParams params = {
        .origin = origin,
        .direction = direction,
        .exclude = exclude,
    };

    return Collision_CastNearest(GetTrackEntryBase(index), &params);
}
