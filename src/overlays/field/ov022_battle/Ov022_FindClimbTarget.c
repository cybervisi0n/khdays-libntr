/* Ov022_FindClimbTarget -- look for a climbable ledge in front of the actor
 * and, when one is found, store its top as the ground target and the
 * facing to take; returns 1 on success.
 *
 * The climb meter must have reached 15.0 (else it grows by the area frame)
 * and the actor needs a slot; a floor closer than 0.875 below the actor
 * refuses. A sphere of 0.125 is cast along the facing from 1.5 above the
 * actor: the wall hit must belong to an owner with a live 0x158 word, not
 * be the excluded one, and face the actor (dot below -0.2). From the actor
 * pushed 2.0 out of the wall a second sphere of 0.3 is cast 3.0 back into
 * it with the same checks (dot below -0.8); the wall polygon's near-level
 * edges (|normal.y| <= 0.7) must all have the actor on their inside. The
 * hit record is kept in the ground block, the wall normal flattened and
 * reversed into the climb direction, the hit point moved 0.5 along it and
 * the ground 1.45 above it is searched: none, or a tag-3 surface among its
 * slots 1..2, refuses; three 0.28 spheres 0.48 above the ground point,
 * turned +90, -90 and 0 degrees from the climb direction (the last also
 * stepping back), must all be clear; the ground must sit between the actor
 * and 2.25 above it (a tolerance of 0.19 past that); a 10.0 ray down from
 * the wall point at the actor's centre height must not find a floor within
 * 2.75. Then the climb angle is the wall normal's heading, the actor's
 * 0x26b0 reach turned to it and added to the wall point gives the target.
 */

#include "nitro/fx/fx_mtx33.h"
#include "game/collision_object.h"
#include "game/actor_record.h"
#include "nitro/fx/fx_trig.h"
#include "nitro/fx/fx_vec.h"


#include "nitro/types.h"

typedef struct {
    short x;
    short y;
    short z;
} VecS16;
/* Ov022ActorNode */
struct ActorNode {
    u8 pad00[0x80];
    u16 nAngle;                  /* 0x80 */
};

/* HitPassOwner */
struct HitPassOwner {
    u8 pad000[0x158];
    void *pElement;              /* 0x158 */
};

/* HitState */
/* HitEdge: one polygon edge of a HitInfo */
struct HitEdge {
    VecS16 vecNormal;            /* 0x00 */
    u8 pad06[6];
};

/* HitInfo: the collision polygon a hit points at */
struct HitInfo {
    u8 pad00[0x12];
    u16 nEdgeCount;              /* 0x12 */
    short nX;                    /* 0x14: the packed normal */
    short nY;                    /* 0x16 */
    short nZ;                    /* 0x18 */
    u8 pad1a[6];
    struct HitEdge aEdges[4];    /* 0x20 */
    VecFx32 aPoints[4];          /* 0x50 */
    u8 aSurfaceSlots[4];         /* 0x80 */
};

/* Hit: the collision record a cast returns (0x98 bytes; the ground block keeps a copy) */
/* CollSurfaceAttr */
/* CollCastParams */
/* Ov022GroundBlock */
struct GroundBlock {
    VecFx32 vec;                 /* 0x00 */
    struct unk_struct_Actor_GetRecord hit;              /* 0x0c */
    int nStepScratch;            /* 0xa4 */
    u16 nFacingAngle;            /* 0xa8 */
    u8 padaa[2];
};

/* Ov022Actor */
struct Actor {
    u8 pad0000[0x20];
    struct ActorNode *pNode;     /* 0x0020 */
    u8 pad0024[0x42];
    short nSlotIndex;            /* 0x0066 */
    u8 pad0068[0x9c];
    int nFloorY;                 /* 0x0104 */
    u8 pad0108[4];
    int nHasFloor;               /* 0x010c */
    u8 pad0110[0x37c];
    VecFx32 vecAim;              /* 0x048c */
    u8 pad0498[0x120];
    struct GroundBlock ground;   /* 0x05b8 */
    u8 pad0664[0x2048];
    int nCenterY;                /* 0x26ac */
    int nClimbReach;             /* 0x26b0 */
    u8 pad26b4[0x406];
    short nAnimStep;            /* 0x2aba */
};

