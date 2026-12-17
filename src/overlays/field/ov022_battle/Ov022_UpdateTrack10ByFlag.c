/* Selects entry obj[obj[0xC]*4 + 0x18]. Bails unless signed byte[0x110] equals the active state's
 * field66 and that field is not -1. Drives track 10 with value 0, then 3 if bit1 of byte[0x134] is
 * set, notifies entry+8, then 3 again. */

#include "nnsys/g3d/model.h"


#include "game/engine.h"

extern int Ov022_GetEntryField66(int state);

extern void func_ov022_0208ffe8(int a);

struct Flags0208fd70 { unsigned char b0 : 1; unsigned char b1 : 1; };

void Ov022_UpdateTrack10ByFlag(int arg0) {
    int e = *(int *)(arg0 + *(int *)(arg0 + 0xc) * 4 + 0x18);
    int neg;
    if (*(signed char *)(e + 0x110) != Ov022_GetEntryField66(QueryActiveStateOrDelegate())) return;
    neg = -1;
    if (Ov022_GetEntryField66(QueryActiveStateOrDelegate()) == neg) return;
    NNS_G3dMdlSetMdlCullMode((NNSG3dResMdl *)(*(int *)(e + 0x80)), 10, 0);
    if (((struct Flags0208fd70 *)(e + 0x134))->b1)
        NNS_G3dMdlSetMdlCullMode((NNSG3dResMdl *)(*(int *)(e + 0x80)), 10, 3);
    func_ov022_0208ffe8(e + 8);
    NNS_G3dMdlSetMdlCullMode((NNSG3dResMdl *)(*(int *)(e + 0x80)), 10, 3);
}
