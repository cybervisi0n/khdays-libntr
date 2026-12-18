/* Ov025_FirstPositiveCountNode -- return the first node in the list at obj+0x18 whose count (+0x10) is
 * positive, or 0 if none. */


#include <stdint.h>
#include "nnsys/fnd/list.h"
int Ov025_FirstPositiveCountNode(int param_1) {
    intptr_t n = (intptr_t)NNS_FndGetNextListObject((void *)(param_1 + 0x18), 0);
    if (n != 0) {
        do {
            if (*(int *)(n + 0x10) > 0) {
                break;
            }
            n = (intptr_t)NNS_FndGetNextListObject((void *)(param_1 + 0x18), (void *)(intptr_t)n);
        } while (n != 0);
    }
    return n;
}
