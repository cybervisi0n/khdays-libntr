/* Casts a sphere against the world's collision (Collision_RunSphereCast) with the direction treated
 * as a unit vector. Returns the nearest hit record, or NULL when nothing is hit. */

#include "game/collision_cast_state.h"

struct unk_struct_Actor_GetRecord *Collision_CastSphere(
    struct unk_struct_Collision_RunRayCast_world *world, const VecFx32 *origin, const VecFx32 *direction, s32 radius)
{
    CollCastParams params = {
        .origin = origin,
        .direction = direction,
        .radius = radius,
        .directionIsUnit = 1,
    };

    return Collision_RunSphereCast(world, &params);
}
