/* Returns the distance from the actor to the point (normalising the direction vector). */

#include "nitro/types.h"
#include "nitro/fx/fx.h"




int Ov297_ComputeNormalizedDir(int node, VecFx32 pos) {
    int diff[3];

    VEC_Subtract(&pos, (void *)(**(int **)(node + 4) + 0xb0), diff);
    return VEC_Normalize(diff, diff);
}
