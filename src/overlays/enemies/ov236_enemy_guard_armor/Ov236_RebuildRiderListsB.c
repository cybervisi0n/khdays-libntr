/* Rebuild the two rider work lists (+0x38c for the +0x388 rider, +0x394 for the +0x390 one)
 * for pose slot `slot`: copy the const pose table to a local buffer, seed each entry from the
 * rider's *(+0x88) owner, query the +0x384 pool for the slot's pose, append it, clear the
 * owner's five +2 / +0xca halfword pairs, bind the rider to its list with channel 0 = (0, flag),
 * then run the 020ce984 hook and re-init both riders. */

#include "nnsys/g3d/kernel.h"

extern void FreeAllResourceTables(int a);

extern int Ov107_PackTextureHandle(int a, int b);
extern void Snd_RegisterSeqAndBind(int a, int b, int c, int d);
extern void MainBlob_ResetSlotRows(int a, int b);
extern void SetSubitemState(int a, int b, int c, int d);
extern void Ov236_RefreshRearRiders(int self);
extern void RefreshObjectCallbacks(int a, int b);
struct Buf17 { int w[17]; };
extern const struct Buf17 data_ov236_020d637c;

void Ov236_RebuildRiderListsB(int self, int slot, int flag) {
    struct Buf17 buf = data_ov236_020d637c;
    int i;
    int owner;
    int kind;

    FreeAllResourceTables(*(int *)(self + 0x38c));
    owner = *(int *)(*(int *)(self + 0x388) + 0x88);
    NNS_G3dRenderObjInit((NNSG3dRenderObj *)(owner + 0x20), (NNSG3dResMdl *)(*(int *)(owner + 0x78)));
    kind = buf.w[slot];
    Snd_RegisterSeqAndBind(*(int *)(self + 0x38c), owner, Ov107_PackTextureHandle(*(int *)(self + 0x384), kind), 0xc);
    for (i = 0; i < 5; i++) {
        ((short *)owner)[i + 1] = -1;
        ((short *)owner)[i + 0x65] = -1;
    }
    MainBlob_ResetSlotRows(*(int *)(self + 0x388), *(int *)(self + 0x38c));
    SetSubitemState(*(int *)(self + 0x388), 0, 0, flag);

    FreeAllResourceTables(*(int *)(self + 0x394));
    owner = *(int *)(*(int *)(self + 0x390) + 0x88);
    NNS_G3dRenderObjInit((NNSG3dRenderObj *)(owner + 0x20), (NNSG3dResMdl *)(*(int *)(owner + 0x78)));
    Snd_RegisterSeqAndBind(*(int *)(self + 0x394), owner, Ov107_PackTextureHandle(*(int *)(self + 0x384), kind), 0xc);
    for (i = 0; i < 5; i++) {
        ((short *)owner)[i + 1] = -1;
        ((short *)owner)[i + 0x65] = -1;
    }
    MainBlob_ResetSlotRows(*(int *)(self + 0x390), *(int *)(self + 0x394));
    SetSubitemState(*(int *)(self + 0x390), 0, 0, flag);

    Ov236_RefreshRearRiders(self);
    RefreshObjectCallbacks(*(int *)(self + 0x388), 0);
    RefreshObjectCallbacks(*(int *)(self + 0x390), 0);
}
