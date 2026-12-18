/* Allocates the EntityManager singleton from the default heap if it is not there yet, clears the
 * whole thing, and zeroes a run of slot words. Six callers. Named from the allocate-if-null plus
 * memset shape; refine if a caller shows more. */

extern void *NNSi_FndAllocFromDefaultExpHeap(unsigned int size);
#include "nitro/mi/memory.h"
#include "game/entity_manager_records.h"

extern void *gEntityMgr;

int EntityManager_ResetSingleton(void) {
    int i;

    if (gEntityMgr == 0) {
        gEntityMgr = NNSi_FndAllocFromDefaultExpHeap(sizeof(struct unk_struct_EntityMgr_AllocRecords));
    }
    MI_CpuFill8(gEntityMgr, 0, sizeof(struct unk_struct_EntityMgr_AllocRecords));

    for (i = 0; i < 0x40; i++) {
        *(unsigned int *)((unsigned char *)gEntityMgr + i * 0x184 + 0x244) = 0x1000;
    }
    return 1;
}
