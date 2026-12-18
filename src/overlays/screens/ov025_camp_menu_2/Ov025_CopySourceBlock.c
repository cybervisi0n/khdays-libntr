/* Copies the current 8-byte source block into the buffer; returns the buffer, or 0 when there is no
 * source. */

#include <stdint.h>
#include "nitro/mi/memory.h"

extern int data_ov025_020b5754;

int Ov025_CopySourceBlock(int arg0) {
    int g = data_ov025_020b5754;
    if (g == 0) {
        return 0;
    }
    MI_CpuCopy8((const void *)(intptr_t)g, (void *)(intptr_t)arg0, 8);
    return arg0;
}
