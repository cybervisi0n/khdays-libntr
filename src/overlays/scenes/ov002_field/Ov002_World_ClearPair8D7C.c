/* Clears the world's 8-byte pair at +0x8d7c. */

#include "stdint.h"
#include "nitro/mi/memory.h"


extern int data_ov002_0207fa00;

void Ov002_World_ClearPair8D7C(void) {
    MI_CpuFill8((void *)(intptr_t)(*(int *)&data_ov002_0207fa00 + 0x8d7c), 0, 8);
}
