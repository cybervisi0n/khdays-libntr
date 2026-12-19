/* Returns the object frame counter (gObjSystem word 2), advanced by Obj_UpdateAll on every
 * frame that is not paused. */

#include "game/object_system.h"

int Obj_GetFrameCount(void) {
    return gObjSystem.frameCount;
}
