/*
 * Ov200_PushTowardAnchorMidpoint -- x3. Push the object toward the midpoint of two node anchors, then hand off.
 * base = self[0x84]; v = base(+0x48) + base(+0x4c) (VEC_Add); scale v by 0x800 (01ffa724); then the
 * 0203bc78 handoff with (self, arg1).
 */

#include "nitro/fx/fx_vec.h"


extern void ScaleVec3Fx12(int scale, void *in, void *out);
extern void Obj_RenderModel(int self, int arg1);

void Ov200_PushTowardAnchorMidpoint(int *self, int arg1) {
    int *base = (int *)self[0x21];
    VecFx32 v;

    VEC_Add((const VecFx32 *)base[0x12], (const VecFx32 *)base[0x13], (VecFx32 *)&v);
    ScaleVec3Fx12(0x800, &v, &v);
    Obj_RenderModel((int)self, arg1);
}
