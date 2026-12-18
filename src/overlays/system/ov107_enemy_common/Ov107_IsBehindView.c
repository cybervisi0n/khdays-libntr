/* Whether the point lies outside the node's 60-degree view cone. */

#include "nitro/fx/fx_vec.h"


#include "nitro/fx/fx.h"





typedef struct {
    char pad[0x7c];
    VecFx32 f7c;
    VecFx32 f88;
} Self;

static inline int Local_FX_Mul(int a, int b) {
    return (int)(((long long)a * b + 0x800) >> 12);
}

int Ov107_IsBehindView(Self *self, VecFx32 *other)
{
    VecFx32 diff;
    fx32 mag;
    fx32 dot;

    VEC_Subtract((const VecFx32 *)((int *)other), (const VecFx32 *)((int *)&self->f88), (VecFx32 *)((int *)&diff));
    mag = VEC_Mag(&diff);
    dot = VEC_DotProduct(&diff, (const VecFx32 *)&self->f7c);
    return dot < Local_FX_Mul(mag, 0x800);
}
