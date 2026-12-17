/* Ov239_AimAndSteerTick: ported from a matched sibling family (same shape, constants and offsets adjusted). */

#include "nitro/fx/fx_mtx33.h"
#include "nitro/fx/fx_trig.h"
#include "nitro/fx/fx_vec.h"



extern void SetIndexedSlot(void *obj, int idx, void *value);
extern short data_0203d210[];
void Ov239_AimAndSteerTick(int *node) {
    int *state = (int *)node[1];
    MtxFx33 mtx;
    int buf[3];
    int obj0, diff, angle;
    VEC_Subtract((const VecFx32 *)(*state + 0x190), (const VecFx32 *)state[2], (VecFx32 *)buf);
    state[4] = FX_Atan2(buf[0], buf[2]);
    obj0 = *state;
    diff = VEC_Mag((const VecFx32 *)buf) - *(int *)(obj0 + 0x80);
    VEC_Normalize((const VecFx32 *)buf,(VecFx32 *)buf);
    angle = (int)(((unsigned)(((long long)(int)(unsigned)state[4] * 0x28be60db9391LL +
                   0x80000000000LL) >> 0x20) << 4) >> 0x10) >> 4;
    MTX_RotY33_(&mtx, (int)data_0203d210[angle * 2], (int)data_0203d210[angle * 2 + 1]);
    MTX_MultVec33((const VecFx32 *)(*(int *)(*state + 0x398) + 0x2c), &mtx, (VecFx32 *)(state + 5));
    if (diff < 0x2000) {
        *(signed char *)(*state + 0x1c7) = 2;
        SetIndexedSlot(node, *(signed char *)(node + 8), 0);
    }
}
