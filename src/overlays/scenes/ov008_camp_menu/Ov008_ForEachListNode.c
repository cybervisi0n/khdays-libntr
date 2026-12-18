/* Ov008_ForEachListNode -- apply Ov008_ReleaseTwoSlotsEx_2(.,.,param_2) to every node in the object list
 * at param_1+0x4a38. */

#include <stdint.h>
#include "nnsys/fnd/list.h"
extern void Ov008_ReleaseTwoSlotsEx_2(int owner, int node, unsigned int arg);

void Ov008_ForEachListNode(int param_1, unsigned int param_2) {
    intptr_t node = (intptr_t)NNS_FndGetNextListObject((void *)(param_1 + 0x4a38), 0);
    if (node != 0) {
        do {
            Ov008_ReleaseTwoSlotsEx_2(param_1, node, param_2);
            node = (intptr_t)NNS_FndGetNextListObject((void *)(param_1 + 0x4a38), (void *)(intptr_t)node);
        } while (node != 0);
    }
}
