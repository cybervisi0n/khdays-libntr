/* Tests a sphere cast against one collision model: moves the cast into model space, rejects it when
 * it misses the model's area, walks the quad tree and records the hit (letting the hit object's
 * callback react); returns whether it hit. */

#include "nitro/types.h"
#include "game/collision_object.h"
#include "game/collision_model_blob.h"
#include "game/actor_record.h"

typedef struct CollisionTraversalFrame {
    s16 childIndex00;
    u16 nodeFlags02;
    CollisionRegion region04;
} CollisionTraversalFrame;

typedef struct CollisionFace CollisionFace;

extern CollisionTraversalFrame data_027e06e4;
extern CollisionTraversalFrame *data_027e06e0;

extern void CollCast_SetupModelSpace(CollCastState *state, CollisionModelBlob *model);
extern CollisionFace *Coll_WalkSphereTreeForHit(u16 *root, CollCastState *state);

static inline void RecordSphereHit(CollisionModelBlob *model,
                                   CollCastState *state,
                                   CollisionFace *face)
{
    data_027e0764.model = model;
    data_027e0764.face = face;
    if (face == (void *)data_027e0764.inlineFace) {
        CollisionObject *object = data_027e0764.object;
        object->vtable1c->finishSphere14(object, state, face);
    }
}

int CollCast_TestModelSphere(CollCastState *state, CollisionModelBlob *model)
{
    int hit = 0;
    s32 radius = state->radius74;
    s32 size;
    int i;
    CollisionFace *face;

    state->faces08 = model->faces84A4.pointer;
    CollCast_SetupModelSpace(state, model);
    state->minX34 -= radius;
    state->minZ38 -= radius;
    state->maxX3c += radius;
    state->maxZ40 += radius;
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

        if ((face = Coll_WalkSphereTreeForHit(model->treeRoot9c.pointer, state)) != 0) {
            hit = 1;
            RecordSphereHit(model, state, face);
        }
    }

    return hit;
}
