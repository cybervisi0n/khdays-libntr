/* Sphere-cast tree traversal. Static faces use the 132-byte format;
 * dynamic objects return the shared hit-face sentinel. */

#include "nitro/types.h"
#include "game/collision_object.h"
#include "game/actor_record.h"

typedef struct CollisionFace84 CollisionFace84;

typedef struct CollisionNode {
    u16 flags00;
    s16 firstFace02;
    s16 firstSphereFace04;
    s16 firstSpatialFace06;
    CollisionObject *objects08;
    struct CollisionNode *parent0c;
    struct CollisionNode *children10[4];
} CollisionNode;

struct CollisionFace84 {
    s32 bounds00[4];
    u16 flags10;
    u16 vertexCount12;
    u8 rest14[0x84 - 0x14];
};

typedef struct CollisionTraversalFrame {
    s16 childIndex00;
    u16 nodeFlags02;
    s32 centerX04;
    s32 centerZ08;
    s32 size0c;
} CollisionTraversalFrame;

extern s32 Coll_TestSweptSphereFace(CollisionFace84 *, CollCastState *);
extern CollisionTraversalFrame *data_027e06e0;
extern CollisionTraversalFrame data_027e06e4;

void *Coll_WalkSphereTreeForHit(CollisionNode *node, CollCastState *query)
{
    void *hit = 0;
    CollisionFace84 *face;
    CollisionObject *object;
    u32 workValue;
    s32 frameSize;
    CollisionTraversalFrame *frame;
    u16 nodeFlags;
    s32 descentChild;
    CollisionTraversalFrame *nextFrame;
    CollisionTraversalFrame *parentFrame;
    u16 faceFlags;
    u16 siblingFlags;
    u16 rejectMask;
    s32 quarter;
    s16 previousChild;

restart:
    if (node->firstSphereFace04 >= 0) {
        face = &query->faces08[node->firstSphereFace04];
        do {
            if ((face->flags10 & 0x4000) == 0 &&
                Coll_TestSweptSphereFace(face, query) >= 0) {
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
                object->vtable1c->testSphere0c(object, query) >= 0) {
                accepted = object;
            }
            object = object->next04;
        }
        if (accepted != 0) {
            data_027e0764.object = accepted;
            hit = data_027e0764.inlineFace;
        }
    }

    nodeFlags = node->flags00;
    frame = data_027e06e0;
    if ((nodeFlags & 0xf0f0) == 0) {
        goto ascend;
    }

    {
    nextFrame = frame + 1;
    frameSize = frame->size0c;
    workValue = (u32)frame->centerX04;
    quarter = frameSize / 4;
    if (query->maxX3c < (s32)workValue) {
        nodeFlags &= 0x5555;
    } else if (query->minX34 > (s32)workValue) {
        nodeFlags &= 0xaaaa;
    }
    if (query->maxZ40 < frame->centerZ08) {
        nodeFlags &= 0x3333;
    } else if (query->minZ38 > frame->centerZ08) {
        nodeFlags &= 0xcccc;
    }

    descentChild = 0xf;
    if ((nodeFlags & 0x1010) != 0) {
        nextFrame->centerX04 = (s32)workValue - quarter;
        descentChild = 0;
        nextFrame->centerZ08 = frame->centerZ08 - quarter;
    } else if ((nodeFlags & 0x2020) != 0) {
        nextFrame->centerX04 = (s32)workValue + quarter;
        descentChild = 1;
        nextFrame->centerZ08 = frame->centerZ08 - quarter;
    } else if ((nodeFlags & 0x4040) != 0) {
        nextFrame->centerX04 = (s32)workValue - quarter;
        descentChild = 2;
        nextFrame->centerZ08 = frame->centerZ08 + quarter;
    } else if ((nodeFlags & 0x8080) != 0) {
        nextFrame->centerX04 = (s32)workValue + quarter;
        descentChild = 3;
        nextFrame->centerZ08 = frame->centerZ08 + quarter;
    }

    if (descentChild != 0xf) {
        node = node->children10[descentChild];
        nextFrame->childIndex00 = (s16)descentChild;
        frame->nodeFlags02 = nodeFlags;
        data_027e06e0 = nextFrame;
        goto restart;
    }
    }

ascend:
    while (frame != &data_027e06e4) {
        previousChild = frame->childIndex00;
        if (previousChild == 3) {
            frame--;
            node = node->parent0c;
            continue;
        }

        parentFrame = frame - 1;
        node = node->parent0c;
        siblingFlags = parentFrame->nodeFlags02;

        {
        s32 siblingChild;
        quarter = parentFrame->size0c / 4;
        siblingChild = 0;

        if (previousChild == 0) {
            goto try_child1;
        }
        if (previousChild == 1) {
            goto try_child2;
        }
        if (previousChild != 2) {
            goto sibling_done;
        }
        goto try_child3;

try_child1:
        if ((siblingFlags & 0x2020) != 0) {
            siblingChild = 1;
            frame->centerX04 = parentFrame->centerX04 + quarter;
            frame->centerZ08 = parentFrame->centerZ08 - quarter;
            goto sibling_done;
        }

try_child2:
        if ((siblingFlags & 0x4040) != 0) {
            siblingChild = 2;
            frame->centerX04 = parentFrame->centerX04 - quarter;
            frame->centerZ08 = parentFrame->centerZ08 + quarter;
            goto sibling_done;
        }

try_child3:
        if ((siblingFlags & 0x8080) != 0) {
            siblingChild = 3;
            frame->centerX04 = parentFrame->centerX04 + quarter;
            frame->centerZ08 = parentFrame->centerZ08 + quarter;
        }

sibling_done:
        if (siblingChild != 0) {
            node = node->children10[siblingChild];
            frame->childIndex00 = (s16)siblingChild;
            data_027e06e0 = frame;
            goto restart;
        }
        frame--;
        }
    }

    return hit;
}
