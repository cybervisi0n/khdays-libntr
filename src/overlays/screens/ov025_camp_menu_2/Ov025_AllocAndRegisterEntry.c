/* Allocates a list entry for a value and appends it to the menu's list; returns it. */

#include <stdint.h>
#include "nnsys/fnd/list.h"
#include "nitro/mi/memory.h"

extern int NNSi_FndAllocFromDefaultExpHeap();

extern int data_ov025_020b5744;

unsigned int * Ov025_AllocAndRegisterEntry(unsigned int arg0) {
    unsigned int *p;
    if (arg0 == 0) return (unsigned int *)arg0;
    p = (unsigned int *)NNSi_FndAllocFromDefaultExpHeap(0x10);
    MI_CpuFill8(p, 0, 0x10);
    *p = arg0;
    NNS_FndAppendListObject((NNSFndList *)(*(int *)((char *)&data_ov025_020b5744 + 4) + 0x9660), (void *)(intptr_t)((int)p));
    return p;
}
