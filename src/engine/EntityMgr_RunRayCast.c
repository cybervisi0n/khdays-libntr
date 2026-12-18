/* Casts a ray against the collision of the indexed entity-manager world, with flags and an object
 * to exclude. Returns the nearest hit record, or NULL when nothing is hit. */

#include "game/collision_cast_state.h"

extern void *GetTrackEntryBase(int index);

struct unk_struct_Actor_GetRecord *EntityMgr_RunRayCast(int index, const VecFx32 *origin, const VecFx32 *direction, void *exclude)
{
    CollCastParams params = {
        .origin = origin,
        .direction = direction,
        .exclude = exclude,
    };

    return Collision_RunRayCast(GetTrackEntryBase(index), &params);
}
