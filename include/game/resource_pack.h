#ifndef GAME_RESOURCE_PACK_H
#define GAME_RESOURCE_PACK_H

#include "nitro/types.h"

#define RESOURCE_PACK_MODEL 0x4850414bu
#define RESOURCE_PACK_SECTION_COUNT 8

typedef struct ResourcePack {
    u32 signature;
    u32 ready;
    s32 sections[RESOURCE_PACK_SECTION_COUNT];
} ResourcePack;

typedef struct ResourcePackSection {
    u32 count;
    u32 offsets[];
} ResourcePackSection;

static inline const ResourcePackSection *ResourcePack_GetSection(const ResourcePack *pack, unsigned section)
{
    s32 offset = pack->sections[section];
    if (offset < 0) {
        return NULL;
    }
    return (const ResourcePackSection *)((const u8 *)pack + offset);
}

#endif
