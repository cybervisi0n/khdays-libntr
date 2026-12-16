/*
 * Ov200_AimLeadTarget -- x3. AI-state tick: aim toward the target and lead it, store the heading.
 * target = acquire(*state, 0) -> state[2]. dir = normalise(target(+0x74) - state[0x13]) -> state[0xf];
 * state[9] = dir * 0x800 (lead offset). Build the lead point state[0xc] = (*state+0xb0) + state[9];
 * state[0xd] = *(*state+0x78) - *(*state+0x80). Then heading = atan2 of (state[0xc] - (*state+0xb0)),
 * stored at *(*state+0x3ac).
 */

#include "nitro/fx/fx_trig.h"
#include "nitro/fx/fx_vec.h"


#include "nitro/fx/fx.h"

extern int  Ov107_FindNearestObject(int obj, int flag);


extern void ScaleVec3Fx12(int scale, void *in, void *out);


void Ov200_AimLeadTarget(int *self) {
    int *state = (int *)self[1];
    VecFx32 v;
    int w[3];
    int target = Ov107_FindNearestObject(*state, 0);

    state[2] = target;
    VEC_Subtract((const VecFx32 *)(target + 0x74), (const VecFx32 *)state[0x13], (VecFx32 *)(state + 0xf));
    VEC_Normalize((const VecFx32 *)(state + 0xf), (VecFx32 *)(state + 0xf));
    ScaleVec3Fx12(0x800, (void *)(state + 0xf), (void *)(state + 9));
    v = *(VecFx32 *)(*state + 0xb0);
    VEC_Add(&v, (const VecFx32 *)(state + 9), &v);
    *(VecFx32 *)(state + 0xc) = v;
    state[0xd] = *(int *)(*state + 0x78) - *(int *)(*state + 0x80);
    VEC_Subtract((const VecFx32 *)(state + 0xc), (const VecFx32 *)(*state + 0xb0), (VecFx32 *)w);
    *(int *)(*state + 0x3ac) = FX_Atan2(w[0], w[2]);
}
