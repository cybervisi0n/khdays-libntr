/* Cached Q27 segment intersection with a triangle or quad face. */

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
typedef struct CollisionFace88 {
    u8 pad00[16];
    u16 flags10, vertexCount12;
    CollisionPlane plane;
    CollisionPlane edges[4];
    u8 pad50[56];
} CollisionFace88;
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

s32 Coll_TestRayFace(const CollisionFace88 *face, CollCastState *query)
{
    s32 startDot, endDot;
    s32 denominator, t;
    if (!query->cachedPlane70 ||
        Mem_CompareBytes(query->cachedPlane70, &face->plane, sizeof(CollisionPlane))) {
        const VecFx16 *normal = &face->plane.normal;
        query->cachedPlane70 = &face->plane;
        if (face->flags10 & 2) {
            startDot = query->modelStart10.y;
            endDot = query->modelEnd54.y;
        } else {
            startDot = PlaneDot(normal, &query->modelStart10);
            endDot = PlaneDot(normal, &query->modelEnd54);
        }
        if (startDot <= endDot) goto reject;
        if (startDot - face->plane.distance < -128) goto reject;
        if (endDot - face->plane.distance > 128) goto reject;
        denominator = startDot - endDot;
        /* Preserve the original projection until the denominator is formed.
         * From this point startDot is the signed distance to the face plane. */
        FX_DivAsync(startDot -= face->plane.distance, denominator);
        if (startDot >= (s32)(((s64)query->nearestHit78 * denominator) >> 27)) {
            WaitDivider();
            goto reject;
        }
        if (startDot < 0) {
            query->candidateHit60 = query->modelStart10;
            t = 0;
            WaitDivider();
        } else if (startDot >= denominator) {
            query->candidateHit60 = query->modelEnd54;
            t = 1 << 27;
            WaitDivider();
        } else {
            t = (s32)(FX_GetDivResultFx64c() >> 5);
            Vec3ScaleAddQ27(t, &query->direction1c, &query->modelStart10, &query->candidateHit60);
        }
        query->candidateT6c = t;
    } else {
        if (query->candidateT6c < 0) return -4096;
        if (query->candidateT6c >= query->nearestHit78) goto reject;
    }
    {
        /* Retain wide coordinates across the repeated edge-plane products. */
        s64 z = query->candidateHit60.z;
        s64 x = query->candidateHit60.x;
#define EDGE_TEST(n) \
        if ((s32)((x * face->edges[n].normal.x + z * face->edges[n].normal.z + 0x800) >> 12) < face->edges[n].distance - 128) return -4096
        EDGE_TEST(0);
        EDGE_TEST(1);
        EDGE_TEST(2);
        if (face->vertexCount12 == 4) { EDGE_TEST(3); }
#undef EDGE_TEST
    }
    return query->nearestHit78 = query->candidateT6c;
reject:
    query->candidateT6c = -4096;
    return -4096;
}
