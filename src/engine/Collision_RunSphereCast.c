/* Casts a sphere against the world's collision models; returns the shared hit record with the
 * nearest distance, or NULL. */

#include "nitro/types.h"
#include "game/collision_cast_state.h"
#include "game/actor_record.h"
#include "nitro/fx/fx.h"

extern void CollCast_InitSphereState(CollCastState *state, const CollCastParams *params);
extern int CollCast_TestModelSphere(CollCastState *state, void *modelList);

struct unk_struct_Actor_GetRecord *Collision_RunSphereCast(struct unk_struct_Collision_RunRayCast_world *world, const CollCastParams *params)
{
    CollCastState state;

    CollCast_InitSphereState(&state, params);
    if (CollCast_TestModelSphere(&state, *world->models) != 0) {
        data_027e0764.distance = state.nearestHit78;
        return &data_027e0764;
    }
    return 0;
}
