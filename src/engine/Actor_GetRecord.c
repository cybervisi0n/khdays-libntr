#include <stddef.h>
#include <string.h>

#include "game/actor_record.h"
#include "game/collision_model_blob.h"
#include "game/entity_manager_records.h"

struct unk_struct_Actor_GetRecord_entry *Actor_GetRecord(
    const struct unk_struct_Actor_GetRecord *hit, int index)
{
    struct unk_struct_Coll_ResolveModelBlobPointers *model;
    const void *face;
    const u8 *bytes = (const u8 *)hit;
    const u8 *inlineFace = bytes + offsetof(struct unk_struct_Actor_GetRecord, inlineFace);
    struct unk_struct_Actor_GetRecord_entry *records;

    if (index == 0xff) {
        return 0;
    }

    /* Embedded battle contact blocks share the two pointer fields at the start. */
    memcpy(&face, bytes + offsetof(struct unk_struct_Actor_GetRecord, face), sizeof(face));
    if (face == inlineFace) {
        return EntityMgr_GetRecord(index);
    }

    memcpy(&model, bytes, sizeof(model));
    records = model->namedRecordsAc.pointer;
    return &records[index];
}
