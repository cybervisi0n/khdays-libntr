/*
 * Ov211_StrafeSameTargetNeg -- x3 (ov210/211/282). Twin of Ov210_StrafeSameTarget (020d2b60) with the cross
 * product scaled by -0x100, attack 0x10, and the 020d2f5c continuation.
 */

#include "nitro/fx/fx_trig.h"
#include "nitro/fx/fx_vec.h"


#include "game/enemy_common.h"

extern int  Ov107_FindNearestObject(int obj, int flag);
extern void SetIndexedSlot(int self, int idx, int cb);



extern void ScaleVec3Fx12(int scale, void *in, void *out);
extern VecFx32 data_02042264;
extern void Ov211_StrafeSameTargetTimedNeg(void);

void Ov211_StrafeSameTargetNeg(int *self) {
    int *state = (int *)self[1];
    VecFx32 v;
    int target = Ov107_FindNearestObject(*state, 0);

    if (state[4] != target) {
        *(char *)(*state + 0x1c7) = 2;
        SetIndexedSlot((int)self, *(signed char *)((int)self + 0x20), 0);
        return;
    }
    VEC_Subtract((const VecFx32 *)(state[4] + 0x190), (const VecFx32 *)state[1], (VecFx32 *)&v);
    v.y = 0;
    VEC_Normalize((const VecFx32 *)&v, (VecFx32 *)&v);
    state[0xa] = FX_Atan2(v.x, v.z);
    VEC_CrossProduct((const VecFx32 *)&data_02042264, (const VecFx32 *)&v, (VecFx32 *)(state + 5));
    ScaleVec3Fx12(-0x100, (void *)(state + 5), (void *)(state + 5));
    if (*(unsigned char *)state[3] != 0) {
        return;
    }
    Ov107_PostTagUpdate((Actor *)(*state), 0x10, 1);
    SetIndexedSlot((int)self, *(signed char *)((int)self + 0x20), (int)&Ov211_StrafeSameTargetTimedNeg);
}
