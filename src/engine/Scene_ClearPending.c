/* Clears the 0x14-byte pending scene record; returns 1. */

#include "nitro/mi/memory.h"
#include "game/scene_control.h"

int Scene_ClearPending(void) {
    MI_CpuFill8(&gSceneCtl, 0, sizeof(gSceneCtl));
    return 1;
}
