#include <nitro/mi/memory.h>
#include "game/object_system.h"
/* Clear the 0x100-byte scratch table and reset the three cursor words of its header. */
void Obj_InitSystem(void) {
    MI_CpuFill8(gObjKeyBuckets, 0, sizeof(gObjKeyBuckets));
    gObjSystem.head = 0;
    gObjSystem.current = 0;
    gObjSystem.frameCount = 0;
}
