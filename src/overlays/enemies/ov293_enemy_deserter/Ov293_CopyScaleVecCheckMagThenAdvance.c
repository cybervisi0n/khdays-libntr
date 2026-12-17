/* AI step: keeps the previous velocity and damps the current one by 0xb00; once the gate byte is
 * clear, the actor touches ground or a wall and it has almost stopped, queues action 2 and clears
 * the step handler. */

#include "nitro/fx/fx_vec.h"


struct w3 { int a, b, c; };
struct b1 { unsigned char b : 1; };
extern void ScaleVec3Fx12(int factor, void *src, void *dst);

extern void SetIndexedSlot();

void Ov293_CopyScaleVecCheckMagThenAdvance(int this_) {
    int holder = *(int *)(this_ + 4);
    void *src = (void *)(holder + 0x34);
    *(struct w3 *)(holder + 0x1c) = *(struct w3 *)src;
    ScaleVec3Fx12(0xa00, src, src);
    if (*(unsigned char *)*(int *)(holder + 0x4c) != 0) return;
    {
        int node = *(int *)holder;
        if (!(((struct b1 *)(node + 0x17a))->b || ((struct b1 *)(node + 0x17c))->b)) return;
    }
    if (VEC_Mag((const VecFx32 *)(holder + 0x34)) > 0x10) return;
    *(signed char *)(*(int *)holder + 0x1c7) = 4;
    SetIndexedSlot(this_, *(signed char *)(this_ + 0x20), 0);
}
