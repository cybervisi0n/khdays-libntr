/* Ov000_ForEachListNode -- apply Ov000_ReleaseTwoSlotsEx_2(.,.,param_2) to every node in the object list
 * at param_1+0x4a38. */

#include "nnsys/fnd/list.h"


extern void Ov000_ReleaseTwoSlotsEx_2(int owner, int node, unsigned int arg);

void Ov000_ForEachListNode(int param_1, unsigned int param_2) {
    void *node = NNS_FndGetNextListObject((NNSFndList *)(long)(param_1 + 0x4a38), (void *)0);
    if (node != 0) {
        do {
            Ov000_ReleaseTwoSlotsEx_2(param_1, (int)(long)node, param_2);
            node = NNS_FndGetNextListObject((NNSFndList *)(long)(param_1 + 0x4a38), node);
        } while (node != 0);
    }
}
