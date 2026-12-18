/* Cached Q27 ray intersection with full XYZ spatial edge planes. */

#include "nitro/types.h"
#include "game/collision_cast_state.h"
#include "nitro/fx/fx.h"
#include "nitro/fx/fx_cp.h"
#include "game/engine.h"

typedef struct CollisionPlane {
    VecFx16 normal;
    u16 padding06;
    fx32 distance;
} CollisionPlane;
typedef struct CollisionFace84 {
    u8 pad00[16];
    u16 flags10, vertexCount12;
    CollisionPlane plane;
    CollisionPlane edges[4];
    u8 pad50[52];
} CollisionFace84;
extern s32 Mem_CompareBytes(const void *left, const void *right, s32 count);


#pragma inline_max_size(1300)
static inline fx32 PlaneDot(const VecFx16 *normal, const VecFx32 *point)
{
    return (fx32)(((s64)point->x * normal->x +
                   (s64)point->y * normal->y +
                   (s64)point->z * normal->z + 0x800) >> 12);
}
static inline void WaitDivider(void)
{
    while (*(volatile u16 *)0x04000280 & 0x8000) {
    }
}

#include "stubs.h"

s32 Coll_TestSpatialRayFace(const CollisionFace84 *face, CollCastState *query)
{
    /* startDot is reused for the denominator after the endpoint guards. */
    s32 distance, startDot, endDot, planeDistance;
    if (!query->cachedPlane70 ||
        Mem_CompareBytes(query->cachedPlane70, &face->plane, sizeof(CollisionPlane))) {
        query->cachedPlane70 = &face->plane;
        startDot = PlaneDot(&face->plane.normal, &query->modelStart10);
        endDot = PlaneDot(&face->plane.normal, &query->modelEnd54);
        planeDistance = face->plane.distance;
        if (startDot <= endDot) goto reject;
        distance = startDot - planeDistance;
        if (distance < -128) goto reject;
        if (endDot - planeDistance > 128) goto reject;
        startDot -= endDot;
        FX_DivAsync(distance, startDot);
        if (distance >= (s32)(((s64)query->nearestHit78 * startDot) >> 27)) {
            WaitDivider();
            goto reject;
        }
        if (distance < 0) {
            query->candidateT6c = 0;
            query->candidateHit60 = query->modelStart10;
            WaitDivider();
        } else if (distance >= startDot) {
            query->candidateT6c = 1 << 27;
            query->candidateHit60 = query->modelEnd54;
            WaitDivider();
        } else {
            query->candidateT6c = (s32)(FX_GetDivResultFx64c() >> 5);
            Vec3ScaleAddQ27(query->candidateT6c, &query->direction1c,
                         &query->modelStart10, &query->candidateHit60);
        }
    } else {
        if (query->candidateT6c < 0) return -4096;
        if (query->candidateT6c >= query->nearestHit78) goto reject;
    }
    {
        /* Keep signed64 coordinates live across all three inlined edge tests. */
        s64 y = query->candidateHit60.y;
        s64 x = query->candidateHit60.x;
        s64 z = query->candidateHit60.z;
#define EDGE_TEST(n) \
        if ((s32)((x * face->edges[n].normal.x + y * face->edges[n].normal.y + z * face->edges[n].normal.z + 0x800) >> 12) < face->edges[n].distance - 128) return -4096
        EDGE_TEST(0);
        EDGE_TEST(1);
        EDGE_TEST(2);
#undef EDGE_TEST
    }
    if (face->vertexCount12 == 4 &&
        VEC_DotProductFx16(&query->candidateHit60, &face->edges[3].normal) <
            face->edges[3].distance - 128) return -4096;
    return query->nearestHit78 = query->candidateT6c;
reject:
    query->candidateT6c = -4096;
    return -4096;
}
