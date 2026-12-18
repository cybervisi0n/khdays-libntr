/* Clears page A's header (0xbc bytes). */

#include <stdint.h>
#include "nitro/mi/memory.h"

extern int Ov025_GetPageA();

void Ov025_PageA_ResetSmall(int arg0) {
    int x = Ov025_GetPageA(arg0);
    MI_CpuFill8((void *)(intptr_t)x, 0, 0xbc);
    *(int *)(x + 0xb4) = 0;
    *(int *)(x + 0xb8) = 0;
    *(short *)(x + 2) = 0;
}
