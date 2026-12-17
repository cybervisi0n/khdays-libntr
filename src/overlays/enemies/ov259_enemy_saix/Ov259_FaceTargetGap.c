/* Gap to the ov259 actor's +8 target, floored at 0, after facing it (+0x7c heading). Without a
 * target the actor goes to move 2 and the node ends (the result is then left undefined, as in the
 * original). */

#include "nitro/fx/fx_trig.h"
#include "nitro/fx/fx_vec.h"


#include "nitro/fx/fx.h"
#include "stubs.h"

extern void SetIndexedSlot(int *node, int slot, void *cb);



int Ov259_FaceTargetGap(int *node)
{
    int *state = (int *)node[1];
    VecFx32 d;
    int gap;

    if (state[2] == 0) {
        *(signed char *)(*state + 0x1c7) = 2;
        SetIndexedSlot(node, *(signed char *)((char *)node + 0x20), 0);
    } else {
        VEC_Subtract((const VecFx32 *)(state[2] + 0x190), (const VecFx32 *)(*state + 0xb0), &d);
        gap = VEC_NormalizeRet(&d, &d) - (*(int *)(state[2] + 0x80) + *(int *)(*state + 0x80));
        if (gap < 0) {
            gap = 0;
        }
        state[0x1f] = FX_Atan2(d.x, d.z);
        return gap;
    }
}
