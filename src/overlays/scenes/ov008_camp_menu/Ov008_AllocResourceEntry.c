/* Build a record via ov000_02056094, zero it (0x10 bytes), store the key/owner, register it via
 * 02011a6c, mark it active (+0xc=1) and return it. */
#include <stdint.h>
#include "nnsys/g2d/load/g2d_NSC_load.h"
#include "nitro/mi/memory.h"

extern int Ov008_FindFirstUnusedElem(int a);

int Ov008_AllocResourceEntry(int a, int b, unsigned short c) {
    int obj = Ov008_FindFirstUnusedElem(a);
    MI_CpuFill8((void *)obj, 0, 0x10);
    *(unsigned short *)(obj) = c;
    *(int *)(obj + 4) = b;
    NNS_G2dGetUnpackedScreenData((void *)(intptr_t)b, (NNSG2dScreenData **)(intptr_t)(obj + 8));
    *(int *)(obj + 0xc) = 1;
    return obj;
}
