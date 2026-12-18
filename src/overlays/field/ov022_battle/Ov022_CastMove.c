/* ov022: cast a part's move against the world and report what stopped it.
 *
 * Three casts in order, each skipped once one of them has landed. They share a
 * single parameter block: every one starts at the move's own position and is
 * aimed by the direction copy the pass ahead of it rewrites. What comes back is
 * a fraction along the cast, which the placement call turns into the contact
 * point the mover reads afterwards.
 *
 * Straight along the move is the first. A surface carrying no state of its own
 * is accepted only once none of its four tags resolves to the blocking kind.
 *
 * The second aims the same move down by the probe's drop, and keeps the surface
 * only when its normal has real vertical to it: a normal lying almost flat in
 * the horizontal plane belongs to a vertical wall, and this pass wants ground.
 *
 * The third casts straight down by the drop plus the move's own vertical.
 *
 * Both later passes throw their answer away when the contact lands on the wrong
 * side of where the move started, and the third leaves the contact in place
 * even so -- only its answer is dropped.
 *
 * The result is which cast landed, or zero.
 */

#include "nitro/fx/fx_vec.h"
#include "game/collision_object.h"
#include "game/actor_record.h"


#include "nitro/types.h"
#include "nitro/fx/fx.h"

#define CAST_FLAGS 0xf
#define GROUND_BAND 0x100
#define BLOCKING 2

/* the block the mover fills before asking */
struct MoveProbe {
    VecFx32 vecPos;       /* 0x00 */
    VecFx32 vecDir;       /* 0x0c */
    int nRadius;                 /* 0x18 */
    int nDrop;                   /* 0x1c */
    int nSlotIndex;              /* 0x20 */
    VecFx32 vecHit;       /* 0x24 */
};

/* CollCastParams */
/* Hit */
/* CollSurfaceAttr */
struct ReactionCtx;

extern void VecFx32FromVecS16(void *pModel, u8 *pFace, VecFx32 *pOut);
/* VEC_Normalize is VEC_Normalize and Vec3ScaleAddQ27 is Vec3ScaleAddQ27; both
 * still carry their address names in the tree's symbol table. */

extern void Vec3ScaleAddQ27(int nFactor, VecFx32 *pDir,
                          VecFx32 *pOrigin, VecFx32 *pOut);

int Ov022_CastMove(struct ReactionCtx *pCtx, struct MoveProbe *pProbe)
{
    VecFx32 vecDir;
    VecFx32 vecNormal;
    CollCastParams qry = {0};
    int nRet;
    struct unk_struct_Actor_GetRecord *pHit;
    struct unk_struct_Actor_GetRecord_entry *pAttr;
    int nDrop;
    int i;

    vecDir = pProbe->vecDir;
    nRet = 0;
    qry.radius = pProbe->nRadius;
    qry.origin = &pProbe->vecPos;
    qry.direction = &vecDir;
    qry.directionIsUnit = 0;
    qry.exclude = 0;
    qry.flags = CAST_FLAGS;
    pHit = EntityMgr_SphereCastWithParams((u16)pProbe->nSlotIndex, &qry);
    if (pHit != 0) {
        if (pHit->object == 0) {
            for (i = 0; i < 4; i++) {
                pAttr = Actor_GetRecord(pHit, ((u8 *)pHit->face)[i + 0x80]);
                if (pAttr != 0 && pAttr->tags[0] == BLOCKING) {
                    pHit = 0;
                    break;
                }
            }
        }
        if (pHit != 0) {
            Vec3ScaleAddQ27(pHit->distance, &pProbe->vecDir, &pProbe->vecPos,
                          &pProbe->vecHit);
            nRet = 1;
        }
    }
    if (pHit == 0) {
        vecDir = pProbe->vecDir;
        vecDir.y = vecDir.y - pProbe->nDrop;
        pHit = EntityMgr_RayCastWithParams((u16)pProbe->nSlotIndex, &qry);
        if (pHit != 0) {
            VecFx32FromVecS16(pHit->model, ((u8 *)pHit->face) + 0x14, &vecNormal);
            VEC_Normalize(&vecNormal, &vecNormal);
            if (vecNormal.y >= GROUND_BAND || vecNormal.y <= -GROUND_BAND) {
                nRet = 2;
                Vec3ScaleAddQ27(pHit->distance, &vecDir, &pProbe->vecPos,
                              &pProbe->vecHit);
                if (pProbe->vecHit.y > pProbe->vecPos.y) {
                    nRet = 0;
                    pHit = 0;
                }
            } else {
                pHit = 0;
            }
        }
    }
    if (pHit == 0) {
        nDrop = pProbe->nDrop;
        vecDir.y = nDrop;
        vecDir.x = 0;
        vecDir.z = 0;
        vecDir.y = nDrop + pProbe->vecDir.y;
        pHit = EntityMgr_CastNearestWithParams((u16)pProbe->nSlotIndex, &qry);
        if (pHit != 0) {
            nRet = 3;
            Vec3ScaleAddQ27(pHit->distance, &vecDir, &pProbe->vecPos,
                              &pProbe->vecHit);
            if (pProbe->vecHit.y < pProbe->vecPos.y) {
                nRet = 0;
            }
        }
    }
    return nRet;
}
