/* Face the ov259 actor's +8 target: +0x7c becomes the heading of the flattened offset from the
 * actor's +0xb0 position to the target's +0x190 point. */

#include "nitro/fx/fx_trig.h"
#include "nitro/fx/fx_vec.h"


#include "nitro/fx/fx.h"




void Ov259_FaceTarget(int *node)
{
    int *state = (int *)node[1];
    VecFx32 d;

    if (state[2] == 0) {
        return;
    }
    VEC_Subtract((const VecFx32 *)(state[2] + 0x190), (const VecFx32 *)(*state + 0xb0), &d);
    VEC_Normalize(&d, &d);
    state[0x1f] = FX_Atan2(d.x, d.z);
}
