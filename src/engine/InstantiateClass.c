#include "game/object_system.h"

extern GameHeap *gMainHeap;

struct unk_struct_RunClassConstructor *InstantiateClass(const GameClassDescriptor *desc, intptr_t arg)
{
    struct unk_struct_RunClassConstructor *obj = AllocFromExpHeapWrapper(sizeof(*obj), gMainHeap);

    return RunClassConstructor(obj, desc, arg);
}
