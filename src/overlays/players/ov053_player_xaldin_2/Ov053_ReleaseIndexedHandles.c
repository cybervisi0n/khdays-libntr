/* Removes the three animation objects the character's rig binds from its render object and marks
 * their slots free. */

#include "nnsys/g3d/kernel.h"




typedef struct { int a[3]; } Idx3;
extern Idx3 data_ov053_020b7d70;

void Ov053_ReleaseIndexedHandles(int self) {
    char *blk = (char *)(self + 0xf10);
    Idx3 idx = data_ov053_020b7d70;
    int i;
    for (i = 0; i < 3; i++) {
        if (*(int *)(blk + idx.a[i] * 4 + 0xc) != 0) {
            NNS_G3dRenderObjRemoveAnmObj((NNSG3dRenderObj *)((int)(blk + 0x20)), (NNSG3dAnmObj *)(*(int *)(blk + idx.a[i] * 4 + 0xc)));
            *(int *)(blk + idx.a[i] * 4 + 0xc) = 0;
        }
        *(short *)(blk + idx.a[i] * 2 + 2) = -1;
    }
}
