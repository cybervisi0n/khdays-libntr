/* State 0x21 handler: sends the attack command for the variant, faces the locked target (turning
 * the display object once) and returns the panel update step. */

#include "nitro/fx/fx_trig.h"
#include "nitro/fx/fx_vec.h"


#include "nitro/fx/fx.h"

extern void Ov066_PanelUpdate(void);
extern int Ov022_ValidateTargetRef(int self);
extern int func_ov022_020ad0c0(int self);




void *Ov066_FaceTargetOnRequest21(int self, int req) {
    VecFx32 d;
    void *cb = 0;
    char *blk = (char *)(self + 0xc50);
    int *flag = (int *)(blk + 0x2000);
    if (req == 0x21) {
        cb = (void *)&Ov066_PanelUpdate;
        if (*flag != 0) {
            (*(void (**)(int, int))(self + 0x664))(self, 0x31);
        } else {
            (*(void (**)(int, int))(self + 0x664))(self, 0x30);
        }
        if (Ov022_ValidateTargetRef(self) != 0) {
            VEC_Subtract((const VecFx32 *)(func_ov022_020ad0c0(self)), (const VecFx32 *)(self + 0x8c + 0x400), &d);
            if (VEC_Mag(&d) != 0) {
                VEC_Normalize(&d, &d);
            }
            {
                unsigned short ang = (unsigned short)FX_Atan2Idx(-d.x, -d.z);
                int *n = *(int **)(self + 0x20);
                if ((*n & 0x20) == 0) {
                    *(unsigned short *)((char *)n + 0x80) = ang + 0x8000;
                    *(unsigned short *)((char *)n + 4) |= 0x20;
                }
            }
        }
    }
    return cb;
}
