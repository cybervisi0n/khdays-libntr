/* Whether two points are within the sum of the radii. */

#include "nitro/fx/fx_vec.h"




int Ov002_IsWithinRadii(int arg0, int arg1, int arg2, int arg3) {
    return arg1 + arg3 >= VEC_Distance((const VecFx32 *)arg0, (const VecFx32 *)arg2);
}
