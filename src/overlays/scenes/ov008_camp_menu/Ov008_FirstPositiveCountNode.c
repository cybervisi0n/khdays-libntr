/* Returns the first list entry whose count (+0x10) is positive, or NULL. */


#include "nnsys/fnd/list.h"

void *Ov008_FirstPositiveCountNode(void *context)
{
    void *entry = NNS_FndGetNextListObject((NNSFndList *)(context + 0x18), 0);

    while (entry != 0) {
        if (*(int *)((char *)entry + 0x10) > 0) {
            break;
        }
        entry = NNS_FndGetNextListObject((NNSFndList *)(context + 0x18), entry);
    }

    return entry;
}
