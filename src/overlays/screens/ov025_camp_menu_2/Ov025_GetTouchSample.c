/* Copies the eight-byte point (+0x1c) into the output and returns it. */


#include <stdint.h>
#include "nitro/mi/memory.h"

int Ov025_GetTouchSample(int arg0, int arg1) {
    MI_CpuCopy8((const void *)(intptr_t)(arg0 + 0x4a44), (void *)(intptr_t)arg1, 8);
    return arg1;
}
