/* Tests the cast against a collision model's quad tree (after a bounds check); records the nearest
 * face. */

#include "nitro/types.h"
#include "game/collision_cast_state.h"
#include "game/collision_model_blob.h"
#include "game/actor_record.h"

typedef struct CollisionTraversalFrame {
    s16 childIndex00;
    u16 nodeFlags02;
    CollisionRegion region04;
} CollisionTraversalFrame;

extern CollisionTraversalFrame data_027e06e4;
extern CollisionTraversalFrame *data_027e06e0;

extern void CollCast_SetupModelSpace(CollCastState *state, CollisionModelBlob *model);
extern void *Coll_WalkSpatialTreeForHit(u16 *root, CollCastState *state);

int CollCast_TestModel(CollCastState *state, CollisionModelBlob *model)
{
    int hit = 0;
    s32 size;
    int i;
    void *face;

    if (model->face84Count80 == 0) {
        return 0;
    }

    state->faces0c = model->faces84A8.pointer;
    CollCast_SetupModelSpace(state, model);
    size = model->region84.size08;

    if (state->minX34 - model->region84.centerX00 <= size &&
        state->minZ38 - model->region84.centerZ04 <= size &&
        model->region84.centerX00 - state->maxX3c <= size &&
        model->region84.centerZ04 - state->maxZ40 <= size) {
        CollisionTraversalFrame *frames = &data_027e06e4;
        s32 levelSize = size;

        for (i = 0; i < 8; i++) {
            frames[i].region04.size08 = levelSize;
            levelSize /= 2;
        }

        data_027e06e0 = frames;
        frames[0].region04 = model->region84;

        face = Coll_WalkSpatialTreeForHit(model->treeRoot9c.pointer, state);
        if (face != 0) {
            hit = 1;
            data_027e0764.model = model;
            data_027e0764.face = face;
        }
    }

    return hit;
}
