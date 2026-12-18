/* Rotates one result character's three models about the Y axis. */

#include "nitro/fx/fx_mtx33.h"


extern short data_0203d210[];
extern int data_ov003_0204f9a0;

void Ov003_ApplyRotationToLayers(int param_1, int param_2) {
    MtxFx33 buf;
    int i = param_2 >> 4;
    int off;
    MTX_RotY33_(&buf, data_0203d210[i * 2], data_0203d210[i * 2 + 1]);
    off = param_1 * 0x108;
    MTX_Concat33((const MtxFx33 *)((void *)(data_ov003_0204f9a0 + 0x290 + off)), &buf, (MtxFx33 *)((void *)(data_ov003_0204f9a0 + 0x290 + off)));
    MTX_Concat33((const MtxFx33 *)((void *)(data_ov003_0204f9a0 + 0xad0 + off)), &buf, (MtxFx33 *)((void *)(data_ov003_0204f9a0 + 0xad0 + off)));
    MTX_Concat33((const MtxFx33 *)((void *)(data_ov003_0204f9a0 + 0xef0 + off)), &buf, (MtxFx33 *)((void *)(data_ov003_0204f9a0 + 0xef0 + off)));
}
