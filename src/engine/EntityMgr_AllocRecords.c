#include "game/entity_manager_records.h"

extern void *NNSi_FndAllocFromDefaultExpHeap(unsigned int size);
extern void *gEntityMgr;

void EntityMgr_AllocRecords(int count)
{
    struct unk_struct_EntityMgr_AllocRecords *manager = gEntityMgr;

    manager->records = NNSi_FndAllocFromDefaultExpHeap(count * sizeof(*manager->records));
    manager->recordCount = count;
}
