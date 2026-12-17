/* Clears 32 bytes at +0x2c00. */

#include "nitro/mi/memory.h"

void Ov022_CopyBlock2c00(void *arg0) {
    MIi_CpuClearFast(0, (u8 *)arg0 + 0x2c00, 0x20);
}
