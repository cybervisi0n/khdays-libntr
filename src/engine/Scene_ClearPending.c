/* Clears the 0x14-byte pending scene record; returns 1. */

#include "nitro/mi/memory.h"
extern char gSceneCtl[];

int Scene_ClearPending(void) {
    MI_CpuFill8(gSceneCtl, 0, 0x14);
    return 1;
}
