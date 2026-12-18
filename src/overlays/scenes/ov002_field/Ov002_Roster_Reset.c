/* Resets the roster record (valid, no members). */

#include "stdint.h"
#include "nitro/mi/memory.h"


extern int data_ov002_0207fa04;

void Ov002_Roster_Reset(void) {
    int p = *(int *)&data_ov002_0207fa04;
    *(unsigned short *)p = 1;
    MIi_CpuClear16(0xffff, (void *)(intptr_t)(p + 2), 8);
}
