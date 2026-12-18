/* Re-read the clip/vector matrix for whichever of the two matrix slots (0x150 / 0x180) is enabled
 * and whose stored owner key (0x148 / 0x14c) matches this node's key: its 0xae byte when flag bit
 * 4 is set, else -1. */

#include "nnsys/g3d/sbc.h"
#include "nnsys/g3d/util.h"
#include "nitro/types.h"



void Ov025_RefreshMatchingMatrices(NNSG3dRS *state) {
    u8 *ctx = state->pRenderObj->ptrUser;
    u32 key;
    if (*(int *)(ctx + 0x140) != 0) {
        key = (state->flag & NNS_G3D_RSFLAG_CURRENT_NODEDESC_VALID) ? state->currentNodeDesc : 0xffffffff;
        if (*(u32 *)(ctx + 0x148) == key) {
            NNS_G3dGetCurrentMtx((void *)(ctx + 0x150), (void *)0);
        }
    }
    if (*(int *)(ctx + 0x144) == 0) {
        return;
    }
    key = (state->flag & NNS_G3D_RSFLAG_CURRENT_NODEDESC_VALID) ? state->currentNodeDesc : 0xffffffff;
    if (*(u32 *)(ctx + 0x14c) != key) {
        return;
    }
    NNS_G3dGetCurrentMtx((void *)(ctx + 0x180), (void *)0);
}
