/* Returns the distance from the actor to the point (normalising the direction vector). */

#include "nitro/fx/fx_vec.h"


#include "nitro/types.h"
#include "nitro/fx/fx.h"
#include "stubs.h"




int Ov298_ComputeNormalizedDir(int node, VecFx32 pos) {
    int diff[3];

    VEC_Subtract(&pos, (const VecFx32 *)(**(int **)(node + 4) + 0xb0), (VecFx32 *)diff);
    return VEC_NormalizeRet((const VecFx32 *)diff, (VecFx32 *)diff);
}
