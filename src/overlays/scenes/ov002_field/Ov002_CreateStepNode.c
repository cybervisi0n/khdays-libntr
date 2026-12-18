/* Allocate a 0x10-byte step node, zero it, store the caller's callback in its
 * first word and append it to the menu root's list at +0xa4. Returns the node. */

#include "nitro/mi/memory.h"
#include "nnsys/fnd/list.h"

extern void *NNSi_FndAllocFromDefaultExpHeap(unsigned int size);


extern char *data_ov002_0207f60c;

void *Ov002_CreateStepNode(void *callback) {
    void *node = NNSi_FndAllocFromDefaultExpHeap(0x10);

    MI_CpuFill8(node, 0, 0x10);
    *(void **)node = callback;
    NNS_FndAppendListObject((NNSFndList *)(data_ov002_0207f60c + 0xa4), node);
    return node;
}
