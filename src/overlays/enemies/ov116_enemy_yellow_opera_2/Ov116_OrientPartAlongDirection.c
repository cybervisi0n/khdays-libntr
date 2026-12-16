/* Rotates part +0x390 so the reference axis (data_02042264) maps onto normalize(+0xcc); keeps the
 * axis when the vector is too short. */

#include "nitro/fx/fx_vec.h"



extern int Quat_FromTwoVectors();
extern int Srt_SetRotationQuat();

extern const VecFx32 data_02042264;

void Ov116_OrientPartAlongDirection(int unused, char *obj) {
    VecFx32 v10;
    char s0[16];

    if (VEC_Mag((const VecFx32 *)(obj + 0xcc)) < 8) {
        v10 = data_02042264;
    } else {
        VEC_Normalize((const VecFx32 *)(obj + 0xcc), &v10);
    }
    Quat_FromTwoVectors(s0, &data_02042264, &v10);
    Srt_SetRotationQuat(*(int *)(obj + 0x390) + 4, s0);
}
