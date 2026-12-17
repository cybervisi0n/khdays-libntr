/* AI step: rotates the offset by the heading, runs the contact sweep during its active window and,
 * when the animation ends, queues action 2. */

#include "nitro/fx/fx_mtx33.h"


extern void Ov240_ContactSweep();
extern void SetIndexedSlot(void *obj, int idx, void *value);
extern short data_0203d210[];
void Ov240_stateFixedAngleMatrix(int *node) {
    int *state = (int *)node[1];
    MtxFx33 mtx;
    int angle = (int)(((unsigned)(((long long)(int)(unsigned)state[4] * 0x28be60db9391LL +
                       0x80000000000LL) >> 0x20) << 4) >> 0x10) >> 4;
    MTX_RotY33_(&mtx, (int)data_0203d210[angle * 2], (int)data_0203d210[angle * 2 + 1]);
    MTX_MultVec33((const VecFx32 *)(*(int *)(*state + 0x398) + 0x2c), &mtx, (VecFx32 *)(state + 5));
    {
        int t = state[0xe] + *(int *)(*node + 0x2c);
        state[0xe] = t;
        if (t >= 0x440 && t <= 0x770) Ov240_ContactSweep(state, 0);
    }
    if (*(unsigned char *)(state[1] + 0xad) == 0) {
        *(signed char *)(*state + 0x1c7) = 2;
        SetIndexedSlot(node, *(signed char *)(node + 8), 0);
    }
}
