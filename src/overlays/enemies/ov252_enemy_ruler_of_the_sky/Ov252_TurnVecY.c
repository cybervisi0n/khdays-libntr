/* Turn `vec` by the fixed-point heading `angle` (Y rotation from the shared trig table), in place,
 * and return it. Twin of ov256 020cd054. */

#include "nitro/fx/fx_mtx33.h"


#include "nitro/fx/fx.h"

extern const short data_0203d210[];

#define ANG2IDX(a) ((unsigned short)(((long long)(a) * 0x28be60db9391LL + 0x80000000000LL) >> 44) >> 4)

VecFx32 Ov252_TurnVecY(int angle, VecFx32 *vec)
{
    MtxFx33 rot;

    {
        int idx = ANG2IDX(angle) * 2;

        MTX_RotY33_(&rot, data_0203d210[idx], data_0203d210[idx + 1]);
    }
    MTX_MultVec33((const VecFx32 *)vec, &rot, (VecFx32 *)vec);
    return *vec;
}
