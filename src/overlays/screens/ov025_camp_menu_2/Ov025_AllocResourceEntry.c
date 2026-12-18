/* Takes a free resource entry and fills it with a screen resource. */

#include <stdint.h>
#include "nnsys/g2d/load/g2d_NSC_load.h"
#include "nitro/mi/memory.h"

extern int Ov025_FindFirstUnusedElem();


unsigned int * Ov025_AllocResourceEntry(int arg0, unsigned int arg1, unsigned short arg2) {
    unsigned int *p = (unsigned int *)Ov025_FindFirstUnusedElem(arg0);
    MI_CpuFill8(p, 0, 0x10);
    *(unsigned short *)p = arg2;
    p[1] = arg1;
    NNS_G2dGetUnpackedScreenData((void *)(intptr_t)arg1, (NNSG2dScreenData **)(p + 2));
    p[3] = 1;
    return p;
}
