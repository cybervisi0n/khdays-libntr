/* Walk the +0x18 list, running Ov026_FreeWorkBuffers on each node then removing and freeing it. */

#include "nnsys/fnd/list.h"

extern void Ov026_FreeWorkBuffers(int node);

extern void NNSi_FndFreeFromDefaultHeap(void *obj);
void Ov026_DestroyAllListObjects_2(int param_1) {
    void *node = NNS_FndGetNextListObject((NNSFndList *)(void *)(param_1 + 0x18), (void *)0);
    while (node != 0) {
        void *next = NNS_FndGetNextListObject((NNSFndList *)(void *)(param_1 + 0x18), (void *)node);
        Ov026_FreeWorkBuffers((int)node);
        NNS_FndRemoveListObject((NNSFndList *)(void *)(param_1 + 0x18), (void *)node);
        if (node != 0) NNSi_FndFreeFromDefaultHeap(node);
        node = next;
    }
}
