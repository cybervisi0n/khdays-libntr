/* Single-path quadtree traversal for a vertical collision ray. */

#include "nitro/types.h"
#include "game/collision_object.h"
#include "game/actor_record.h"

typedef struct CollisionFace88 CollisionFace88;

typedef struct CollisionNode {
    u16 flags00;
    s16 firstFace02;
    u32 field04;
    CollisionObject *objects08;
    struct CollisionNode *parent0c;
    struct CollisionNode *children10[4];
} CollisionNode;

struct CollisionFace88 {
    s32 bounds00[4];
    u16 flags10;
    u16 vertexCount12;
    u8 rest14[0x88 - 0x14];
};

typedef struct CollisionTraversalFrame {
    s16 childIndex00;
    u16 nodeFlags02;
    s32 centerX04;
    s32 centerZ08;
    s32 size0c;
} CollisionTraversalFrame;

extern s32 Coll_MeasureFaceDepth(CollisionFace88 *, CollCastState *);
extern CollisionTraversalFrame *data_027e06e0;

void *Coll_WalkVerticalTreeForHit(CollisionNode *node, CollCastState *query)
{
    void *hit = 0;
    CollisionFace88 *face;
    CollisionObject *object;
    u32 workValue;
    s32 frameSize;
    CollisionTraversalFrame *frame;
    u16 nodeFlags;
    u16 child;
    CollisionTraversalFrame *nextFrame;
    u16 faceFlags;
    u16 rejectMask;
    s32 quarter;
    for (;;) {
        if (node->firstFace02 >= 0) {
            face = &query->faces04[node->firstFace02];
            do {
                if ((face->flags10 & 0x4000) == 0 &&
                    Coll_MeasureFaceDepth(face, query) >= 0) {
                    hit = face;
                }
                faceFlags = face->flags10;
                face++;
            } while ((faceFlags & 0x8000) == 0);
        }

        if ((query->mode00 & 1) == 0) {
            CollisionObject *accepted = 0;
            rejectMask = query->flags88;
            object = node->objects08;
            while (object != 0) {
                if (object->owner != query->exclude84 &&
                    (object->rejectMask22 & rejectMask) == 0 &&
                    object->vtable1c->test08(object, query) >= 0) {
                    accepted = object;
                }
                object = object->next04;
            }
            if (accepted != 0) {
                hit = data_027e0764.inlineFace;
                accepted->vtable1c->finish10(
                    accepted, query, hit);
                data_027e0764.object = accepted;
            }
        }

        nodeFlags = node->flags00;
        frame = data_027e06e0;
        if ((nodeFlags & 0xf00f) == 0) break;
        frameSize = frame->size0c;
        workValue = frame->centerX04;
        nextFrame = frame + 1;
        quarter = frameSize / 4;
        if (query->minX34 < (s32)workValue) {
            child = query->minZ38 < frame->centerZ08 ? 0 : 2;
        } else {
            child = query->minZ38 < frame->centerZ08 ? 1 : 3;
        }
        if ((nodeFlags & (0x1001 << child)) == 0) break;
        switch (child) {
        case 0:
            nextFrame->centerX04 = workValue - quarter;
            nextFrame->centerZ08 = frame->centerZ08 - quarter;
            break;
        case 1:
            nextFrame->centerX04 = workValue + quarter;
            nextFrame->centerZ08 = frame->centerZ08 - quarter;
            break;
        case 2:
            nextFrame->centerX04 = workValue - quarter;
            nextFrame->centerZ08 = frame->centerZ08 + quarter;
            break;
        default:
            nextFrame->centerX04 = workValue + quarter;
            nextFrame->centerZ08 = frame->centerZ08 + quarter;
        }
        node = node->children10[child];
        nextFrame->childIndex00 = child;
        data_027e06e0 = nextFrame;
    }
    return hit;
}
