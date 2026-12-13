/* Allocates 4-byte-aligned memory from the given game heap's expanded heap, or from the current
 * heap when none is given. */

#include "game/heap.h"
#include "nnsys/fnd/expheap.h"

extern GameHeap *gCurrentHeap;

void *AllocFromExpHeapWrapper(u32 size, GameHeap *heap) {
    if (heap == 0) heap = gCurrentHeap;
    return NNS_FndAllocFromExpHeapEx(heap->handle, size, 4);
}
