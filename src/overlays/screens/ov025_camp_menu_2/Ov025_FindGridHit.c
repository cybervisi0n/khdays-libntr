/* Ov025_FindGridHit -- find the grid hit entry matching (page, col, row) in the list at
 * obj+0x1e7c (keys at +10, +0x10, +0x12). Returns 0 when nothing matches. */


#include <stdint.h>
#include "nnsys/fnd/list.h"
int Ov025_FindGridHit(int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4) {
    intptr_t n;
    for (n = (intptr_t)NNS_FndGetNextListObject((void *)(param_1 + 0x1e7c), 0); n != 0;
         n = (intptr_t)NNS_FndGetNextListObject((void *)(param_1 + 0x1e7c), (void *)(intptr_t)n)) {
        if (*(unsigned short *)(n + 10) == param_2 &&
            *(unsigned short *)(n + 0x10) == param_3 &&
            *(unsigned short *)(n + 0x12) == param_4) {
            break;
        }
    }
    return n;
}
