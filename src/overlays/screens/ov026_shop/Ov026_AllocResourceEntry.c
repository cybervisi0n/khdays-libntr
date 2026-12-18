/* Build a record via ov000_02056094, zero it (0x10 bytes), store the key/owner, register it via
 * 02011a6c, mark it active (+0xc=1) and return it. */

#include "nitro/mi/memory.h"
#include "nnsys/g2d/load/g2d_NSC_load.h"

extern int Ov026_FindFirstUnusedElem(int a);

int Ov026_AllocResourceEntry(int a, int b, unsigned short c) {
    int obj = Ov026_FindFirstUnusedElem(a);
    MI_CpuFill8((void *)obj, 0, 0x10);
    *(unsigned short *)(obj) = c;
    *(int *)(obj + 4) = b;
    NNS_G2dGetUnpackedScreenData((void *)(long)b, (NNSG2dScreenData **)(long)(obj + 8));
    *(int *)(obj + 0xc) = 1;
    return obj;
}
