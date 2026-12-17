/* Resolves a reach sweep between two points (start and direction). Returns what
 * Ov022_ResolveReachSweep returns. */

#include "nitro/fx/fx_vec.h"



extern int Ov022_ResolveReachSweep(int arg0, void *arg1, int arg2);

typedef struct { int a; int b; int c; } Vec3w;

int func_ov022_020a1c80(int arg0, int *arg1, int arg2, int arg3) {
    struct { int w0; int w1; int w2; int v[3]; int w6; int w7; } buf;
    *(Vec3w *)&buf.w0 = *(Vec3w *)arg1;
    buf.w6 = arg1[7];
    buf.w7 = arg1[6];
    VEC_Subtract((const VecFx32 *)(arg1 + 3), (const VecFx32 *)arg1, (VecFx32 *)buf.v);
    return Ov022_ResolveReachSweep(arg0, &buf, arg2);
}
