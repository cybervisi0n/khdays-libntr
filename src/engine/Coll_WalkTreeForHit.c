/* Walks a collision quad tree for a ray: visits the nodes the ray's bounds overlap, tests their
 * faces and their attached collision objects (through each object's test callback), and keeps the
 * nearest hit. */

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

extern s32 Coll_TestRayFace(CollisionFace88 *, CollCastState *);
extern CollisionTraversalFrame *data_027e06e0;
extern CollisionTraversalFrame data_027e06e4;

void *Coll_WalkTreeForHit(CollisionNode *node, CollCastState *query)
{
    void *hit = 0;
    CollisionFace88 *face;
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
    if (node->firstFace02 >= 0) {
        face = &query->faces04[node->firstFace02];
        do {
            if ((face->flags10 & 0x4000) == 0 &&
                Coll_TestRayFace(face, query) >= 0) {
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
    if ((nodeFlags & 0xf00f) == 0) {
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
    if ((nodeFlags & 0x1001) != 0) {
        nextFrame->centerX04 = (s32)workValue - quarter;
        descentChild = 0;
        nextFrame->centerZ08 = frame->centerZ08 - quarter;
    } else if ((nodeFlags & 0x2002) != 0) {
        nextFrame->centerX04 = (s32)workValue + quarter;
        descentChild = 1;
        nextFrame->centerZ08 = frame->centerZ08 - quarter;
    } else if ((nodeFlags & 0x4004) != 0) {
        nextFrame->centerX04 = (s32)workValue - quarter;
        descentChild = 2;
        nextFrame->centerZ08 = frame->centerZ08 + quarter;
    } else if ((nodeFlags & 0x8008) != 0) {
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
        if ((siblingFlags & 0x2002) != 0) {
            siblingChild = 1;
            frame->centerX04 = parentFrame->centerX04 + quarter;
            frame->centerZ08 = parentFrame->centerZ08 - quarter;
            goto sibling_done;
        }

try_child2:
        if ((siblingFlags & 0x4004) != 0) {
            siblingChild = 2;
            frame->centerX04 = parentFrame->centerX04 - quarter;
            frame->centerZ08 = parentFrame->centerZ08 + quarter;
            goto sibling_done;
        }

try_child3:
        if ((siblingFlags & 0x8008) != 0) {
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
