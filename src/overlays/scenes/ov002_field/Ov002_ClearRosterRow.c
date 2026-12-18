/* Clears a fixed-size block of the root field object. */

#include "stdint.h"
#include "nitro/mi/memory.h"


extern int data_ov002_0207fa00;

void Ov002_ClearRosterRow(void) {
    MI_CpuFill8((void *)(intptr_t)(*(int *)&data_ov002_0207fa00 + 0x8b7c), 0, 0x2c);
}
