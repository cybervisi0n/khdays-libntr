/* Removes the item from the context list and frees it with its buffer. */


#include <stdint.h>
#include "nnsys/fnd/list.h"
extern void NNSi_FndFreeFromDefaultHeap();

void Ov025_RemoveAndFreeItem(int arg0, int arg1) {
    NNS_FndRemoveListObject((NNSFndList *)(intptr_t)(arg0 + 0x1cc), (void *)(intptr_t)arg1);
    NNSi_FndFreeFromDefaultHeap(*(int *)(arg1 + 0x14));
    NNSi_FndFreeFromDefaultHeap(arg1);
}
