/* Returns the object whose callback is running (gObjSystem word 1): Obj_UpdateAll publishes each
 * object while it updates, Obj_Destroy while its destructor runs. */

#include "game/object_system.h"

struct unk_struct_RunClassConstructor *Obj_GetCurrent(void) {
    return gObjSystem.current;
}
