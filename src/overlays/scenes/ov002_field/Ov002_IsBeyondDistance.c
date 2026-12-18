/* Whether the distance between two points is at least the value. */

#include "nitro/fx/fx_vec.h"




int Ov002_IsBeyondDistance(int arg0, int arg1, int arg2) {
    return arg1 <= VEC_Distance((const VecFx32 *)arg0, (const VecFx32 *)arg2);
}