#define CLIMB_READY 0xf000
#define FLOOR_NEAR 0xe00
#define CAST_RAISE 0x1800
#define WALL_RADIUS 0x200
#define WALL_FACING -0x333
#define WALL_PUSH 0x2000
#define BACK_REACH 0x3000
#define BACK_RADIUS 0x4cd
#define BACK_FACING -0xccd
#define EDGE_TILT -0xb33
#define STEP_IN 0x800
#define GROUND_RAISE 0x1733
#define TAG_NO_CLIMB 3
#define PROBE_RAISE 0x7b3
#define PROBE_RADIUS 0x480
#define TOP_MAX 0x2400
#define TOP_TOLERANCE 0x300
#define WALL_BACK -0x1c0
#define RAY_DROP 0xa000
#define FLOOR_MIN 0x2c00

extern const short data_0203d210[];               /* kFxSinCosTable: sin, cos pairs */
extern const short data_0203e110[];               /* kFxSinCosTable entry 960 (+0xfc: entry 1023, ~90 degrees) */
extern const short data_02040210[];               /* kFxSinCosTable entry 3072 (270 degrees) */


extern void ScaleVec3Fx12(int nScale, VecFx32 *pIn, VecFx32 *pOut);             /* ScaleVec3Fx12 */
extern void (*data_02042910[])(void);
extern void VecFx32FromVecS16(void *pModel, VecS16 *pPacked, VecFx32 *pOut);        /* VecFx32FromVecS16 */

extern void Vec3ScaleAddQ27(int nT, VecFx32 *pDir, VecFx32 *pFrom, VecFx32 *pOut); /* Vec3ScaleAddQ27 */


                         /* VEC_Normalize */
extern int Ov022_FindGroundUnder(int slot, const VecFx32 *pos, VecFx32 *out,
                                struct unk_struct_Actor_GetRecord **hit);


/* Keep the signed 16-bit return and explicit inline: changing the return to
 * int changes MWCC 3.0/139's register allocation/spill scheduling. The lookups
 * below are written at their case sites; the const declarations allow MWCC
 * to hoist these invariant table reads before the loop. */
