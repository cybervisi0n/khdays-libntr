/*
 * Ov211_AimGiveUpOnFree -- x3 (ov210/211/282). AI-state tick: aim at the acquired target, rebuild the
 * steer vector, then give up once the sub-node frees.
 * Acquire (020cab14) -> state[4]; none -> mark *state[0]+0x1c7=2 and bail. Else
 * dir = normalise(flatten_y(target(+0x190) - state[1])); state[0xa] = atan2(dir.x, dir.z).
 * factor = 020c9f48(*(*state+0x3b8), &w); build state[5..7] from *state+0xa0 (0202f384) and scale it
 * by factor (01ffa724). While the sub-node byte *(u8)state[3] is still set, return; once idle mark
 * *(*state+0x1c7)=2 and hand off via 0203c634 (cb=0).
 */

#include "nitro/fx/fx_trig.h"
#include "nitro/fx/fx_vec.h"


#include "game/engine.h"

extern int  Ov107_FindNearestObject(int obj, int flag);
extern void SetIndexedSlot(int self, int idx, int cb);


extern int  Ov107_ActionResource_GetOffsetAndScale(int obj, void *out);
extern void ScaleVec3Fx12(int scale, void *in, void *out);

void Ov211_AimGiveUpOnFree(int *self) {
    int *state = (int *)self[1];
    VecFx32 v;
    VecFx32 w;
    int factor;
    int target = Ov107_FindNearestObject(*state, 0);

    state[4] = target;
    if (target == 0) {
        *(char *)(*state + 0x1c7) = 2;
        SetIndexedSlot((int)self, *(signed char *)((int)self + 0x20), 0);
        return;
    }
    VEC_Subtract((const VecFx32 *)(target + 0x190), (const VecFx32 *)state[1], (VecFx32 *)&v);
    v.y = 0;
    VEC_Normalize((const VecFx32 *)&v, (VecFx32 *)&v);
    state[0xa] = FX_Atan2(v.x, v.z);
    factor = Ov107_ActionResource_GetOffsetAndScale(*(int *)(*state + 0x3b8), &w);
    Vec3TransformViaTempMtx((void *)(state + 5), (void *)(*state + 0xa0), &w);
    ScaleVec3Fx12(factor, (void *)(state + 5), (void *)(state + 5));
    if (*(unsigned char *)state[3] != 0) {
        return;
    }
    *(char *)(*state + 0x1c7) = 2;
    SetIndexedSlot((int)self, *(signed char *)((int)self + 0x20), 0);
}
