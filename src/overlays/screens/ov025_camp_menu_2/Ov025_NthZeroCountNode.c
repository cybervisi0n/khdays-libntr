/* Ov025_NthZeroCountNode -- return the param_2'th node in the list at obj+0x18 counting only the
 * zero-count ones (+0x10 == 0), or 0 if there are fewer than that. */


#include <stdint.h>
#include "nnsys/fnd/list.h"
int Ov025_NthZeroCountNode(int param_1, int param_2) {
    int idx = 0;
    intptr_t n = (intptr_t)NNS_FndGetNextListObject((void *)(param_1 + 0x18), 0);
    if (n != 0) {
        do {
            if (*(int *)(n + 0x10) == 0) {
                if (idx == param_2) {
                    break;
                }
                idx = idx + 1;
            }
            n = (intptr_t)NNS_FndGetNextListObject((void *)(param_1 + 0x18), (void *)(intptr_t)n);
        } while (n != 0);
    }
    return n;
}
