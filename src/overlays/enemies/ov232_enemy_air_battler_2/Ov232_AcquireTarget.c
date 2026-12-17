/* Ov232_AcquireTarget -- acquire a target and cache the range and bearing to it.
 * Asks Ov107_FindNearestObject for a target; without one the owner is dropped into state 2
 * (+0x1c7) and the caller told nothing was found.
 * With one, the offset from the owner (+0xb0) to the target (+0x190) is cached at +0x3c, and
 * from it: the gap at +0x20 -- the raw separation less both bodies' radii (+0x80 each), floored
 * at zero so touching bodies read 0 -- and the bearing at +0x1c, from the x/z components only. */

#include "nitro/fx/fx_trig.h"
#include "nitro/fx/fx_vec.h"

extern int Ov107_FindNearestObject(int owner, int kind);



int Ov232_AcquireTarget(int self) {
    int *ctx;

    ctx = *(int **)(self + 4);
    ctx[5] = Ov107_FindNearestObject(ctx[0], 0);
    if (ctx[5] == 0) {
        *(unsigned char *)(ctx[0] + 0x1c7) = 2;
        return 0;
    }

    VEC_Subtract((const VecFx32 *)((const int *)(ctx[5] + 0x190)), (const VecFx32 *)((const int *)(ctx[0] + 0xb0)), (VecFx32 *)&ctx[0xf]);
    ctx[8] = VEC_Mag((const VecFx32 *)&ctx[0xf]);
    VEC_Normalize((const VecFx32 *)&ctx[0xf],(VecFx32 *)&ctx[0xf]);
    ctx[8] = ctx[8] - (*(int *)(ctx[5] + 0x80) + *(int *)(ctx[0] + 0x80));
    if (ctx[8] < 0) {
        ctx[8] = 0;
    }
    ctx[7] = FX_Atan2(ctx[0xf], ctx[0x11]);
    return 1;
}
