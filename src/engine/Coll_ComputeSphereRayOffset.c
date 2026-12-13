/* Ray-sphere intersection: from the ray origin and direction and the sphere centre and radius,
 * computes the offset along the direction to the far intersection; returns 0 when the ray misses.
 */

#include "nitro/fx/fx.h"
#include "nitro/fx/fx_vec.h"
#include "nitro/fx/fx_cp.h"




extern void ScaleVec3Fx12(fx32 a, const VecFx32 *b, void *c);

#define FX_MUL(a, b) ((fx32)(((long long)(a) * (long long)(b) + 0x800) >> 12))

int Coll_ComputeSphereRayOffset(const VecFx32 *a, const VecFx32 *b, const VecFx32 *c, fx32 d, void *e)
{
    VecFx32 diff;
    fx32 dot;
    fx32 disc;

    VEC_Subtract(a, c, &diff);
    dot = VEC_DotProduct(&diff, b);
    disc = FX_MUL(d, d) + (FX_MUL(dot, dot) - VEC_DotProduct(&diff, &diff));
    if (disc < 0) return 0;
    ScaleVec3Fx12(FX_Sqrt(disc) - dot, b, e);
    return 1;
}
