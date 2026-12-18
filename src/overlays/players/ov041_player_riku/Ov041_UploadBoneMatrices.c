#include "stubs.h"
/* In its visible states, uploads the effect's bone matrix, scale and matrix to the geometry FIFO
 * and runs its animation channels. */

#include "nitro/mi/memory.h"
#include "nnsys/g3d/glbstate.h"
#include "nnsys/g3d/sbc.h"






void Ov041_UploadBoneMatrices(int self, int *blk) {
    int tmp[3];
    if (*blk != 2 && *blk != 3 && *blk != 4) return;
    MI_Copy48B((const void *)((const void *)(self + 0x158 + 0x400)), (void *)((void *)((int)blk + 0x84)));
    {
        int v = *(int *)(blk[10] + 0x1c);
        tmp[0] = v;
        tmp[1] = v;
        tmp[2] = v;
        GX_SendFifoWords(0x1b, tmp, 3);
    }
    NNS_G3dGlbFlush();
    GX_SendFifoWords(0x17, (void *)((int)blk + 0x84), 0xc);
    NNS_G3dDraw((void *)((int)blk + 0x24));
}
