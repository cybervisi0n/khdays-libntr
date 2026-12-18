/* Continue walking self's object list (head at self+0x18) from `obj` and return the
 * next entry whose field_0x10 is 0, or NULL if the list ends first. */

#include "nnsys/fnd/list.h"

void *Ov005_FindListObjectWithField10Zero(int self, void *obj) {
    obj = NNS_FndGetNextListObject((NNSFndList *)(long)((void *)(self + 0x18)), (void *)(long)(obj));
    if (obj != 0) {
        do {
            if (*(int *)((char *)obj + 0x10) == 0) break;
            obj = NNS_FndGetNextListObject((NNSFndList *)(long)((void *)(self + 0x18)), (void *)(long)(obj));
        } while (obj != 0);
    }
    return obj;
}
