/* Walk the +0x4a38 list, invoking 02055544 on each node. */

#include "nnsys/fnd/list.h"

extern void Ov009_FillAnchorPair(int self, int node);
void Ov009_ProcessAllListNodes(int param_1) {
    void *node = NNS_FndGetNextListObject((NNSFndList *)(void *)(param_1 + 0x4a38), (void *)0);
    while (node != 0) {
        Ov009_FillAnchorPair(param_1, (int)node);
        node = NNS_FndGetNextListObject((NNSFndList *)(void *)(param_1 + 0x4a38), (void *)node);
    }
}
