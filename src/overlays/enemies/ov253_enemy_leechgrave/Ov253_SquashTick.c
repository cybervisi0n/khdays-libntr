/* Ov253_SquashTick -- squash tick: the +0x1c timer runs up and its 32.32 ratio over 0.25
 * (clamped to 1.0) drives the actor's +0x38c / +0x394 scale from 3.0 down to 0.5 and the +0x390
 * scale from 0.5 up to 3.0; once the ratio reaches 1.0 the timer restarts and the node moves to
 * 020d2e6c. */

#include "nitro/fx/fx_cp.h"

extern long long FX_DivFx64c(int num, int den);
extern void SetIndexedSlot(int *node, int slot, void *cb);
extern void Ov253_ShrinkTick(void);

void Ov253_SquashTick(int *node) {
    int *state = (int *)node[1];
    long long q;

    state[7] += *(int *)(node[0] + 0x2c);
    q = FX_DivFx64c(state[7], 0x400);
    if (q > 0x100000000LL) {
        q = 0x100000000LL;
    }
    *(int *)(*state + 0x38c) = (int)((q * -0x2800LL + 0x80000000LL) >> 32) + 0x3000;
    *(int *)(*state + 0x390) = (int)((q * 0x2800LL + 0x80000000LL) >> 32) + 0x800;
    *(int *)(*state + 0x394) = (int)((q * -0x2800LL + 0x80000000LL) >> 32) + 0x3000;
    if (q < 0x100000000LL) {
        return;
    }
    state[7] = 0;
    SetIndexedSlot(node, *(signed char *)((char *)node + 0x20), Ov253_ShrinkTick);
}
