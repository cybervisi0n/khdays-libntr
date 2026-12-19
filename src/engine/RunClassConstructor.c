#include "game/object_system.h"
#include "nitro/mi/memory.h"

struct unk_struct_RunClassConstructor *RunClassConstructor(
    struct unk_struct_RunClassConstructor *obj, const GameClassDescriptor *desc, intptr_t ctorArg)
{
    GameHeap *heap;
    struct unk_struct_RunClassConstructor *saved;
    GameHeap *token;
    intptr_t state;

    obj->flags = 0;
    obj->previousCurrent = gObjSystem.current;
    obj->classId = desc->nClassId;
    obj->groupId = desc->nGroupId;
    heap = 0;
    if (desc->pArena != 0) {
        heap = *desc->pArena;
    }
    obj->heap = heap;
    obj->auxSize = desc->nAuxSize;
    obj->state = 0;
    obj->method = desc->pfnMethod;
    obj->field28 = 0;
    token = Heap_SetCurrent(obj->heap);
    if (obj->auxSize == 0) {
        obj->aux = 0;
    } else {
        obj->aux = AllocFromExpHeapWrapper(obj->auxSize, obj->heap);
        MI_CpuFill8(obj->aux, 0, obj->auxSize);
    }
    Obj_LinkNode(obj);
    saved = gObjSystem.current;
    gObjSystem.current = obj;
    state = ((intptr_t (*)(intptr_t))desc->pfnCtor)(ctorArg);
    gObjSystem.current->state = Obj_NormalizeState(state);
    gObjSystem.current = saved;
    Heap_SetCurrent(token);
    return obj;
}
