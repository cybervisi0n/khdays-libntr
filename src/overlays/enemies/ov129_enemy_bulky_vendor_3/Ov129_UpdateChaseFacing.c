/* Per-tick facing update for the ov129 chaser. Acquires the current target and
   records it; if there is none the tick does nothing. Otherwise it takes the
   unit vector from the node's position to the target and the unit vector from
   the owner's anchor to that position, weights the two by how far along the
   run the node already is, and stores the atan2 of the blended direction as
   the new facing angle. */

#include "nitro/fx/fx_cp.h"
#include "nitro/fx/fx_trig.h"
#include "nitro/fx/fx_vec.h"


struct ChaseNode {
    char *pSelf;        /* 0x00 */
    char pad04[4];
    char *pTarget;      /* 0x08 */
    char pad0c[8];
    VecFx32 *pPos;      /* 0x14 */
    char pad18[16];
    int nFacing28;      /* 0x28 */
};

struct SpinState {
    char *pActor;               /* 0x00 */
    struct ChaseNode *pChase;   /* 0x04 */
};

extern char *Ov107_FindNearestObject(char *pSelf, int nFlags);


extern long long FX_DivFx64c(int nNum, int nDen);


void Ov129_UpdateChaseFacing(struct SpinState *pState)
{
    struct ChaseNode *nd;
    VecFx32 vToTarget;
    VecFx32 vFromAnchor;
    VecFx32 vBlend;
    int nNear;
    int nFar;
    long long qNear;
    long long qFar;

    nd = pState->pChase;
    nd->pTarget = Ov107_FindNearestObject(nd->pSelf, 0);
    if (nd->pTarget == 0) {
        return;
    }

    VEC_Subtract(nd->pPos, (const VecFx32 *)(nd->pTarget + 0x74), &vToTarget);
    nNear = VEC_Mag(&vToTarget);
    VEC_Normalize(&vToTarget, &vToTarget);
    VEC_Subtract((const VecFx32 *)(nd->pSelf + 0x190), nd->pPos, &vFromAnchor);
    nFar = VEC_Mag(&vFromAnchor);
    VEC_Normalize(&vFromAnchor, &vFromAnchor);

    qNear = FX_DivFx64c(nNear, nNear + nFar);
    qFar = 0x100000000LL - qNear;

    vToTarget.x = (int)(((qNear * (long long)vToTarget.x) + 0x80000000LL) >> 32);
    vToTarget.y = (int)(((qNear * (long long)vToTarget.y) + 0x80000000LL) >> 32);
    vToTarget.z = (int)(((qNear * (long long)vToTarget.z) + 0x80000000LL) >> 32);
    vFromAnchor.x = (int)(((qFar * (long long)vFromAnchor.x) + 0x80000000LL) >> 32);
    vFromAnchor.y = (int)(((qFar * (long long)vFromAnchor.y) + 0x80000000LL) >> 32);
    vFromAnchor.z = (int)(((qFar * (long long)vFromAnchor.z) + 0x80000000LL) >> 32);

    VEC_Add(&vToTarget, &vFromAnchor, &vBlend);
    VEC_Normalize(&vBlend, &vBlend);
    nd->nFacing28 = FX_Atan2(vBlend.x, vBlend.z);
}
