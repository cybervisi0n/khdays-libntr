/* Aim refresh of the ov259 actor: the +0x14 velocity is the +0x414 partner's +0x2c vector turned
 * by the +0x78 heading. */

#include "nitro/fx/fx_mtx33.h"


#include "nitro/fx/fx.h"

extern const short data_0203d210[];

#define ANG2IDX(a) ((unsigned short)(((long long)(a) * 0x28be60db9391LL + 0x80000000000LL) >> 44) >> 4)

void Ov259_RefreshAim(int *node)
{
    int *state = (int *)node[1];
    MtxFx33 m;
    VecFx32 v;
    unsigned int idx;

    idx = ANG2IDX(state[0x1e]);
    MTX_RotY33_(&m, data_0203d210[idx * 2], data_0203d210[idx * 2 + 1]);
    v = *(VecFx32 *)(*(int *)(*state + 0x414) + 0x2c);
    MTX_MultVec33((const VecFx32 *)&v, &m, (VecFx32 *)(state + 5));
}
