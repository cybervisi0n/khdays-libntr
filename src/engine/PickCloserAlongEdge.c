/* Projects a point onto an edge: returns the fraction along the edge (and the projected point), or
 * -1 when the projection falls outside it. */





#include "nitro/fx/fx_vec.h"
#include "nitro/fx/fx_cp.h"

int PickCloserAlongEdge(int *param_1, int *param_2, int *param_3, int *param_4)
{
    int v1[3];
    int v2[3];
    unsigned int d1, d2;
    int r;
    VEC_Subtract((const VecFx32 *)param_3, (const VecFx32 *)param_2, (VecFx32 *)v1);
    VEC_Subtract((const VecFx32 *)param_1, (const VecFx32 *)param_2, (VecFx32 *)v2);
    d1 = VEC_DotProduct((const VecFx32 *)v2, (const VecFx32 *)v1);
    if ((int)d1 < 0)
        return -1;
    d2 = VEC_DotProduct((const VecFx32 *)v1, (const VecFx32 *)v1);
    if ((int)d1 <= (int)d2) {
        r = FX_Div(d1, d2);
        VEC_MultAdd(r, (const VecFx32 *)v1, (const VecFx32 *)param_2, (VecFx32 *)param_4);
        return r;
    }
    return -1;
}
