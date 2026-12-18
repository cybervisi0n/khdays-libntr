/* Walk the +0x4a38 list, invoking Ov000_DestroyObject on each node (advancing safely first). */

#include "nnsys/fnd/list.h"

extern void Ov000_DestroyObject(int, void *);
void Ov000_DestroyAllListObjects(int param_1) {
    void *node = NNS_FndGetNextListObject((NNSFndList *)(long)((void *)(param_1 + 0x4a38)), (void *)(long)(0));
    while (node != 0) {
        void *next = NNS_FndGetNextListObject((NNSFndList *)(long)((void *)(param_1 + 0x4a38)), (void *)(long)(node));
        Ov000_DestroyObject(param_1, node);
        node = next;
    }
}
