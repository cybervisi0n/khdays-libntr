/* State step: posts pose 5, clears flag 0x40 in the high byte of the actor's flags, faces the
 * target when one is set and installs the damped-move step. */

#include "nitro/fx/fx_trig.h"
#include "nitro/fx/fx_vec.h"


#include "game/enemy_common.h"


extern void SetIndexedSlot(void *node, int idx, void *cb);
extern void Ov139_CopyScaleVec3GuardedThenAdvance(void);

struct hw60 { unsigned short lo : 8, hi : 8; };

void Ov139_Pose5ClearHitFlagAimAdvance(int *node) {
    int *state = (int *)node[1];
    int local[3];
    Ov107_PostTagUpdate((Actor *)(*state), 5, 0);
    ((struct hw60 *)(*state + 0x60))->hi &= ~0x40;
    if (state[0x11] != 0) {
        VEC_Subtract((const VecFx32 *)(state[0x11] + 400), (const VecFx32 *)(*state + 0xb0), (VecFx32 *)local);
        int r = FX_Atan2(local[0], local[2]);
        state[3] = r;
        state[2] = r;
    }
    SetIndexedSlot(node, *(signed char *)(node + 8), Ov139_CopyScaleVec3GuardedThenAdvance);
}
