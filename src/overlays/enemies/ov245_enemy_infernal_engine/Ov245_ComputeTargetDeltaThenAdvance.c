/* AI step: posts pose 3, turns towards the target and continues with the glide tick. */

#include "nitro/fx/fx_trig.h"
#include "nitro/fx/fx_vec.h"


#include "game/enemy_common.h"

struct v3 { int x, y, z; };

extern void SetIndexedSlot(void *node, int idx, void *value);
extern void Ov245_GlideTick_2(void);

void Ov245_ComputeTargetDeltaThenAdvance(int *node) {
    int *state = (int *)node[1];
    struct v3 buf;
    Ov107_PostTagUpdate((Actor *)(*state), 3, 0);
    int obj = state[0x11];
    if (obj != 0) {
        VEC_Subtract((const VecFx32 *)((const void *)(obj + 0x190)), (const VecFx32 *)((const void *)(*state + 0xb0)), (VecFx32 *)&buf);
        state[4] = state[5] = FX_Atan2(buf.x, buf.z);
    }
    SetIndexedSlot(node, *(signed char *)((char *)node + 0x20), Ov245_GlideTick_2);
}
