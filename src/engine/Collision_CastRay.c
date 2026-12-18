/* Casts a ray against the world's collision (Collision_RunRayCast) with the direction treated as a
 * unit vector. Returns the nearest hit record, or NULL when nothing is hit. */

#include "game/collision_cast_state.h"

struct unk_struct_Actor_GetRecord *Collision_CastRay(
    struct unk_struct_Collision_RunRayCast_world *world, const VecFx32 *origin, const VecFx32 *direction)
{
    CollCastParams params = {
        .origin = origin,
        .direction = direction,
        .directionIsUnit = 1,
    };

    return Collision_RunRayCast(world, &params);
}
