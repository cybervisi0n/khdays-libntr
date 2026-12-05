/* Frees the animation player to the default heap allocator. */

extern int NNSi_FndGetAllocatorForDefaultHeap();


void CamAnim_FreePlayer(void *ptr) {
    NNS_FndFreeToAllocator(NNSi_FndGetAllocatorForDefaultHeap(0), ptr);
}
