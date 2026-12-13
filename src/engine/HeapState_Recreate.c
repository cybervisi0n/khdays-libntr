/* Destroys a game heap's expanded heap and recreates it over the same region (its start up to the
 * heap head's heapEnd, +0x1c) with a new allocator. Scene_AdvanceToPending empties the sub heap
 * this way between scenes. */

#include "game/heap.h"
#include <nitro/os/common/arena.h>
#include <nitro/os/common/alloc.h>
#include <nnsys/fnd/expheap.h>
#include <nnsys/fnd/allocator.h>



void HeapState_Recreate(GameHeap *heap) {
    char *old = (char *)heap->handle;
    unsigned int size = (unsigned int)(((char **)old)[7] - old);
    NNS_FndDestroyExpHeap(heap->handle);
    heap->handle = NNS_FndCreateExpHeapEx(old, size, 1);
    NNS_FndInitAllocatorForExpHeap((NNSFndAllocator *)heap->allocator, heap->handle, 4);
}
