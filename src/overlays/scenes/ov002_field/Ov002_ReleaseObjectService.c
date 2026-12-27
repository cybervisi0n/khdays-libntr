#include "game/ov002.h"
#include "game/object_system.h"
extern struct unk_struct_RunClassConstructor *VeneerTo_Obj_Destroy(struct unk_struct_RunClassConstructor *);
void Ov002_ReleaseObjectService(void) {
    if (data_ov002_0207fa18.task) {
        VeneerTo_Obj_Destroy(data_ov002_0207fa18.task);
        data_ov002_0207fa18.task = 0;
    }
}
