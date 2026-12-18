/* Removes the block from the object's list and frees it. */


#include <stdint.h>
#include "nnsys/fnd/list.h"
extern void NNSi_FndFreeFromDefaultHeap();

void Ov025_RemoveAndFreeBlock(int arg0, int arg1) {
    NNS_FndRemoveListObject((NNSFndList *)(intptr_t)(arg0 + 0x1e7c), (void *)(intptr_t)arg1);
    if (arg1 == 0) {
        return;
    }
    NNSi_FndFreeFromDefaultHeap(arg1);
}
