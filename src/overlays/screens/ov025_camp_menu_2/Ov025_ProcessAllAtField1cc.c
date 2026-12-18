/* Removes and frees every item of the object's list (+0x1cc). */


#include <stdint.h>
#include "nnsys/fnd/list.h"
extern void Ov025_RemoveAndFreeItem();

void Ov025_ProcessAllAtField1cc(int arg0) {
    intptr_t e = (intptr_t)NNS_FndGetNextListObject((void *)(arg0 + 0x1cc), 0);
    if (e == 0) return;
    do {
        intptr_t next = (intptr_t)NNS_FndGetNextListObject((void *)(arg0 + 0x1cc), (void *)(intptr_t)e);
        Ov025_RemoveAndFreeItem(arg0, e);
        e = next;
    } while (e != 0);
}
