#include "game/entity_manager_records.h"

extern void *gEntityMgr;

struct unk_struct_Actor_GetRecord_entry *EntityMgr_GetRecord(int index)
{
    const struct unk_struct_EntityMgr_AllocRecords *manager = gEntityMgr;

    if (index == 0xff || manager == 0 || manager->records == 0) {
        return 0;
    }
    return &manager->records[index];
}
