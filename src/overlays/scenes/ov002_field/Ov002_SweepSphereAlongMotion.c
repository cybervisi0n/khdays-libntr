
#include "nitro/types.h"
#include "game/ov002_collision.h"
#include "game/collision_cast_state.h"
#include "nitro/fx/fx.h"

#include "nitro/fx/fx_vec.h"
#include "stubs.h"

/* Index of the session's local player, or its delegate. */
extern int QueryActiveStateOrDelegate(void);
/* Collision world id of that player's track entry, or -1 when it has none. */
extern int Ov022_GetEntryField66(int nPlayer);
/* Base of one track entry group, which is what the cast runs against. */
extern void *GetTrackEntryBase(int nWorldId);
   /* normalise */

extern void ScaleVec3Fx12(int k, const VecFx32 *v, VecFx32 *out); /* scale */
/* Sweep one sphere; returns the shared hit record, or 0 when nothing was hit. */
/* Surface normal of one face, from its three vertex indices. */
extern void VecFx32FromVecS16(void *model, const short *pIndices, VecFx32 *pOut);

/* Sweep a sphere of radius 0x500 from pStart along pMotion and report the first
 * surface it cannot pass through.
 *
 * The sweep shortens the motion by one radius, then casts up to three times.
 * Each hit goes to the pass-through resolver: when that walks the origin past a
 * surface the sweep is meant to ignore, this loops and casts again from the new
 * origin, excluding whatever the resolver named. The first hit the resolver
 * calls final ends the sweep, and its face normal is written to pOutNormal when
 * the caller asked for one.
 *
 * Returns 1 when a final hit was found, 0 when the sweep ran clear, the player
 * has no collision world, or three casts were not enough.
 *
 * The five stack aggregates are declared in reverse of their frame order: mwcc
 * gives the last one declared the lowest offset. nTry has to lead the scalars to
 * take r6 and leave r7 for the world pointer.
 */
int Ov002_SweepSphereAlongMotion(VecFx32 *pStart, VecFx32 *pMotion, void *pHitPos,
                        VecFx32 *pOutNormal, void *pExclude)
{
    VecFx32 vOrigin;
    VecFx32 vDisp;
    VecFx32 vUnitDir;
    CollCastParams params = {0};
    VecFx32 vNormal;
    void *pPassOwner;
    int nTry;
    void *pWorld;
    int nPlayer;
    int nWorldId;
    int nLen;
    struct unk_struct_Actor_GetRecord *pHit;

    nPlayer = QueryActiveStateOrDelegate();
    nWorldId = Ov022_GetEntryField66(nPlayer);
    pWorld = GetTrackEntryBase((u16)nWorldId);
    vOrigin = *pStart;
    pPassOwner = pExclude;
    if (nPlayer < 0 || nWorldId < 0) {
        return 0;
    }

    if (pOutNormal != 0) {
        pOutNormal->z = 0;
        pOutNormal->y = 0;
        pOutNormal->x = 0;
    }

    VEC_NormalizeRet(pMotion, &vUnitDir);
    nLen = VEC_Mag(pMotion);
    ScaleVec3Fx12(nLen - 0x500, &vUnitDir, &vDisp);

    for (nTry = 0; nTry < 3; nTry++) {
        params.radius = 0x500;
        params.directionIsUnit = 0;
        params.flags = 0xf;
        params.exclude = pPassOwner;
        params.origin = &vOrigin;
        params.direction = &vDisp;
        pHit = Collision_RunSphereCast(pWorld, &params);
        if (pHit == 0) {
            return 0;
        }
        if (Ov002_CollCastResolvePassThrough(1, pHit, pStart, &vUnitDir, &vDisp,
                                &vOrigin, pMotion, pHitPos,
                                &pPassOwner) != 0) {
            if (pOutNormal != 0 && pHit->face != 0) {
                VecFx32FromVecS16(pHit->model, (const short *)((const u8 *)pHit->face + 0x14),
                              &vNormal);
                VEC_Normalize(&vNormal, &vNormal);
                *pOutNormal = vNormal;
            }
            return 1;
        }
    }
    return 0;
}
