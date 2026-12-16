/* AI step: rotates the part's offset (+0x390 + 0x2c) by the heading into the step vector; when the
 * model's animation ends, queues action 8 and clears the step handler. */

#include "nitro/fx/fx_mtx33.h"


extern void SetIndexedSlot(void *obj, int idx, void *value);
extern short data_0203d210[];
void Ov129_stateFixedAngleMatrix(int *node) {
    int *state = (int *)node[1];
    MtxFx33 mtx;
    int angle = (int)(((unsigned)(((long long)(int)(unsigned)state[9] * 0x28be60db9391LL +
                       0x80000000000LL) >> 0x20) << 4) >> 0x10) >> 4;
    MTX_RotY33_(&mtx, (int)data_0203d210[angle * 2], (int)data_0203d210[angle * 2 + 1]);
    MTX_MultVec33((const VecFx32 *)(*(int *)(*state + 0x390) + 0x2c), &mtx, (VecFx32 *)(state + 6));
    if (*(unsigned char *)(state[1] + 0xad) == 0) {
        *(signed char *)(*state + 0x1c7) = 8;
        SetIndexedSlot(node, *(signed char *)(node + 8), 0);
    }
}
