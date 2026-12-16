/*
 * Ov125_EnterAimSubNode -- AI-state entry: aim the sub-node at the anchor midpoint, arm it,
 * dispatch. v = ((+0x394)->+0x14 + (+0x398)->+0x14) of the owner scaled by 0x800 (midpoint of
 * two anchors), pulled 0x100 towards the player's +0x7c position. Clear bit 1 of
 * *(state[4]+0x5c); orient the sub-node matrix at state[4]+4 toward v (0203ca30). Enable hit
 * regions 0,2,4 via 0203b9fc(state[4], region, 0, 1). Zero state[0xc], then hand off to the
 * 020ce998 state.
 */

#include "nitro/fx/fx_vec.h"


extern void ScaleVec3Fx12(int scale, void *in, void *out);
extern int *Ov107_GetActorManager(void);
extern void Srt_SetTranslation(int p, void *v);
extern void SetSubitemState(int a, int b, int c, int d);
extern void SetIndexedSlot(int self, int idx, int cb);
extern void Ov125_AimWindupTick(void);

void Ov125_EnterAimSubNode(int *self) {
    int *state = (int *)self[1];
    int v[3];
    int w[3];

    VEC_Add((const VecFx32 *)(*(int *)(*state + 0x394) + 0x14), (const VecFx32 *)(*(int *)(*state + 0x398) + 0x14), (VecFx32 *)v);
    ScaleVec3Fx12(0x800, v, v);
    ScaleVec3Fx12(-0x100, (const VecFx32 *)(*Ov107_GetActorManager() + 0x7c), w);
    VEC_Add((const VecFx32 *)v, (const VecFx32 *)w, (VecFx32 *)v);
    *(int *)(state[4] + 0x5c) &= ~2;
    Srt_SetTranslation(state[4] + 4, v);
    SetSubitemState(state[4], 0, 0, 1);
    SetSubitemState(state[4], 2, 0, 1);
    SetSubitemState(state[4], 4, 0, 1);
    state[0xc] = 0;
    SetIndexedSlot((int)self, *(signed char *)((int)self + 0x20), (int)&Ov125_AimWindupTick);
}
