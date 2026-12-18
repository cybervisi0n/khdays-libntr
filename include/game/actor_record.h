#ifndef GAME_ACTOR_RECORD_H
#define GAME_ACTOR_RECORD_H

#include "nitro/types.h"

struct unk_struct_Coll_ResolveModelBlobPointers;
struct unk_struct_Coll_WalkTreeForHit;

struct unk_struct_Actor_GetRecord {
    struct unk_struct_Coll_ResolveModelBlobPointers *model;
    void *face;
    struct unk_struct_Coll_WalkTreeForHit *object;
    s32 distance;
    u8 inlineFace[0x88];
};

struct unk_struct_Actor_GetRecord_entry {
    u8 field00[0x0c];
    u8 tags[4];
    s32 landingId;
};

struct unk_struct_Actor_GetRecord_entry *Actor_GetRecord(
    const struct unk_struct_Actor_GetRecord *hit, int index);

extern struct unk_struct_Actor_GetRecord data_027e0764;

#endif
