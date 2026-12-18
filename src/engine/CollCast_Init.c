/* Initialises the cast state from the parameters and resets the shared hit record. */

#include "nitro/types.h"
#include "game/collision_cast_state.h"
#include "game/actor_record.h"
#include "nitro/fx/fx.h"


void CollCast_Init(CollCastState *state, const CollCastParams *params)
{
    state->mode00 = params->directionIsUnit;
    state->origin28 = *params->origin;
    state->direction1c = *params->direction;
    state->nearestHit78 = 0x7fffffff;
    state->cachedPlane70 = 0;
    data_027e0764.face = 0;
    data_027e0764.object = 0;
    data_027e0764.distance = 0x7fffffff;
}
