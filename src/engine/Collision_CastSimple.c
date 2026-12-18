/* Builds a cast parameter block from the arguments and runs the collision cast. Returns the nearest
 * hit record, or NULL when nothing is hit. */

#include "game/collision_cast_state.h"

struct unk_struct_Actor_GetRecord *Collision_CastSimple(
    struct unk_struct_Collision_RunRayCast_world *world, const VecFx32 *origin, const VecFx32 *direction, void *exclude)
{
    CollCastParams params = {
        .origin = origin,
        .direction = direction,
        .exclude = exclude,
    };

    return Collision_CastNearest(world, &params);
}
