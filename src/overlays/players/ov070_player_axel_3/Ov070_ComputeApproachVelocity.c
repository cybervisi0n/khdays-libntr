
#include "nitro/fx/fx.h"
#include "game/engine.h"





extern void ScaleVec3Fx12(int scale, VecFx32 *src, VecFx32 *dst);


/* Approach-solver: advance the approach timer (+4 += param_4), take the target
 * offset, blend the current facing toward it with a rotation-limited step whose
 * magnitude eases in over the first 0x6000 of the timer, then scale by the entity's
 * base speed (1.5x in the alt mode) and write the resulting velocity to param_1. */

#include "nitro/fx/fx_cp.h"
#include "nitro/fx/fx_mtx33.h"
#include "nitro/fx/fx_vec.h"

void Ov070_ComputeApproachVelocity(VecFx32 *param_1, int param_2, int param_3, int param_4) {
    struct { int mtx[9]; VecFx32 v24; VecFx32 v30; VecFx32 v3c; } f;
    int *iVar1 = *(int **)(param_3 + 0x138);
    int t;

    *(int *)(param_3 + 4) += param_4;
    f.v3c = *(VecFx32 *)(param_3 + 0xcc);
    VEC_Add((const VecFx32 *)&f.v3c, (const VecFx32 *)(param_3 + 0x1c), (VecFx32 *)&f.v3c);
    VEC_Subtract((const VecFx32 *)&f.v3c, (const VecFx32 *)(param_3 + 0x10), (VecFx32 *)&f.v24);
    VEC_Normalize((const VecFx32 *)&f.v24, (VecFx32 *)&f.v24);
    MTX_RotY33_((MtxFx33 *)f.mtx, 0x1000, 0);
    MTX_MultVec33((const VecFx32 *)&f.v24, (const MtxFx33 *)f.mtx, (VecFx32 *)&f.v30);
    if (*(int *)(param_3 + 4) < 0x6000) {
        int r = FX_Div((*(int *)(param_3 + 4) / 3) * 3, 0x6000);
        t = (r / 8) + 0x1000;
    } else {
        t = 0x1000;
    }
    ScaleVec3Fx12(t, &f.v30, &f.v30);
    VEC_MultAdd(0x1000 - t, &f.v24, &f.v30, &f.v24);
    VEC_Normalize((const VecFx32 *)&f.v24, (VecFx32 *)&f.v24);
    {
        int mode = GetFrameRateMode();
        int sc;
        if (mode == 1) {
            sc = (iVar1[4] * 3) / 2;
        } else {
            sc = iVar1[4];
        }
        ScaleVec3Fx12(sc, &f.v24, &f.v24);
    }
    *param_1 = f.v24;
}
