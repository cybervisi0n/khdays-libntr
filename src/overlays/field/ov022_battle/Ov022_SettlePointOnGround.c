/* Ov022_SettlePointOnGround -- find where a move actually ends up.
 *
 * The move is cast first: anything solid in the way stops it short of the
 * contact by the caster's own radius, and a surface tagged as pass-through is
 * ignored so the move runs its full length through it.
 *
 * Whatever point that leaves is then dropped onto the ground: it is lifted a
 * little, a long downward cast looks for the floor, and the point settles on
 * whatever it finds. With no floor under it the lift is simply taken back.
 */

#include "nitro/fx/fx_vec.h"
#include "game/collision_object.h"
#include "game/actor_record.h"


#include "nitro/types.h"
#include "nitro/fx/fx.h"

struct HitInfo {
    u8 pad00[0x80];
    u8 aSurfaceSlots[4];             /* 0x80 */
};

struct ActorNode;

/* Ov022Actor */
struct Actor {
    u8 pad0000[0x20];
    struct ActorNode *pNode;         /* 0x0020 */
};

/* Ov022ReactionCtx */
struct ReactionCtx {
    u8 pad00[0x58];
    struct Actor *pActor;            /* 0x58 */
};

extern void Vec3ScaleAddQ27(int nScale, VecFx32 *pDir, VecFx32 *pBase,
                          VecFx32 *pOut);


#define CAST_FLAGS 0xf
#define SURFACE_PASS_THROUGH 2
#define SURFACE_SLOTS 4
#define GROUND_LIFT 0x14000
#define GROUND_REACH 0x28000

void Ov022_SettlePointOnGround(VecFx32 *pOut, struct ReactionCtx *pCtx,
                         VecFx32 *pOrigin, VecFx32 *pDir,
                         int nRadius, unsigned int nGroup)
{
    VecFx32 vecAt;
    VecFx32 vecDrop;
    CollCastParams cast = {0};
    struct Actor *pActor;
    int nSlot;
    int bStopped;
    struct unk_struct_Actor_GetRecord *pHit;
    struct unk_struct_Actor_GetRecord_entry *pAttr;

    pActor = pCtx->pActor;
    bStopped = 0;
    cast.flags = CAST_FLAGS;
    cast.origin = pOrigin;
    cast.direction = pDir;
    cast.directionIsUnit = 0;
    cast.exclude = pActor->pNode;
    cast.radius = nRadius;
    pHit = EntityMgr_SphereCastWithParams((u16)nGroup, &cast);
    if (pHit != 0) {
        nSlot = 0;
        do {
            pAttr = Actor_GetRecord(pHit, ((const struct HitInfo *)pHit->face)->aSurfaceSlots[nSlot]);
            if (pAttr != 0 && pAttr->tags[0] == SURFACE_PASS_THROUGH) {
                pHit = 0;
                break;
            }
            nSlot++;
        } while (nSlot < SURFACE_SLOTS);
        if (pHit != 0) {
            bStopped = 1;
            Vec3ScaleAddQ27(pHit->distance - nRadius, pDir, pOrigin, &vecAt);
        }
    }
    if (bStopped == 0) {
        VEC_Add(pOrigin, pDir, &vecAt);
    }
    vecAt.y = vecAt.y + GROUND_LIFT;
    vecDrop.x = 0;
    vecDrop.y = -GROUND_REACH;
    vecDrop.z = 0;
    cast.origin = &vecAt;
    cast.directionIsUnit = 0;
    cast.direction = &vecDrop;
    cast.flags = CAST_FLAGS;
    cast.exclude = pActor->pNode;
    /* Written as a mask where another call truncates with a cast: mwcc would otherwise compute the
     * truncation once and keep it, while the ROM truncates again at each call. */
    pHit = EntityMgr_RayCastWithParams(nGroup & 0xffff, &cast);
    if (pHit != 0) {
        Vec3ScaleAddQ27(pHit->distance, &vecDrop, &vecAt, &vecAt);
    } else {
        vecAt.y = vecAt.y - GROUND_LIFT;
    }
    *pOut = vecAt;
}
