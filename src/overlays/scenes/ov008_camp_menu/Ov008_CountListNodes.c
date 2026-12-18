/* Returns the number of objects in the object's list. */


#include "nnsys/fnd/list.h"

int Ov008_CountListNodes(void *object)
{
    int count = 0;
    void *entry = NNS_FndGetNextListObject((NNSFndList *)(object + 0x20), 0);

    while (entry != 0) {
        count++;
        entry = NNS_FndGetNextListObject((NNSFndList *)(object + 0x20), entry);
    }

    return count;
}
