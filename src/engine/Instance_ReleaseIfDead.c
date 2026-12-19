/* When the instance is marked dead (-2), releases it (if still live); returns whether it was dead.
 */

#include "game/object_system.h"

extern struct unk_struct_RunClassConstructor *VeneerTo_Obj_Destroy(struct unk_struct_RunClassConstructor *arg);

int Instance_ReleaseIfDead(struct unk_struct_RunClassConstructor *p) {
    int result = 0;
    if (p->state == -2) {
        if (p->flags & 1) VeneerTo_Obj_Destroy(p);
        result = 1;
    }
    return result;
}
