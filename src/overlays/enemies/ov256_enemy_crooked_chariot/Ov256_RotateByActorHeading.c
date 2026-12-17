/* Rotate the input vector by the actor's heading: read the fixed-point angle from
 * (*(param_2+4))+0x40, look up cos/sin in the shared trig table, build a Y-rotation
 * matrix, transform the vector in place and copy it to *out. */

#include "nitro/fx/fx_mtx33.h"


#include "nitro/fx/fx.h"

extern const short data_0203d210[];
struct Mtx33_020cca74 { int m[9]; };
void Ov256_RotateByActorHeading(int *out, int param_2, int *vec) {
    struct Mtx33_020cca74 mtx;
    int v = *(int *)(*(int *)(param_2 + 4) + 0x40);
    int angle = (int)(((unsigned)(((long long)(int)(unsigned)v * 0x28be60db9391LL
                 + 0x80000000000LL) >> 0x20) << 4) >> 0x10) >> 4;
    MTX_RotY33_((MtxFx33 *)&mtx, data_0203d210[angle * 2], data_0203d210[angle * 2 + 1]);
    MTX_MultVec33((const VecFx32 *)vec, (const MtxFx33 *)&mtx, (VecFx32 *)vec);
    *(VecFx32 *)out = *(VecFx32 *)vec;
}
