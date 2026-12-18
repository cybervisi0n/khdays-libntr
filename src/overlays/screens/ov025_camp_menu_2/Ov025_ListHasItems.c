/* Whether list index of the context has any item. */



#include <stdint.h>
#include "nnsys/fnd/list.h"
int Ov025_ListHasItems(void *context, int index)
{
    int result = 0;

    if (NNS_FndGetNextListObject((NNSFndList *)(context + 0x304 + index * 12), (void *)(intptr_t)result) != 0) {
        result = 1;
    }

    return result;
}
