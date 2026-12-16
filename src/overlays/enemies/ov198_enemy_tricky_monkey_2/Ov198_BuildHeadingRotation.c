/*
 * Build a Y-rotation from a heading vector and apply it to the node's matrix (x4).
 *
 * A helper, not a state tick: takes (self, v, flag) with the heading vector v passed by value
 * in r1-r3. Optionally (when *self+0x394 is set) first records the aim heading to the target in
 * self[0xe]. Then normalises the passed vector (returning its magnitude), turns its atan2 heading
 * into a sin/cos pair, builds a Y-rotation matrix (MTX_RotY33_), multiplies it into the node's
 * orientation at self+0x10 (MTX_MultVec33 on *self+0x3b0), and -- if flag is set -- transforms
 * that by another matrix (*self+0x3c0). Returns the magnitude.
 *
 * MATCHED. Two things carried it, both catalogued:
 *  - ★ PARAMETER HOMING: the vector arrives in registers r1-r3 and its ADDRESS is taken (passed to
 *    normalise/atan2), so mwcc homes it with the opening `push {r0,r1,r2,r3}`. To reproduce the
 *    ROM's RE-READS of the homed slots (`ldr r1,[sp,#0x4c]` for v.z), the vector must be accessed
 *    through a POINTER -- `VecFx32 *pv = &v; ... pv->x, pv->z` -- not through `v` directly.
 *    Reading the parameter keeps mwcc's values in callee-saved registers and adds a `mov`
 *    (260 B). `&v` + `pv->` forces the loads mwcc's homing set up.
 *  - the reloc NAME: `func_01ff93bc` is MTX_MultVec33 (the index knew it) -- the last DIFIERE was
 *    a reloc-name mismatch, not a byte mismatch.
 *  - `mtx` declared BEFORE `aim` so the frame is aim=sp+0, mtx above it.
 */

#include "nitro/fx/fx_mtx33.h"
#include "nitro/fx/fx_trig.h"
#include "nitro/fx/fx_vec.h"


#include "game/engine.h"



extern short data_0203d210[];

int Ov198_BuildHeadingRotation(int *self, VecFx32 v, int flag) {
    MtxFx33 mtx;
    VecFx32 aim;
    int mag;
    int idx;

    if (*(int *)(*self + 0x394) != 0) {
        VEC_Subtract((const VecFx32 *)(*(int *)(*self + 0x394) + 0x190), (const VecFx32 *)self[3], (VecFx32 *)&aim);
        self[0xe] = FX_Atan2(aim.x, aim.z);
    }
    {
    VecFx32 *pv = &v;
    mag = VEC_Mag(pv);
    VEC_Normalize(pv, pv);
    idx = (int)(((unsigned)(((long long)(int)(unsigned)FX_Atan2(pv->x, pv->z) * 0x28be60db9391LL +
                 0x80000000000LL) >> 0x20) << 4) >> 0x10) >> 4;
    MTX_RotY33_(&mtx, (int)data_0203d210[idx * 2], (int)data_0203d210[idx * 2 + 1]);
    }
    MTX_MultVec33((const VecFx32 *)(*self + 0x3b0), &mtx, (VecFx32 *)(self + 4));
    if (flag != 0) {
        Vec3TransformViaTempMtx((void *)(self + 4), (void *)(*self + 0x3c0), (void *)(self + 4));
    }
    return mag;
}
