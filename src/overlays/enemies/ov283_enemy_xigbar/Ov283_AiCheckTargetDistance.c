/* After 0x2a8 measures the distance from the anchor to the target. */

#include "nitro/fx/fx_vec.h"


#include "nitro/fx/fx.h"
#include "stubs.h"




int Ov283_AiCheckTargetDistance(void *self) {
    char *mover = *(char **)self;
    char *state = *(char **)((char *)self + 4);
    int accum = *(int *)(state + 0x64) + *(int *)(mover + 0x2c);
    *(int *)(state + 0x64) = accum;

    if (accum >= 0x2a8) {
        char *target = *(char **)state;
        VecFx32 diff;
        VEC_Subtract((const VecFx32 *)((fx32 *)(state + 0x28)), (const VecFx32 *)((fx32 *)(target + 0xb0)), (VecFx32 *)((fx32 *)&diff));

        fx32 distance = VEC_NormalizeRet(&diff, &diff);

        target = *(char **)state;
        *(VecFx32 *)(state + 0x28) = *(VecFx32 *)(target + 0xb0);
        *(int *)(state + 0x64) = 0;

        if (distance < 0x300) {
            return 0;
        }
    }
    return 1;
}
