/* State step: without a target queues action 2 and ends the step; otherwise faces it, posts pose 3,
 * sends a state update and installs the next step. */

#include "nitro/fx/fx_trig.h"
#include "nitro/fx/fx_vec.h"


#include "game/enemy_common.h"



extern void Ov107_BuildAndSendUpdate(int a, int b, int c, int d);
extern void SetIndexedSlot(void *node, int idx, void *cb);
extern void Ov217_stEnterSetFlag40(void);

void Ov217_ComputeAimAngleThenAction6(int *node) {
    int *state = (int *)node[1];
    int v[3];
    int r;
    if (state[2] == 0) {
        *(signed char *)(*state + 0x1c7) = 2;
        SetIndexedSlot(node, *(signed char *)(node + 8), 0);
        return;
    }
    VEC_Subtract((const VecFx32 *)(state[2] + 0x190), (const VecFx32 *)(*state + 0xb0), (VecFx32 *)v);
    v[1] = 0;
    state[0x12] = VEC_Mag((const VecFx32 *)v);
    VEC_Normalize((const VecFx32 *)v, (VecFx32 *)v);
    r = FX_Atan2(v[0], v[2]);
    state[0x13] = r;
    state[0x11] = r;
    Ov107_PostTagUpdate((Actor *)(*state), 3, 0);
    Ov107_BuildAndSendUpdate(*state, 0x144, 6, state[4]);
    SetIndexedSlot(node, *(signed char *)(node + 8), Ov217_stEnterSetFlag40);
}
