/* Rotates part +0x390 so the reference axis (data_02042264) maps onto normalize(+0xcc); keeps the
 * axis when the vector is too short. */

#include "nitro/fx/fx_vec.h"



extern int Quat_FromTwoVectors();
extern int Srt_SetRotationQuat();

struct s3 {
    int a;
    int b;
    int c;
};

extern struct s3 data_02042264;

void Ov173_OrientPartAlongDirection(int unused, char *obj) {
    struct s3 v10;
    char s0[16];

    {
        int mag = VEC_Mag((const VecFx32 *)(obj + 0xcc));
        VEC_Normalize((const VecFx32 *)(obj + 0xcc), (VecFx32 *)&v10);
        if (mag < 8) {
            v10 = data_02042264;
        }
    }
    Quat_FromTwoVectors(s0, &data_02042264, &v10);
    Srt_SetRotationQuat(*(int *)(obj + 0x390) + 4, s0);
}
