/* AI step: acquires the nearest target, or queues action 2 and ends the step without one; faces it,
 * and depending on the countdown (Ov214_AiCountdownQueue6) ends the step or queues action 4. */

#include "nitro/fx/fx_trig.h"
#include "nitro/fx/fx_vec.h"


extern int Ov107_FindNearestObject(int node, int flag);
extern int SetIndexedSlot();


extern int Ov215_AiCountdownQueue6(int this_, int x);

void Ov215_AimSubtractVecSetAngleThenGatedAdvance(int this_) {
    int holder = *(int *)(this_ + 4);
    VecFx32 local;
    int r;
    int r4;

    r = Ov107_FindNearestObject(*(int *)holder, 0);
    *(int *)(holder + 8) = r;
    if (r == 0) {
        *(signed char *)(*(int *)holder + 0x1c7) = 2;
        SetIndexedSlot(this_, *(signed char *)(this_ + 0x20), 0);
        return;
    }

    VEC_Subtract((const VecFx32 *)(r + 0x190), (const VecFx32 *)(*(int *)holder + 0xb0), (VecFx32 *)&local);
    r4 = VEC_Mag((const VecFx32 *)&local);
    VEC_Normalize((const VecFx32 *)&local, (VecFx32 *)&local);
    *(int *)(holder + 0x4c) = FX_Atan2(local.x, local.z);

    if (Ov215_AiCountdownQueue6(this_, r4) != 0) {
        SetIndexedSlot(this_, *(signed char *)(this_ + 0x20), 0);
        return;
    }
    *(signed char *)(*(int *)holder + 0x1c7) = 4;
}
