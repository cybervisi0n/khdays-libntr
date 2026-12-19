/*
 * Obj_Destroy - tear down and free an object. Enters a scoped allocator arena
 * (Heap_SetCurrent(obj[7])), publishes the object as the "currently destroying" one in the registry
 * global (gObjSystem.current) while its destructor callback (obj[6], if any) runs, restores the
 * previous value, unlinks it from the object registry (Obj_UnlinkNode), frees its auxiliary buffer
 * (obj[8]) if present, frees the object itself through the heap wrapper (ExpHeap_Free with
 * gMainHeap[0]), leaves the arena, and returns the object's saved field obj[3].
 *
 * ARM. Matching notes: cache the destructor pointer in a local (obj[6] is loaded once for the null
 * check AND the call) and declare the saved-global local BEFORE the arena handle so mwcc keeps the
 * object in r5 and the saved value in r6 (declaring them the other way swaps the pair).
 */

#include "game/object_system.h"

extern void NNSi_FndFreeFromDefaultHeap(void *p);
extern GameHeap *gMainHeap;

struct unk_struct_RunClassConstructor *Obj_Destroy(struct unk_struct_RunClassConstructor *obj)
{
    struct unk_struct_RunClassConstructor *saved;
    GameClassFn cb;
    GameHeap *previous;

    previous = Heap_SetCurrent(obj->heap);
    saved = gObjSystem.current;
    gObjSystem.current = obj;
    cb = obj->method;
    if (cb != 0) {
        cb();
    }
    obj->flags = 0;
    gObjSystem.current = saved;
    Obj_UnlinkNode(obj);
    saved = obj->next;
    if (obj->aux != 0) {
        NNSi_FndFreeFromDefaultHeap(obj->aux);
    }
    ExpHeap_Free(obj, gMainHeap);
    Heap_SetCurrent(previous);
    return saved;
}
