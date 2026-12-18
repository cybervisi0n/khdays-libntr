/* Creates the main and sub expanded heaps and their allocators, points gMainHeap and gSubHeap at
 * them and makes the sub heap current (game/heap.h). */

#include "nitro/os/common/arena.h"
#include "nitro/os/common/alloc.h"
#include "nitro/types.h"
#include "nnsys/fnd/allocator.h"


#include "game/heap.h"

extern void Ov001_CreateMainAndSubHeaps(NNSFndHeapHandle *outMainHeap, NNSFndHeapHandle *outSubHeap);

extern GameHeap *gMainHeap;
extern GameHeap *gCurrentHeap;
extern GameHeap *gSubHeap;
extern NNSFndHeapHandle gSubHeapHandle;
extern NNSFndAllocator gSubHeapAllocator;
extern NNSFndHeapHandle gMainHeapHandle;
extern NNSFndAllocator gMainHeapAllocator;

void Ov001_InitGameHeaps(void) {
    NNSFndHeapHandle mainHeap;
    NNSFndHeapHandle subHeap;

    Ov001_CreateMainAndSubHeaps(&mainHeap, &subHeap);
    gMainHeapHandle = mainHeap;
    NNS_FndInitAllocatorForExpHeap(&gMainHeapAllocator, mainHeap, 4);
    gMainHeap = (GameHeap *)&gMainHeapHandle;
    gSubHeapHandle = subHeap;
    NNS_FndInitAllocatorForExpHeap(&gSubHeapAllocator, subHeap, 4);
    gSubHeap = (GameHeap *)&gSubHeapHandle;
    gCurrentHeap = (GameHeap *)&gSubHeapHandle;
}
