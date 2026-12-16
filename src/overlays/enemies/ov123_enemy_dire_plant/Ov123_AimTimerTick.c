/* Ov123_AimTimerTick: ported from a matched sibling family (same shape, constants and offsets adjusted). */

#include "nitro/fx/fx_trig.h"
#include "nitro/fx/fx_vec.h"


#include "game/enemy_common.h"

struct hw60 { unsigned short lo : 8, hi : 8; };
extern int Ov123_FindTarget(int obj, int *out);

extern void SetIndexedSlot(void *obj, int idx, void *value);
extern void Ov123_AiQueue2OnFlagClear(void);

void Ov123_AimTimerTick(int *node) {
    int a = node[0];
    int *state = (int *)node[1];
    int buf[3];
    int v = state[0xa] + *(int *)(a + 0x2c);
    state[0xa] = v;
    if (v < 0x6ee) return;
    {
        int r = Ov123_FindTarget(*state, 0);
        state[9] = r;
        if (r != 0) {
            VEC_Subtract((const VecFx32 *)(r + 0x74), (const VecFx32 *)state[5], (VecFx32 *)buf);
            state[6] = FX_Atan2(buf[0], buf[2]);
        }
    }
    ((struct hw60 *)(*state + 0x60))->hi &= ~0x82;
    Ov107_PostTagUpdate((Actor *)(*state), 0, 0);
    SetIndexedSlot(node, *(signed char *)(node + 8), Ov123_AiQueue2OnFlagClear);
}
