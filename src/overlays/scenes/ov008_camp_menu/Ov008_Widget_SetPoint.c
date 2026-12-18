/* Copy 8 bytes from param_3 into param_2+0x2c. */

#include "nitro/mi/memory.h"

void Ov008_Widget_SetPoint(int param_1, int param_2, int param_3) {
    MI_CpuCopy8((void *)param_3, (void *)(param_2 + 0x2c), 8);
}
