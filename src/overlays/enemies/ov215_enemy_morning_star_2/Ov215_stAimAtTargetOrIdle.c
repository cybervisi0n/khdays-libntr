/* State step: without a target queues action 2 and ends the step; otherwise faces it (recording the
 * distance), posts pose 3, sends a state update and installs the next step. */

#include "nitro/fx/fx_trig.h"
#include "nitro/fx/fx_vec.h"


#include "game/enemy_common.h"

extern void SetIndexedSlot(void *obj, int idx, void *value);


extern void Ov107_BuildAndSendUpdate();
extern void Ov215_stEnterSetFlag40(void);

void Ov215_stAimAtTargetOrIdle(int *node) {
    int *state = (int *)node[1];
    VecFx32 buf;
    int target = state[2];
    if (target == 0) {
        *(signed char *)(*state + 0x1c7) = 2;
        SetIndexedSlot(node, *(signed char *)(node + 8), (void *)0);
        return;
    }
    VEC_Subtract((const VecFx32 *)(target + 0x190), (const VecFx32 *)(*state + 0xb0), (VecFx32 *)&buf);
    buf.y = 0;
    state[0x12] = VEC_Mag((const VecFx32 *)&buf);
    VEC_Normalize((const VecFx32 *)&buf, (VecFx32 *)&buf);
    {
        int angle = FX_Atan2(buf.x, buf.z);
        state[0x13] = angle;
        state[0x11] = angle;
    }
    Ov107_PostTagUpdate((Actor *)(*state), 3, 0);
    Ov107_BuildAndSendUpdate(*state, 0x129, 6, state[4]);
    SetIndexedSlot(node, *(signed char *)(node + 8), Ov215_stEnterSetFlag40);
}
