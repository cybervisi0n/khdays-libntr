/* Target gap helper of the ov237 enemy: the nearest target (020cab14) is kept in the owner's +0x3dc;
 * without one sub-state 2 is requested and -1 returned. Otherwise the gap between the target's
 * +0x190 point and the owner's +0xb0 point less both +0x80 radii (never negative) is returned and
 * the heading to it (020050b4) is stored in +0x14. */

#include "nitro/fx/fx_trig.h"
#include "nitro/fx/fx_vec.h"


#include "nitro/fx/fx.h"

extern int Ov107_FindNearestObject(int a, int b);



int Ov237_TargetGap(int this_) {
    int *state = (int *)(*(int *)(this_ + 4));
    int t = Ov107_FindNearestObject(*state, 0);
    VecFx32 delta;
    int dist, radiusSum;

    *(int *)(*state + 0x3dc) = t;
    if (*(int *)(*state + 0x3dc) == 0) {
        *(signed char *)(*state + 0x1c7) = 2;
        return -1;
    }
    VEC_Subtract((const VecFx32 *)(*(int *)(*state + 0x3dc) + 0x190),
                 (const VecFx32 *)(*state + 0xb0), &delta);
    dist = VEC_Mag(&delta);
    VEC_Normalize(&delta,&delta);
    radiusSum = *(int *)(*(int *)(*state + 0x3dc) + 0x80) + *(int *)(*state + 0x80);
    dist -= radiusSum;
    if (dist < 0) dist = 0;
    *(int *)((int)state + 0x14) = FX_Atan2(delta.x, delta.z);
    return dist;
}
