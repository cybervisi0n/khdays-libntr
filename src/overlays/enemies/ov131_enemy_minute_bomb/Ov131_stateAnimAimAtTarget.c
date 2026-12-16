/* AI step: posts pose 3, turns towards the target and continues with decelerating. */

#include "nitro/fx/fx_trig.h"
#include "nitro/fx/fx_vec.h"


#include "game/enemy_common.h"


extern void SetIndexedSlot(void *obj, int idx, void *value);
extern void Ov131_AiDecelUntilFlagClear(void);

void Ov131_stateAnimAimAtTarget(char *obj) {
    int *state = *(int **)(obj + 4);
    int v[3];
    Ov107_PostTagUpdate((Actor *)(*state), 3, 0);
    if (state[0xe] != 0) {
        int a;
        VEC_Subtract((const VecFx32 *)(state[0xe] + 0x190), (const VecFx32 *)(*state + 0xb0), (VecFx32 *)v);
        a = FX_Atan2(v[0], v[2]);
        state[4] = a;
        state[3] = a;
    }
    SetIndexedSlot(obj, *(signed char *)(obj + 0x20), Ov131_AiDecelUntilFlagClear);
}
