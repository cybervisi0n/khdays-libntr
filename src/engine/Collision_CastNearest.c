/* Runs a collision cast against the world's models; returns the shared hit record with the nearest
 * distance, or NULL. */

#include "nitro/types.h"
#include "game/collision_cast_state.h"
#include "game/actor_record.h"
#include "nitro/fx/fx.h"

extern void CollCast_Init(CollCastState *state, const CollCastParams *params);
extern int CollCast_TestModel(CollCastState *state, void *modelList);

struct unk_struct_Actor_GetRecord *Collision_CastNearest(struct unk_struct_Collision_RunRayCast_world *world, const CollCastParams *params)
{
    CollCastState state;

    CollCast_Init(&state, params);
    if (CollCast_TestModel(&state, *world->models) != 0) {
        data_027e0764.distance = state.nearestHit78;
        return &data_027e0764;
    }
    return 0;
}
