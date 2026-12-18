/* Casts a sphere against the world's collision (Collision_RunSphereCast) with flags and an object
 * to exclude. Returns the nearest hit record, or NULL when nothing is hit. */

#include "game/collision_cast_state.h"

struct unk_struct_Actor_GetRecord *Collision_CastSphereEx(
    struct unk_struct_Collision_RunRayCast_world *world, const VecFx32 *origin, const VecFx32 *direction, s32 radius, void *exclude)
{
    CollCastParams params = {
        .origin = origin,
        .direction = direction,
        .radius = radius,
        .exclude = exclude,
    };

    return Collision_RunSphereCast(world, &params);
}
