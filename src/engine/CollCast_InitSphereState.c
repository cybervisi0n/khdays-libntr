/* Initialises a sphere cast: copies the origin, direction, radius, flags and exclusion, normalises
 * the direction, and resets the nearest hit and the shared hit record. */

#include "nitro/types.h"
#include "game/collision_cast_state.h"
#include "game/actor_record.h"
#include "nitro/fx/fx.h"
#include "nitro/fx/fx_vec.h"



void CollCast_InitSphereState(CollCastState *state, const CollCastParams *params)
{
    state->mode00 = params->directionIsUnit;
    state->origin28 = *params->origin;
    state->direction1c = *params->direction;
    state->directionLength50 = VEC_Mag(params->direction);
    VEC_Normalize(params->direction, &state->unitDirection44);
    state->nearestHit78 = 0x7fffffff;
    state->radius74 = params->radius;
    state->exclude84 = params->exclude;
    state->flags88 = params->flags;
    data_027e0764.face = 0;
    data_027e0764.object = 0;
    data_027e0764.distance = 0x7fffffff;
}
