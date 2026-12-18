/* Computes a world position for the mission enemy's request slot: picks the local offset of
 * data_ov043_020b578c (two VecFx32, indexed by slot % 2), rotates it about Y by the model's
 * heading (+0x80, flipped by 0x8000, negated sine/cosine) and adds the actor's +0x48c origin
 * into out. */

#include "nitro/fx/fx_mtx33.h"
#include "nitro/fx/fx_vec.h"


#include "nitro/fx/fx.h"
typedef struct { VecFx32 v[2]; } OffsetPair;


extern const OffsetPair data_ov043_020b578c;
extern short data_0203d210[];

void Ov043_ComputeSlotPosition(char *self, int slot, VecFx32 *out)
{
    VecFx32 v;
    VecFx32 origin;
    MtxFx33 m;
    OffsetPair offsets;
    int i;

    offsets = data_ov043_020b578c;
    i = (unsigned short)(*(unsigned short *)(*(char **)(self + 0x20) + 0x80) - 0x8000) >> 4;
    MTX_RotY33_(&m, -data_0203d210[i * 2], -data_0203d210[i * 2 + 1]);
    MTX_MultVec33((const VecFx32 *)(&offsets.v[slot % 2]), &m, (VecFx32 *)&v);
    origin = *(VecFx32 *)(self + 0x8c + 0x400);
    VEC_Add(&v, &origin, out);
}
