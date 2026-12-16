/*
 * Ov210_AimPerpStrafe -- x3 (ov210/211/282). AI-state tick: aim a perpendicular strafe at the target.
 * Acquire (020cab14) -> state[4]. With a target: dir = normalise(flatten_y(target(+0x190) - state[1]));
 * state[0xa] = atan2(dir.x, dir.z); state[5..7] = data_02042264 x dir (VEC_CrossProduct), scaled by
 * 0x100 (01ffa724). Then if the sub-node byte *(u8)state[3] is set, keep waiting; else mark
 * *state[0]+0x1c7 = 2 and bail (0203c634 cb=0).
 */

#include "nitro/fx/fx_trig.h"
#include "nitro/fx/fx_vec.h"

extern int  Ov107_FindNearestObject(int obj, int flag);



extern void ScaleVec3Fx12(int scale, void *in, void *out);
extern void SetIndexedSlot(int self, int idx, int cb);
extern VecFx32 data_02042264;

void Ov210_AimPerpStrafe(int *self) {
    int *state = (int *)self[1];
    VecFx32 v;
    int target = Ov107_FindNearestObject(*state, 0);

    state[4] = target;
    if (target != 0) {
        VEC_Subtract((const VecFx32 *)(target + 0x190), (const VecFx32 *)state[1], (VecFx32 *)&v);
        v.y = 0;
        VEC_Normalize((const VecFx32 *)&v, (VecFx32 *)&v);
        state[0xa] = FX_Atan2(v.x, v.z);
        VEC_CrossProduct((const VecFx32 *)&data_02042264, (const VecFx32 *)&v, (VecFx32 *)(state + 5));
        ScaleVec3Fx12(0x100, (void *)(state + 5), (void *)(state + 5));
    }
    if (*(unsigned char *)state[3] != 0) {
        return;
    }
    *(char *)(*state + 0x1c7) = 2;
    SetIndexedSlot((int)self, *(signed char *)((int)self + 0x20), 0);
}