static inline short Ov022_ClimbReadTrig16(const short *table, int index)
{
    return table[index];
}
int Ov022_FindClimbTarget(struct Actor *pActor)
{
    VecFx32 vecPos;
    VecFx32 vecHit;
    VecFx32 vecDir;
    VecFx32 vecClimb;
    VecFx32 vecFrom;
    VecFx32 vecNormal;
    VecFx32 vecTo;
    VecFx32 vecOff;
    CollCastParams params = {0};
    MtxFx33 mtx;
    VecFx32 vecDelta;
    VecFx32 vecEdge;
    VecFx32 vecProbe;
    VecFx32 vecRot;
    VecFx32 vecDown;
    int foundGround;
    struct unk_struct_Actor_GetRecord *groundHit;
    struct unk_struct_Actor_GetRecord *pHit;
    CollisionObject *pState;
    struct unk_struct_Actor_GetRecord_entry *pAttr;
    int nTrig;
    int i;
    int nDiff;
    int nTop;
    int nLimit;
    short nSinA;
    short nCosA;
    short nSinB;
    short nCosB;
    short nSinC;
    short nCosC;

    if (pActor->ground.nStepScratch < CLIMB_READY) {
        pActor->ground.nStepScratch += pActor->nAnimStep;
        return 0;
    }
    if (pActor->nSlotIndex < 0) {
        return 0;
    }
    vecPos = pActor->vecAim;
    if (pActor->nHasFloor != 0 && pActor->vecAim.y - pActor->nFloorY < FLOOR_NEAR) {
        return 0;
    }
    vecFrom = vecPos;
    vecFrom.y += CAST_RAISE;
    nTrig = ((u16)(pActor->pNode->nAngle - 0x8000) >> 4) * 2;
    vecDir.x = -data_0203d210[nTrig];
    vecDir.y = 0;
    vecDir.z = -data_0203d210[nTrig + 1];
    ScaleVec3Fx12(VEC_Mag(&vecDir), &vecDir, &vecDir);
    pHit = EntityMgr_RunSphereCast((u16)pActor->nSlotIndex, &vecFrom, &vecDir, WALL_RADIUS, 0);
    if (pHit == 0) {
        return 0;
    }
    pState = pHit->object;
    if (pState != 0) {
        if (pState->owner == 0 || ((struct HitPassOwner *)pState->owner)->pElement == 0) {
            return 0;
        }
        if ((const void *)pState->vtable1c == (const void *)data_02042910) {
            return 0;
        }
    }
    VecFx32FromVecS16(pHit->model, (VecS16 *)&((struct HitInfo *)pHit->face)->nX, &vecNormal);
    if (VEC_DotProduct(&vecNormal, &vecDir) > WALL_FACING) {
        return 0;
    }
    Vec3ScaleAddQ27(pHit->distance, &vecDir, &vecFrom, &vecHit);
    vecTo = vecHit;
    vecTo = vecFrom;
    VEC_MultAdd(WALL_PUSH, &vecNormal, &vecTo, &vecTo);
    vecDir.x = -vecNormal.x;
    vecDir.y = 0;
    vecDir.z = -vecNormal.z;
    ScaleVec3Fx12(BACK_REACH, &vecDir, &vecDir);
    pHit = EntityMgr_RunSphereCast((u16)pActor->nSlotIndex, &vecTo, &vecDir, BACK_RADIUS,
                                   pActor->pNode);
    if (pHit == 0) {
        return 0;
    }
    pState = pHit->object;
    if (pState != 0) {
        if (pState->owner == 0 || ((struct HitPassOwner *)pState->owner)->pElement == 0) {
            return 0;
        }
        if ((const void *)pState->vtable1c == (const void *)data_02042910) {
            return 0;
        }
    }
    VecFx32FromVecS16(pHit->model, (VecS16 *)&((struct HitInfo *)pHit->face)->nX, &vecNormal);
    if (VEC_DotProduct(&vecNormal, &vecDir) > BACK_FACING) {
        return 0;
    }
    if (((struct HitInfo *)pHit->face) != 0) {
        for (i = 0; i < ((struct HitInfo *)pHit->face)->nEdgeCount; i++) {
            VecFx32FromVecS16(pHit->model, &((struct HitInfo *)pHit->face)->aEdges[i].vecNormal, &vecEdge);
            if (vecEdge.y <= -EDGE_TILT && vecEdge.y >= EDGE_TILT) {
                VEC_Subtract(&vecFrom, (const VecFx32 *)&((struct HitInfo *)pHit->face)->aPoints[i], &vecDelta);
                if (VEC_DotProduct(&vecEdge, &vecDelta) <= 0) {
                    return 0;
                }
            }
        }
    }
    Vec3ScaleAddQ27(pHit->distance, &vecDir, &vecTo, &vecHit);
    vecTo = vecHit;
    pActor->ground.hit = *pHit;
    vecNormal.y = 0;
    VEC_Normalize(&vecNormal, &vecNormal);
    vecClimb.x = -vecNormal.x;
    vecClimb.y = 0;
    vecClimb.z = -vecNormal.z;
    VEC_MultAdd(STEP_IN, &vecClimb, &vecHit, &vecHit);
    vecFrom = vecHit;
    vecHit.y += GROUND_RAISE;
    groundHit = 0;
    foundGround = Ov022_FindGroundUnder(pActor->nSlotIndex, &vecHit, &vecHit, &groundHit);
    if (foundGround != 0 && groundHit != 0) {
        for (i = 1; i < 3; i++) {
            pAttr = Actor_GetRecord(groundHit, ((const struct HitInfo *)groundHit->face)->aSurfaceSlots[i]);
            if (pAttr != 0 && pAttr->tags[0] == TAG_NO_CLIMB) {
                foundGround = 0;
                break;
            }
        }
    }
    if (foundGround != 0) {
        vecProbe = vecHit;
        vecProbe.y += PROBE_RAISE;
        params.radius = PROBE_RADIUS;
        params.origin = &vecProbe;
        params.direction = &vecRot;
        params.directionIsUnit = 1;
        params.flags = 0;
        params.exclude = 0;
        for (i = 0; i < 3; i++) {
            switch (i) {
            case 0:
                nCosA = Ov022_ClimbReadTrig16(data_0203e110, 0x7f);
                nSinA = Ov022_ClimbReadTrig16(data_0203e110, 0x7e);
                MTX_RotY33_(&mtx, nSinA, nCosA);
                break;
            case 1:
                nCosB = Ov022_ClimbReadTrig16(data_02040210, 1);
                nSinB = Ov022_ClimbReadTrig16(data_02040210, 0);
                MTX_RotY33_(&mtx, nSinB, nCosB);
                break;
            case 2:
                nCosC = Ov022_ClimbReadTrig16(data_0203d210, 1);
                nSinC = Ov022_ClimbReadTrig16(data_0203d210, 0);
                MTX_RotY33_(&mtx, nSinC, nCosC);
                MTX_MultVec33((const VecFx32 *)&vecClimb, &mtx, (VecFx32 *)&vecRot);
                ScaleVec3Fx12(PROBE_RADIUS, &vecRot, &vecRot);
                vecProbe.x -= vecRot.x;
                vecProbe.z -= vecRot.z;
                break;
            }
            MTX_MultVec33((const VecFx32 *)&vecClimb, &mtx, (VecFx32 *)&vecRot);
            ScaleVec3Fx12(PROBE_RADIUS, &vecRot, &vecRot);
            if (EntityMgr_SphereCastWithParams((u16)pActor->nSlotIndex, &params) != 0) {
                foundGround = 0;
                break;
            }
        }
    }
    if (foundGround != 0) {
        nLimit = vecPos.y + TOP_MAX;
        if (nLimit < vecHit.y) {
            nDiff = vecHit.y - nLimit;
            if (nDiff < 0) {
                nDiff = -nDiff;
            }
            if (nDiff > TOP_TOLERANCE) {
                foundGround = 0;
            }
        } else if (vecPos.y > vecHit.y) {
            foundGround = 0;
        }
    }
    if (foundGround != 0) {
        vecTo.y = vecHit.y - pActor->nCenterY;
        VEC_MultAdd(WALL_BACK, &vecClimb, &vecTo, &vecTo);
        vecDown.x = 0;
        vecDown.y = -RAY_DROP;
        vecDown.z = 0;
        params.origin = &vecTo;
        params.direction = &vecDown;
        params.flags = 0;
        params.exclude = 0;
        params.directionIsUnit = 1;
        pHit = EntityMgr_RayCastWithParams((u16)pActor->nSlotIndex, &params);
        if (pHit != 0) {
            nTop = vecTo.y + pActor->nCenterY;
            Vec3ScaleAddQ27(pHit->distance, &vecDown, &vecTo, &vecHit);
            nDiff = nTop - vecHit.y;
            if (nDiff < 0) {
                nDiff = -nDiff;
            }
            if (nDiff < FLOOR_MIN) {
                foundGround = 0;
            }
        }
        if (foundGround != 0) {
            pActor->ground.nFacingAngle = FX_Atan2Idx(vecNormal.x, vecNormal.z);
            nTrig = (pActor->ground.nFacingAngle >> 4) * 2;
            MTX_RotY33_(&mtx, data_0203d210[nTrig], data_0203d210[nTrig + 1]);
            vecOff.x = pActor->nClimbReach;
            vecOff.y = 0;
            vecOff.z = 0;
            MTX_MultVec33((const VecFx32 *)&vecOff, &mtx, (VecFx32 *)&vecOff);
            VEC_Add(&vecTo, &vecOff, (VecFx32 *)&pActor->ground.vec);
            return 1;
        }
    }
    return 0;
}
