/* State step: posts pose 3, faces the target when one is set, starts the action resource's
 * animation and installs the offset-tracking step. */

#include "nitro/fx/fx_trig.h"
#include "nitro/fx/fx_vec.h"


#include "game/enemy_common.h"


extern void SetIndexedSlot(void *node, int idx, void *cb);
extern void Ov151_AiTrackOffsetUntilLanded(void);

void Ov151_Pose3AimYawAdvance(int *node) {
    int *state = (int *)node[1];
    int local[3];
    Ov107_PostTagUpdate((Actor *)(*state), 3, 0);
    if (state[0xf] != 0) {
        VEC_Subtract((const VecFx32 *)(state[0xf] + 0x190), (const VecFx32 *)state[0x10], (VecFx32 *)local);
        int r = FX_Atan2(local[0], local[2]);
        state[3] = r;
        state[2] = r;
    }
    Ov107_StartAnim(*(int *)(*state + 0x3cc), 0, 0);
    SetIndexedSlot(node, *(signed char *)(node + 8), Ov151_AiTrackOffsetUntilLanded);
}
