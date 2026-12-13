/* Frees the animation player to the default heap allocator. */

#include <nitro/os/common/arena.h>
#include <nitro/os/common/alloc.h>
#include <nnsys/fnd/allocator.h>

extern void *NNSi_FndGetAllocatorForDefaultHeap(int idx);


void CamAnim_FreePlayer(void *ptr) {
    NNS_FndFreeToAllocator(NNSi_FndGetAllocatorForDefaultHeap(0), ptr);
}
