/* Finds the list element with the given id in the context's element list; NULL for a negative id or
 * when absent. */

#include "nnsys/fnd/list.h"


int *Ov005_FindEntryById(char *r4, int r5) {
    int *r1;

    r1 = 0;
    if (r5 >= 0) {
        r1 = NNS_FndGetNextListObject((NNSFndList *)(long)(r4 + 0x4a38), (void *)(long)(0));
        if (r1 != 0) {
            r4 += 0x238;
            do {
                if (r1[3] == r5)
                    break;
                r1 = NNS_FndGetNextListObject((NNSFndList *)(long)(r4 + 0x4800), (void *)(long)(r1));
            } while (r1 != 0);
        }
    }
    return r1;
}
