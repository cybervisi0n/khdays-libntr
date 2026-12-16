/* Ov204_BeginPose5Aim: ported from a matched sibling family (same shape, constants and offsets adjusted). */

#include "nitro/fx/fx_trig.h"
#include "nitro/fx/fx_vec.h"


#include "game/enemy_common.h"


extern void SetIndexedSlot(void *node, int idx, void *cb);
extern void Ov204_CopyScaleVec3GuardedThenAdvance(void);

struct hw60 { unsigned short lo : 8, hi : 8; };

void Ov204_BeginPose5Aim(int *node) {
    int *state = (int *)node[1];
    VecFx32 local;
    Ov107_PostTagUpdate((Actor *)(*state), 5, 0);
    ((struct hw60 *)(*state + 0x60))->hi &= ~0x40;
    if (state[0x10] != 0) {
        VEC_Subtract((const VecFx32 *)(state[0x10] + 400), (const VecFx32 *)state[8], &local);
        int r = FX_Atan2(local.x, local.z);
        state[0xe] = r;
        state[0xd] = r;
    }
    SetIndexedSlot(node, *(signed char *)((char *)node + 0x20), Ov204_CopyScaleVec3GuardedThenAdvance);
}
