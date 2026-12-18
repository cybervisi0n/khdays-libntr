/* Returns the number of objects in the object's list. */



#include "nnsys/fnd/list.h"
int Ov025_CountListNodes(int arg0) {
    int count = 0;

    for (void *e = NNS_FndGetNextListObject((void *)(arg0 + 0x20), 0); e != 0;
         e = NNS_FndGetNextListObject((void *)(arg0 + 0x20), e))
        count++;
    return count;
}
