/* Creates the main and sub expanded heaps and their allocators, points gMainHeap and gSubHeap at
 * them and makes the sub heap current (game/heap.h). */

#include "nitro/os/common/arena.h"
#include "nitro/os/common/alloc.h"
#include "nitro/types.h"
#include "nnsys/fnd/allocator.h"


#include "game/heap.h"

extern void Ov001_CreateMainAndSubHeaps(NNSFndHeapHandle *outMainHeap, NNSFndHeapHandle *outSubHeap);

static GameHeap mainHeap;
static GameHeap subHeap;

GameHeap *gMainHeap = &mainHeap;
GameHeap *gSubHeap = &subHeap;
GameHeap *gCurrentHeap = &subHeap;

void Ov001_InitGameHeaps(void)
{
    Ov001_CreateMainAndSubHeaps(&mainHeap.handle, &subHeap.handle);
    NNS_FndInitAllocatorForExpHeap(&mainHeap.allocator, mainHeap.handle, 4);
    NNS_FndInitAllocatorForExpHeap(&subHeap.allocator, subHeap.handle, 4);
    gCurrentHeap = &subHeap;
}
