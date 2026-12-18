/* Casts a ray against the world's collision (Collision_RunRayCast) with flags and an object to
 * exclude. Returns the nearest hit record, or NULL when nothing is hit. */

#include "game/collision_cast_state.h"

struct unk_struct_Actor_GetRecord *Collision_CastRayEx(
    struct unk_struct_Collision_RunRayCast_world *world, const VecFx32 *origin, const VecFx32 *direction, void *exclude)
{
    CollCastParams params = {
        .origin = origin,
        .direction = direction,
        .exclude = exclude,
    };

    return Collision_RunRayCast(world, &params);
}
