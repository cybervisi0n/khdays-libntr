/*
 * Ov200_AimSubNodeArmRegions -- x3. AI-state entry: aim the sub-node at the anchor midpoint, arm it, dispatch.
 * v = (state[0x12] + state[0x13]) scaled by 0x800 (midpoint of two anchors). Clear bit1 of
 * *(state[3]+0x5c); orient the sub-node matrix at state[3]+4 toward v (0203ca30). Enable hit regions
 * 0,2,4 via 0203b9fc(state[3], region, 0, 1). Zero state[0xd]/[0xf]/[0x10] and the *(u8)(state+0x44)
 * flag, then hand off to the 020d0878 state.
 */

#include "nitro/fx/fx_vec.h"


extern void ScaleVec3Fx12(int scale, void *in, void *out);
extern void Srt_SetTranslation(int p, void *v);
extern void SetSubitemState(int a, int b, int c, int d);
extern void SetIndexedSlot(int self, int idx, int cb);
extern void Ov200_BeamChargeTick(void);

void Ov200_AimSubNodeArmRegions(int *self) {
    int *state = (int *)self[1];
    int v[3];

    VEC_Add((const VecFx32 *)state[0x12], (const VecFx32 *)state[0x13], (VecFx32 *)v);
    ScaleVec3Fx12(0x800, v, v);
    *(int *)(state[3] + 0x5c) &= ~2;
    Srt_SetTranslation(state[3] + 4, v);
    SetSubitemState(state[3], 0, 0, 1);
    SetSubitemState(state[3], 2, 0, 1);
    SetSubitemState(state[3], 4, 0, 1);
    state[0xd] = 0;
    state[0xf] = 0;
    state[0x10] = 0;
    *(char *)((int)state + 0x44) = 0;
    SetIndexedSlot((int)self, *(signed char *)((int)self + 0x20), (int)&Ov200_BeamChargeTick);
}
