/* Set the ov238 actor's +0xc velocity to `vec` turned by its +0x18 heading. */

#include "nitro/fx/fx_mtx33.h"


#include "nitro/fx/fx.h"

extern const short data_0203d210[];

#define ANG2IDX(a) ((unsigned short)(((long long)(a) * 0x28be60db9391LL + 0x80000000000LL) >> 44) >> 4)

void Ov238_TurnVelocity(int *node, VecFx32 *vec)
{
    int *state = (int *)node[1];
    MtxFx33 rot;

    {
        int idx = ANG2IDX(state[6]) * 2;

        MTX_RotY33_(&rot, data_0203d210[idx], data_0203d210[idx + 1]);
    }
    MTX_MultVec33((const VecFx32 *)vec, &rot, (VecFx32 *)(state + 3));
}
