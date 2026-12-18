/* Sets the mode bit on the slots of every layout entry. */


#include <stdint.h>
#include "nnsys/fnd/list.h"
extern void Ov025_ReleaseTwoSlotsEx_3();

void Ov025_ReleaseAllListSlots(int arg0, unsigned int arg1) {
    intptr_t e = (intptr_t)NNS_FndGetNextListObject((void *)(arg0 + 19000), 0);
    if (e != 0) {
        do {
            Ov025_ReleaseTwoSlotsEx_3(arg0, e, arg1);
            e = (intptr_t)NNS_FndGetNextListObject((void *)(arg0 + 19000), (void *)(intptr_t)e);
        } while (e != 0);
    }
}
