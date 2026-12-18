/* Removes the item from the context list and frees it with its buffer. */


#include "nnsys/fnd/list.h"
extern void NNSi_FndFreeFromDefaultHeap(void *block);

void Ov008_RemoveAndFreeItem(void *context, void *object)
{
    NNS_FndRemoveListObject((NNSFndList *)(context + 0x1cc), object);
    NNSi_FndFreeFromDefaultHeap(*(void **)((char *)object + 0x14));
    NNSi_FndFreeFromDefaultHeap(object);
}
