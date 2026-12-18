/* Walk the +0x18 list, running Ov005_FreeWorkBuffers on each node then removing and freeing it. */

#include "nnsys/fnd/list.h"

extern void Ov005_FreeWorkBuffers(int node);

extern void NNSi_FndFreeFromDefaultHeap(void *obj);
void Ov005_DestroyAllListObjects_2(int param_1) {
    void *node = NNS_FndGetNextListObject((NNSFndList *)(long)((void *)(param_1 + 0x18)), (void *)(long)(0));
    while (node != 0) {
        void *next = NNS_FndGetNextListObject((NNSFndList *)(long)((void *)(param_1 + 0x18)), (void *)(long)(node));
        Ov005_FreeWorkBuffers((int)node);
        NNS_FndRemoveListObject((NNSFndList *)(long)((void *)(param_1 + 0x18)), (void *)(long)(node));
        if (node != 0) NNSi_FndFreeFromDefaultHeap(node);
        node = next;
    }
}
