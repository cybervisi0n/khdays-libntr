/* Append a work-list entry (param_4) seeded from the owner sub-object at *(+0x88): reset
 * it, clear +0xc, bind the owner list, register the entry with tag param_2, then re-init
 * and finalize the owner list with param_3. No-op when param_2 is 0. */

#include "nnsys/g3d/kernel.h"

extern void FreeAllResourceTables(int a);

extern void Snd_RegisterSeqAndBind(int a, int b, int c, int d);
extern void MainBlob_ResetSlotRows(int a, int b);
extern void SetSubitemState(int a, int b, int c, int d);
extern void RefreshObjectCallbacks(int a, int b);
void Ov258_AppendWorkEntryFinalize(int param_1, int param_2, int param_3, int param_4) {
    int owner;
    if (param_2 == 0) return;
    FreeAllResourceTables(param_4);
    *(int *)(param_4 + 0xc) = 0;
    owner = *(int *)(param_1 + 0x88);
    NNS_G3dRenderObjInit((NNSG3dRenderObj *)(owner + 0x20), (NNSG3dResMdl *)(*(int *)(owner + 0x78)));
    Snd_RegisterSeqAndBind(param_4, owner, param_2, 0xc);
    MainBlob_ResetSlotRows(param_1, param_4);
    SetSubitemState(param_1, 0, 0, param_3);
    RefreshObjectCallbacks(param_1, 0);
}
