/* Tears the wireless session down: releases its two service instances and clears the session
 * pointer. */

#include "game/session.h"
extern SessionCtx *NNSi_FndGetCurrentRootHeap(void);
extern struct unk_struct_RunClassConstructor *VeneerTo_Obj_Destroy(struct unk_struct_RunClassConstructor *obj);

void Session_Destroy(void) {
    SessionCtx *p = NNSi_FndGetCurrentRootHeap();
    VeneerTo_Obj_Destroy(p->handleA);
    VeneerTo_Obj_Destroy(p->handleB);
    data_0204c228 = 0;
}
