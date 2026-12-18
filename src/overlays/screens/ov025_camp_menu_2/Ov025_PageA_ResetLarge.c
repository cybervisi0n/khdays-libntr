/* Clears page A (0x2b0 bytes). */

#include <stdint.h>
#include "nitro/mi/memory.h"

extern int Ov025_GetPageA();

void Ov025_PageA_ResetLarge(int arg0) {
    MI_CpuFill8((void *)(intptr_t)(Ov025_GetPageA(arg0)), 0, 0x2b0);
}
