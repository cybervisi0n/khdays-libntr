#include <string.h>

#include "game/entity_manager_records.h"

extern void *gEntityMgr;

void StoreToGlobalIndexedIfSet(int index, int *arg1)
{
    struct unk_struct_EntityMgr_AllocRecords *manager = gEntityMgr;

    if (manager != 0 && manager->records != 0) {
        memcpy(manager->records[index].tags, arg1, sizeof(manager->records[index].tags));
    }
}
