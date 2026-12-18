/* Empties the element list: clears the active bit of every element and removes it from the list,
 * then clears the list's current element (+0x18). */

#include "nnsys/fnd/list.h"



void Ov006_ClearElementList(int *r6) {
    int *r5;
    int *r4;

    r5 = NNS_FndGetNextListObject((NNSFndList *)r6, (void *)0);
    if (r5 != 0) {
        do {
            r4 = NNS_FndGetNextListObject((NNSFndList *)r6, (void *)r5);
            r5[8] &= ~1;
            NNS_FndRemoveListObject((NNSFndList *)r6, (void *)r5);
            r5 = r4;
        } while (r4 != 0);
    }
    r6[6] = 0;
}
