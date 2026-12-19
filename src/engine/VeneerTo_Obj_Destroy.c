/* Interworking tail-call veneer (`ldr ip,[pc] ; bx ip`): forwards to Obj_Destroy. */
#include "game/object_system.h"

struct unk_struct_RunClassConstructor *VeneerTo_Obj_Destroy(struct unk_struct_RunClassConstructor *arg0) {
    return Obj_Destroy(arg0);
}
