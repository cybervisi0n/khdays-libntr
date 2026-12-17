/* AI step: ends when the target is gone; queues action 2 when the animation ends; otherwise keeps
 * the offset rotated by the heading. */

#include "nitro/fx/fx_mtx33.h"


extern int Ov276_DistanceToTarget();
extern void SetIndexedSlot(void *obj, int idx, void *value);
extern short data_0203d210[];
void Ov276_stateFixedAngleMatrix(int *node) {
    int *state = (int *)node[1];
    if (Ov276_DistanceToTarget(node) < 0) {
        SetIndexedSlot(node, *(signed char *)(node + 8), 0);
        return;
    }
    if (*(unsigned char *)(state[1] + 0xad) == 0) {
        *(signed char *)(*state + 0x1c7) = 2;
        SetIndexedSlot(node, *(signed char *)(node + 8), 0);
        return;
    }
    if (state[0x17] == 0) {
        MtxFx33 mtx;
        int angle = (int)(((unsigned)(((long long)(int)(unsigned)state[0x10] * 0x28be60db9391LL +
                           0x80000000000LL) >> 0x20) << 4) >> 0x10) >> 4;
        MTX_RotY33_(&mtx, (int)data_0203d210[angle * 2], (int)data_0203d210[angle * 2 + 1]);
        MTX_MultVec33((const VecFx32 *)(*(int *)(*state + 0x470) + 0x2c), &mtx, (VecFx32 *)(state + 4));
    }
}
