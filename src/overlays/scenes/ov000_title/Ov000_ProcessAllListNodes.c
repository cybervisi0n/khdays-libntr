/* Walk the +0x4a38 list, invoking 02055544 on each node. */

#include "nnsys/fnd/list.h"

extern void Ov000_FillAnchorPair(int self, int node);
void Ov000_ProcessAllListNodes(int param_1) {
    void *node = NNS_FndGetNextListObject((NNSFndList *)(long)((void *)(param_1 + 0x4a38)), (void *)(long)(0));
    while (node != 0) {
        Ov000_FillAnchorPair(param_1, (int)node);
        node = NNS_FndGetNextListObject((NNSFndList *)(long)((void *)(param_1 + 0x4a38)), (void *)(long)(node));
    }
}
