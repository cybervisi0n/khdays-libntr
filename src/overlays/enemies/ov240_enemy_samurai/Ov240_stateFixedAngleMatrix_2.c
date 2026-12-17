#include "stubs.h"

/* AI step: turns towards the target, rotates the offset and, once close enough, queues action 2. */

#include "nitro/fx/fx_mtx33.h"
#include "nitro/fx/fx_trig.h"
#include "nitro/fx/fx_vec.h"




extern void SetIndexedSlot(void *obj, int idx, void *value);
extern short data_0203d210[];
void Ov240_stateFixedAngleMatrix_2(int *node) {
    int *state = (int *)node[1];
    VecFx32 buf;
    MtxFx33 mtx;
    int obj0, diff, angle;
    VEC_Subtract((const VecFx32 *)(*state + 0x190), (const VecFx32 *)state[2], &buf);
    state[4] = FX_Atan2(buf.x, buf.z);
    obj0 = *state;
    diff = VEC_NormalizeRet(&buf, &buf) - *(int *)(obj0 + 0x80);
    angle = (int)(((unsigned)(((long long)(int)(unsigned)state[4] * 0x28be60db9391LL +
                   0x80000000000LL) >> 0x20) << 4) >> 0x10) >> 4;
    MTX_RotY33_(&mtx, (int)data_0203d210[angle * 2], (int)data_0203d210[angle * 2 + 1]);
    MTX_MultVec33((const VecFx32 *)(*(int *)(*state + 0x398) + 0x2c), &mtx, (VecFx32 *)(state + 5));
    if (diff < 0x2000) {
        *(signed char *)(*state + 0x1c7) = 2;
        SetIndexedSlot(node, *(signed char *)(node + 8), 0);
    }
}
