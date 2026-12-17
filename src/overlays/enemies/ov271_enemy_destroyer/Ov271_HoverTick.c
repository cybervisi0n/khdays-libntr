#include "stubs.h"

/* Hover tick of the ov200 enemy: the +0x5c phase advances by 30 x the owner's +0x2c rate,
 * wrapping at 120.0; its sine (FX_Mul by 0x6488, /120, RadToIdx into data_0203d210) halved
 * plus 2.0 is the hover height, eased into +0x10 by a tenth while the +0x13c height is valid.
 * Then the target is re-acquired (020cab14) into +8; with one, the gap between the two +0x74
 * positions (from the +0x4c point) less both radii decides whether to stay or, within the
 * owner's reach (+0x2d8), queue pose 4. */

#include "nitro/fx/fx_vec.h"

struct v3 { int x, y, z; };

static inline int Local_FX_Mul(int a, int b) {
    return (int)(((long long)a * b + 0x800) >> 12);
}
static inline unsigned short FX_RadToIdx(int rad) {
    return (unsigned short)((0x28BE60DB9391LL * rad + 0x80000000000LL) >> 44);
}

extern int  Ov107_FindNearestObject(int obj, int flag);


extern void SetIndexedSlot(int self, int idx, int cb);
extern short data_0203d210[];

void Ov271_HoverTick(int *self) {
    int owner;
    int *state = (int *)self[1];
    struct v3 dir;
    int target;
    int actor;
    int d;
    int zero = 0;

    owner = *state;
    state[0x17] += *(int *)(self[0] + 0x2c) * 30;
    if (state[0x17] >= 0x78000) state[0x17] = 0;
    {
        unsigned short idx = FX_RadToIdx(Local_FX_Mul(state[0x17], 0x6488) / 120);
        int h = data_0203d210[(idx >> 4) << 1] / 2 + 0x2000;
        if (*(int *)(owner + 0x13c) != zero - 0x80000001) {
            state[4] += (h - *(int *)(owner + 0x13c)) / 10;
        }
    }
    state[2] = Ov107_FindNearestObject(*state, 0);
    if (state[2] == 0) {
        return;
    }
    VEC_Subtract((const VecFx32 *)(state[2] + 0x74), (const VecFx32 *)state[0x13], (VecFx32 *)&dir);
    target = state[2];
    actor = *state;
    d = VEC_NormalizeRet((const VecFx32 *)&dir, (VecFx32 *)&dir) - *(int *)(target + 0x80) - *(int *)(actor + 0x80);
    if (d > *(int *)(*state + 0x2d8)) {
        return;
    }
    *(unsigned char *)(*state + 0x1c7) = 4;
    SetIndexedSlot((int)self, *(signed char *)((int)self + 0x20), 0);
}
