/* Moves the cast segment into the model's space and computes its XZ bounds. */

#include "nitro/types.h"
#include "game/collision_cast_state.h"
#include "game/collision_model_blob.h"
#include "nitro/fx/fx.h"
#include "nitro/fx/fx_vec.h"



void CollCast_SetupModelSpace(CollCastState *state, CollisionModelBlob *model)
{
    VEC_Add(&state->origin28, &model->castOffset64, &state->modelStart10);
    VEC_Add(&state->modelStart10, &state->direction1c, &state->modelEnd54);

    if (state->modelStart10.x < state->modelEnd54.x) {
        state->minX34 = state->modelStart10.x;
        state->maxX3c = state->modelEnd54.x;
    } else {
        state->minX34 = state->modelEnd54.x;
        state->maxX3c = state->modelStart10.x;
    }

    if (state->modelStart10.z < state->modelEnd54.z) {
        state->minZ38 = state->modelStart10.z;
        state->maxZ40 = state->modelEnd54.z;
    } else {
        state->minZ38 = state->modelEnd54.z;
        state->maxZ40 = state->modelStart10.z;
    }
}
