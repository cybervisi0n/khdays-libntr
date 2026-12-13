/* Resizes a memory block of a game heap's expanded heap (NNS_FndResizeForMBlockExpHeap). */

#include "game/heap.h"
#include <nnsys/fnd/expheap.h>



u32 ExpHeap_ResizeBlock(GameHeap *heap, void *memoryBlock, u32 size) {
    return NNS_FndResizeForMBlockExpHeap(heap->handle, memoryBlock, size);
}
