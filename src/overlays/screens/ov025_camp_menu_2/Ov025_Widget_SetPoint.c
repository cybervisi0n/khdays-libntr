/* Stores a widget's point (+0x2c). */


#include <stdint.h>
#include "nitro/mi/memory.h"

void Ov025_Widget_SetPoint(int arg0, int arg1, int arg2) {
    MI_CpuCopy8((const void *)(intptr_t)arg2, (void *)(intptr_t)(arg1 + 0x2c), 8);
}
