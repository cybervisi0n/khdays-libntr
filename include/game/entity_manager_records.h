#ifndef GAME_ENTITY_MANAGER_RECORDS_H
#define GAME_ENTITY_MANAGER_RECORDS_H

#include <stdint.h>

#include "game/actor_record.h"

struct unk_struct_EntityMgr_AllocRecords {
    u8 field00[0x61c4];
#if UINTPTR_MAX == UINT32_MAX
    struct unk_struct_Actor_GetRecord_entry *records;
#else
    u32 field61c4;
#endif
    s32 recordCount;
    u8 field61cc[0xa4d4 - 0x61cc];
#if UINTPTR_MAX > UINT32_MAX
    /* Preserve the offsets of the inline track data and other legacy fields. */
    struct unk_struct_Actor_GetRecord_entry *records;
#endif
};

struct unk_struct_Actor_GetRecord_entry *EntityMgr_GetRecord(int index);

#endif
