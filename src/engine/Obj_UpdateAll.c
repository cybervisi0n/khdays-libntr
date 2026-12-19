/*
 * Obj_UpdateAll - run one frame of the object registry (gObjSystem, head at [3]). Each object
 * is published as the current one ([1]) while it runs. An update callback of -2 marks an object
 * to destroy (Obj_Destroy, unless it is protected by flag 1), -1 an idle one; any other callback
 * runs inside the object's allocator arena (obj[7]) when the registry is not paused or the object
 * runs while paused (flag 4), and a non-zero return replaces the callback. The walk continues from
 * the current object's successor ([3]). Afterwards the current object is cleared and, unless
 * paused, the frame counter ([2]) advances.
 */

#include "game/object_system.h"

void Obj_UpdateAll(int paused)
{
    struct unk_struct_RunClassConstructor *obj;
    struct unk_struct_RunClassConstructor *next;

    gObjSystem.current = gObjSystem.head;
    obj = gObjSystem.current;
    while (obj != 0) {
        switch (obj->state) {
        case -2:
            next = obj->next;
            if (!(obj->flags & 1)) {
                next = Obj_Destroy(obj);
            }
            break;
        case -1:
            next = obj->next;
            break;
        default:
            if (paused == 0 || (obj->flags & 4)) {
                GameHeap *arena = Heap_SetCurrent(obj->heap);
                intptr_t cb = ((intptr_t (*)(void))gObjSystem.current->state)();

                Heap_SetCurrent(arena);
                if (cb != 0) {
                    gObjSystem.current->state = Obj_NormalizeState(cb);
                }
            }
            next = gObjSystem.current->next;
            break;
        }
        gObjSystem.current = next;
        obj = next;
    }
    gObjSystem.current = 0;
    if (paused == 0) {
        gObjSystem.frameCount++;
    }
}
