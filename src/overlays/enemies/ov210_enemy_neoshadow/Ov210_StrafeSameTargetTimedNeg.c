/*
 * Ov210_StrafeSameTargetTimedNeg -- x3. AI-state tick: strafe the same target (negative sweep), fire on a timer.
 * If the freshly acquired target no longer matches cached state[4], mark *state[0]+0x1c7=2 and bail.
 * Else dir = normalise(flatten_y(state[4](+0x190) - state[1])); state[0xa] = atan2(dir.x, dir.z);
 * state[5..7] = data_02042264 x dir scaled -0x100 (opposite sweep). Advance timer state[0xb] +=
 * owner_delta; while it stays under state[0xc], return. Once past: fire attack 0x11 (020c9264) and hand
 * off to the 020d3050 state.
 */

#include "nitro/fx/fx_trig.h"
#include "nitro/fx/fx_vec.h"


#include "game/enemy_common.h"

extern int  Ov107_FindNearestObject(int obj, int flag);
extern void SetIndexedSlot(int self, int idx, int cb);



extern void ScaleVec3Fx12(int scale, void *in, void *out);
extern VecFx32 data_02042264;
extern void Ov210_AimPerpStrafeNeg(void);

void Ov210_StrafeSameTargetTimedNeg(int *self) {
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
    state[0xb] += *(int *)(*self + 0x2c);
    if (state[0xb] < state[0xc]) {
        return;
    }
    Ov107_PostTagUpdate((Actor *)(*state), 0x11, 0);
    SetIndexedSlot((int)self, *(signed char *)((int)self + 0x20), (int)&Ov210_AimPerpStrafeNeg);
}
