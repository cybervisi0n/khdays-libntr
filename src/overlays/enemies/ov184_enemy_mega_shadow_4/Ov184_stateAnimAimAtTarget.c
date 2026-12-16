/* State step: posts a pose and, when a target is set, turns the heading toward it; installs the
 * eased-pose step. */

#include "nitro/fx/fx_trig.h"
#include "nitro/fx/fx_vec.h"


#include "game/enemy_common.h"


extern void SetIndexedSlot(void *obj, int idx, void *value);
extern void Ov184_stEasePoseCheckFlags(void);
void Ov184_stateAnimAimAtTarget(int *node) {
    int *state = (int *)node[1];
    Ov107_PostTagUpdate((Actor *)(*state), 8, 0);
    if (state[9] != 0) {
        int buf[3];
        int a;
        VEC_Subtract((const VecFx32 *)(state[9] + 0x190), (const VecFx32 *)state[1], (VecFx32 *)buf);
        a = FX_Atan2(buf[0], buf[2]);
        state[6] = a;
        state[5] = a;
    }
    SetIndexedSlot(node, *(signed char *)(node + 8), Ov184_stEasePoseCheckFlags);
}
