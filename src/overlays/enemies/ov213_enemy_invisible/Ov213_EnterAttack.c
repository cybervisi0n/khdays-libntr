/* Attack entry: sets the +0x48 rate to 30/5 of the frame step, plays pose 4, clears the +0x6a
 * latch and +0x70 timer, re-acquires the lock-on target into +0x24 and, when one exists, builds
 * the aim pose at +0x38 from data_02042264 and atan2 of the flattened, normalised direction from
 * the +4 anchor to the target's +0x74 position (data_02042258 when degenerate); then moves the
 * node to 020cf768. */

#include "nitro/fx/fx_trig.h"
#include "nitro/fx/fx_vec.h"


#include "game/enemy_common.h"
#include "game/engine.h"

extern int  Ov107_FindNearestObject(int obj, int flag);


extern void SetIndexedSlot(int self, int idx, int cb);
extern void Ov213_WindupTickA(void);
extern VecFx32 data_02042258;
extern VecFx32 data_02042264;

void Ov213_EnterAttack(int *self) {
    int *state = (int *)self[1];
    int target;
    VecFx32 v;

    state[0x12] = *(int *)(self[0] + 0x2c) * 30 / 5;
    Ov107_PostTagUpdate((Actor *)(*state), 4, 0);
    *((unsigned char *)state + 0x6a) = 0;
    state[0x1c] = 0;
    target = Ov107_FindNearestObject(*state, 0);
    state[9] = target;
    if (target != 0) {
        VEC_Subtract((void *)(target + 0x74), (void *)state[1], &v);
        v.y = 0;
        if (VEC_Mag((const VecFx32 *)&v) == 0) {
            v = data_02042258;
        } else {
            VEC_Normalize((const VecFx32 *)&v, (VecFx32 *)&v);
        }
        QuatFromAxisAngle((void *)(state + 0xe), &data_02042264, FX_Atan2(v.x, v.z));
    }
    SetIndexedSlot((int)self, *(signed char *)((int)self + 0x20), (int)&Ov213_WindupTickA);
}
