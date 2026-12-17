/* Back-link param_1 into the sub-object (+0x4c), then arm it via NNS_G3dRenderObjSetCallBack
 * (handler Ov222_SyncPartNodesToJoint, mode 0/6/3). */

#include "nnsys/g3d/kernel.h"


extern void Ov222_SyncPartNodesToJoint(void);
void Ov222_ArmModelCallback(int param_1) {
    *(int *)(*(int *)(*(int *)(param_1 + 0x384) + 0x88) + 0x4c) = param_1;
    NNS_G3dRenderObjSetCallBack((NNSG3dRenderObj *)(*(int *)(*(int *)(param_1 + 0x384) + 0x88) + 0x20),
                  (NNSG3dSbcCallBackFunc)&Ov222_SyncPartNodesToJoint, 0, 6, 3);
}
