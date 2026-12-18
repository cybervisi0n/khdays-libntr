/* If the global source pointer at data_0205ac38 is set, copy 8 bytes of it into the destination
 * and return the destination; otherwise return null. */

#include "nitro/mi/memory.h"

extern int data_ov026_02091364;
int Ov026_CopySourceBlock(int param_1) {
    int src = data_ov026_02091364;
    if (src == 0) return 0;
    MI_CpuCopy8((void *)src, (void *)param_1, 8);
    return param_1;
}
