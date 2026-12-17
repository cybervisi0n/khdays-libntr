/* Dash setup of the ov298 enemy: the +0x10 velocity is (1.0, 0, 1.0) turned by the +0x34 yaw,
 * normalised and scaled by 0x600 in sub-state 7 (0x330 otherwise); the +0x2c/+0x30 yaws follow
 * it. */

#include "nitro/fx/fx_mtx33.h"
#include "nitro/fx/fx_trig.h"
#include "nitro/fx/fx_vec.h"


#include "nitro/fx/fx.h"

extern void ScaleVec3Fx12(int scale, VecFx32 *v, VecFx32 *d);
extern short data_0203d210[];

#define ANG2IDX(a) ((unsigned short)(((long long)(a) * 0x28be60db9391LL + 0x80000000000LL) >> 44) >> 4)

void Ov298_DashSetup(int *node)
{
    int *state = (int *)node[1];
    MtxFx33 mtx;
    unsigned int idx;

    state[4] = 0x1000;
    state[5] = 0;
    state[6] = 0x1000;
    idx = ANG2IDX(state[0xd]);
    MTX_RotY33_(&mtx, data_0203d210[idx * 2], data_0203d210[idx * 2 + 1]);
    MTX_MultVec33((const VecFx32 *)((VecFx32 *)(state + 4)), &mtx, (VecFx32 *)(state + 4));
    VEC_Normalize((const VecFx32 *)(state + 4), (VecFx32 *)(state + 4));
    ScaleVec3Fx12(*(signed char *)(*state + 0x1c6) != 7 ? 0x330 : 0x600, (VecFx32 *)(state + 4), (VecFx32 *)(state + 4));
    state[0xb] = state[0xc] = FX_Atan2(state[4], state[6]);
}
