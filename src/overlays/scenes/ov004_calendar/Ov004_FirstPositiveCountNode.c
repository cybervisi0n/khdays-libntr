/* Ov004_FirstPositiveCountNode -- return the first node in the list at obj+0x18 whose count (+0x10) is
 * positive, or 0 if none. */

#include "nnsys/fnd/list.h"



void *Ov004_FirstPositiveCountNode(int param_1) {
    void *n = NNS_FndGetNextListObject((NNSFndList *)(param_1 + 0x18), (void *)0);
    if (n != 0) {
        do {
            if (*(int *)((char *)n + 0x10) > 0) {
                break;
            }
            n = NNS_FndGetNextListObject((NNSFndList *)(param_1 + 0x18), n);
        } while (n != 0);
    }
    return n;
}
