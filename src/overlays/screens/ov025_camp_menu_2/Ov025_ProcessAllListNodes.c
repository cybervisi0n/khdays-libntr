/* Walk the +0x4a38 list, invoking Ov025_FillAnchorPair on each node. */


#include <stdint.h>
#include "nnsys/fnd/list.h"
extern void Ov025_FillAnchorPair();

void Ov025_ProcessAllListNodes(int arg0) {
    intptr_t e = (intptr_t)NNS_FndGetNextListObject((void *)(arg0 + 19000), 0);
    if (e != 0) {
        do {
            Ov025_FillAnchorPair(arg0, e);
            e = (intptr_t)NNS_FndGetNextListObject((void *)(arg0 + 19000), (void *)(intptr_t)e);
        } while (e != 0);
    }
}
