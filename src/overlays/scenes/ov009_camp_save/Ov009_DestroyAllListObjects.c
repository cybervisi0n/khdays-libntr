/* Walk the +0x4a38 list, invoking Ov009_DestroyObject on each node (advancing safely first). */

#include "nnsys/fnd/list.h"

extern void Ov009_DestroyObject(int, void *);
void Ov009_DestroyAllListObjects(int param_1) {
    void *node = NNS_FndGetNextListObject((NNSFndList *)(void *)(param_1 + 0x4a38), (void *)0);
    while (node != 0) {
        void *next = NNS_FndGetNextListObject((NNSFndList *)(void *)(param_1 + 0x4a38), (void *)node);
        Ov009_DestroyObject(param_1, node);
        node = next;
    }
}
