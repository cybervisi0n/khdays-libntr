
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
/* Cast one ray; returns the shared hit record, or 0 when nothing was hit. */
/* Surface normal of one face, from its three vertex indices. */
extern void VecFx32FromVecS16(void *model, const short *pIndices, VecFx32 *pOut);

/* Cast a ray from pStart along pMotion and report the first surface it cannot
 * pass through, ignoring anything close to horizontal.
 *
 * The ray twin of the sphere sweep: same three-try loop, same pass-through
 * resolver, but the direction is the caller's motion unshortened and no cast
 * radius is set. The extra rule is the normal filter -- a surface whose normal
 * has a Y component inside +/-0x100 is treated as not worth reporting, so the
 * loop casts again past it rather than answering with it.
 *
 * Returns 1 when a final hit was found, 0 when the ray runs clear, the player
 * has no collision world, or three casts were not enough.
 */
int Ov002_CastRayAlongMotion(VecFx32 *pStart, VecFx32 *pMotion, void *pHitPos,
                        VecFx32 *pOutNormal, void *pExclude)
{
    VecFx32 vOrigin;
    VecFx32 vDir;
    VecFx32 vUnitDir;
    CollCastParams params = {0};
    VecFx32 vNormal;
    void *pPassOwner;
    int nTry;
    void *pWorld;
    int nPlayer;
    int nWorldId;
    struct unk_struct_Actor_GetRecord *pHit;

    nPlayer = QueryActiveStateOrDelegate();
    nWorldId = Ov022_GetEntryField66(nPlayer);
    pWorld = GetTrackEntryBase((u16)nWorldId);
    vOrigin = *pStart;
    pPassOwner = pExclude;
    vDir = *pMotion;
    if (nPlayer < 0 || nWorldId < 0) {
        return 0;
    }

    if (pOutNormal != 0) {
        pOutNormal->z = 0;
        pOutNormal->y = 0;
        pOutNormal->x = 0;
    }

    VEC_NormalizeRet(pMotion, &vUnitDir);

    for (nTry = 0; nTry < 3; nTry++) {
        params.origin = &vOrigin;
        params.direction = &vDir;
        params.directionIsUnit = 0;
        params.flags = 0xf;
        params.exclude = pPassOwner;
        pHit = Collision_RunRayCast(pWorld, &params);
        if (pHit == 0) {
            return 0;
        }
        if (Ov002_CollCastResolvePassThrough(0, pHit, pStart, &vUnitDir, &vDir,
                                &vOrigin, pMotion, pHitPos,
                                &pPassOwner) != 0) {
            if (pOutNormal != 0 && pHit->face != 0) {
                VecFx32FromVecS16(pHit->model, (const short *)((const u8 *)pHit->face + 0x14),
                              &vNormal);
                VEC_Normalize(&vNormal, &vNormal);
                if (vNormal.y < 0x100 && vNormal.y > -0x100) {
                    continue;
                }
                *pOutNormal = vNormal;
            }
            return 1;
        }
    }
    return 0;
}
