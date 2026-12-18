/* Stores the spawn position and marks it set. */

#include "stdint.h"
#include "nitro/mi/memory.h"


extern int data_ov002_0207f62c;

void Ov002_Field_SetSpawnPos(int arg0) {
    int p = *(int *)((char *)&data_ov002_0207f62c + 4);
    MI_CpuCopy8((const void *)(intptr_t)arg0, (void *)(intptr_t)(p + 0x17c), 0xc);
    *(int *)(p + 0x9c) = 1;
}
