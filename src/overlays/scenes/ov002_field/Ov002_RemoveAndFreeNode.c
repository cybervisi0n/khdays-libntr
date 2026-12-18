/* Removes a node from the field context's list (+0xa4) and frees it. */

#include "stdint.h"
#include "nnsys/fnd/list.h"



extern void NNSi_FndFreeFromDefaultHeap();
extern int data_ov002_0207f60c;

void Ov002_RemoveAndFreeNode(int arg0) {
    NNS_FndRemoveListObject((NNSFndList *)(intptr_t)(*(int *)&data_ov002_0207f60c + 0xa4), (void *)(intptr_t)arg0);
    if (arg0 == 0) {
        return;
    }
    NNSi_FndFreeFromDefaultHeap(arg0);
}
