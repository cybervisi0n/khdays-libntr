/* Circle-strafe tick: sets the +0x48 rate to 30/5 of the frame step and re-acquires the lock-on
 * target into +0x24 (none: pose request 2, dispatch null). The +0x5c approach speed is the gap
 * beyond both body radii plus 0.5, floored at 0 and capped at 0x800, applied along the target
 * direction into +0xc; a sideways drift (cross of the +0x18 handedness axis, data_02042264 or
 * data_02042240, with the direction) of 0xc00 is added and the sum halved, and the +0x38
 * orientation faces the drift (data_02042258). Once the +0x1c timer passes 1.0 the velocity is
 * kept at +0x50, pose 3 plays and the node moves to 020cdcb8. */

#include "nitro/fx/fx_vec.h"


#include "game/enemy_common.h"
#include "stubs.h"

struct v3 { int x, y, z; };
extern int  Ov107_FindNearestObject(int obj, int flag);
extern void SetIndexedSlot(int self, int idx, int cb);


extern void ScaleVec3Fx12(int s, void *v, void *d);


extern void Quat_FromTwoVectors(void *rotation, const void *from, void *to);
extern struct v3 data_02042264;
extern struct v3 data_02042240;
extern struct v3 data_02042258;
extern void Ov273_ApproachTickDecay09(void);

void Ov273_CircleStrafeTick(int *self) {
    int *state = (int *)self[1];
    struct v3 dir;
    struct v3 drift;
    struct v3 side;
    int actor;
    int target;
    int d;

    state[0x12] = *(int *)(self[0] + 0x2c) * 30 / 5;
    target = state[9] = Ov107_FindNearestObject(*state, 0);
    if (target == 0) {
        *(unsigned char *)(*state + 0x1c7) = 2;
        SetIndexedSlot((int)self, *(signed char *)((int)self + 0x20), 0);
        return;
    }
    actor = *state;
    VEC_Subtract((const VecFx32 *)(target + 0x74), (const VecFx32 *)(actor + 0x74), (VecFx32 *)&dir);
    d = VEC_NormalizeRet((const VecFx32 *)&dir, (VecFx32 *)&dir);
    {
        int reach = *(int *)(target + 0x80) + *(int *)(actor + 0x80) + 0x800;
        if (d > reach) d -= reach;
        else d = 0;
    }
    if (d > 0x800) d = 0x800;
    state[0x17] = d;
    ScaleVec3Fx12(*(volatile int *)(state + 0x17), &dir, state + 3); /* ROM reloads +0x5c after the store */
    VEC_CrossProduct((const VecFx32 *)(state[6] == 1 ? &data_02042264 : &data_02042240), (const VecFx32 *)&dir, (VecFx32 *)&side);
    VEC_Normalize((const VecFx32 *)&side, (VecFx32 *)&side);
    ScaleVec3Fx12(0xc00, &side, &drift);
    VEC_Add((const VecFx32 *)(state + 3), (const VecFx32 *)&drift, (VecFx32 *)(state + 3));
    ScaleVec3Fx12(0x800, state + 3, state + 3);
    Quat_FromTwoVectors(state + 0xe, &data_02042258, &side);
    state[7] += *(int *)(self[0] + 0x2c);
    if (state[7] <= 0x1000) return;
    *(struct v3 *)(state + 0x14) = *(struct v3 *)(state + 3);
    Ov107_PostTagUpdate((Actor *)(*state), 3, 0);
    SetIndexedSlot((int)self, *(signed char *)((int)self + 0x20), (int)&Ov273_ApproachTickDecay09);
}
