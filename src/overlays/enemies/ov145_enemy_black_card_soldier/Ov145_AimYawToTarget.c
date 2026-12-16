/* Turns the heading toward the stored point, or toward the target when there is no point. */

#include "nitro/fx/fx_trig.h"
#include "nitro/fx/fx_vec.h"




void Ov145_AimYawToTarget(int *state) {
    int local[3];
    if (state[0x13] != 0) {
        VEC_Subtract((const VecFx32 *)(state + 6), (const VecFx32 *)(*state + 0x74), (VecFx32 *)local);
    } else {
        if (state[1] == 0) return;
        VEC_Subtract((const VecFx32 *)(state[1] + 0x74), (const VecFx32 *)(*state + 0x74), (VecFx32 *)local);
    }
    state[0xd] = FX_Atan2(local[0], local[2]);
}
