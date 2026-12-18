/* Initialises a ray cast: copies the origin, direction, flags and exclusion from the parameters,
 * normalises the direction when needed and resets the nearest hit. */

#include "nitro/types.h"
#include "game/collision_cast_state.h"
#include "game/actor_record.h"
#include "nitro/fx/fx.h"
#include "nitro/fx/fx_vec.h"



void CollCast_InitRayState(CollCastState *state, const CollCastParams *params)
{
    const VecFx32 *direction;

    state->mode00 = params->directionIsUnit;
    state->origin28 = *params->origin;
    state->nearestHit78 = 0x50000000;
    state->exclude84 = params->exclude;
    state->flags88 = params->flags;
    state->cachedPlane70 = 0;

    direction = params->direction;
    if ((direction->x | direction->z) != 0) {
        state->direction1c = *direction;
        if (params->directionIsUnit == 0) {
            state->directionLength50 = VEC_Mag(params->direction);
            VEC_Normalize(params->direction, &state->unitDirection44);
        }
    } else {
        s32 y = direction->y;

        state->direction1c.z = 0;
        state->direction1c.x = 0;
        state->direction1c.y = y;
        if (params->directionIsUnit == 0) {
            state->unitDirection44.z = 0;
            state->unitDirection44.x = 0;
            state->unitDirection44.y = 0x1000;
            state->directionLength50 = y;
            if (y < 0) {
                state->unitDirection44.y *= -1;
                state->directionLength50 *= -1;
            }
        }
    }

    data_027e0764.face = 0;
    data_027e0764.object = 0;
    data_027e0764.distance = 0x7fffffff;
}
