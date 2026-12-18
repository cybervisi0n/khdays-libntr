/* Ov008_ForEachNode -- apply Ov008_RemoveAndFreeItem to every node in the object list at
 * param_1+0x1cc (fetching the next link before the callback, so callbacks may unlink). */

#include <stdint.h>
#include "nnsys/fnd/list.h"
extern void Ov008_RemoveAndFreeItem(int owner, int node);

void Ov008_ForEachNode(int param_1) {
    intptr_t node = (intptr_t)NNS_FndGetNextListObject((void *)(param_1 + 0x1cc), 0);
    intptr_t next;
    if (node == 0) {
        return;
    }
    do {
        next = (intptr_t)NNS_FndGetNextListObject((void *)(param_1 + 0x1cc), (void *)(intptr_t)node);
        Ov008_RemoveAndFreeItem(param_1, node);
        node = next;
    } while (next != 0);
}
