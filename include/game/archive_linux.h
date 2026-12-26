#ifndef GAME_ARCHIVE_LINUX_H
#define GAME_ARCHIVE_LINUX_H

#include "nitro/types.h"

typedef struct ArchiveHeader {
    u16 tag;
    u16 countAndFlags;
    u32 mode;
    u32 archive;
    u32 dataOffset;
} ArchiveHeader;

static inline u32 Archive_EntryCount(const ArchiveHeader *header)
{
    return header->countAndFlags & 0x1ff;
}

static inline u32 Archive_SectorTableSize(u32 count)
{
    return ((count + 1) & ~1u) * sizeof(u16);
}

static inline u32 Archive_TableSize(const ArchiveHeader *header)
{
    u32 count = Archive_EntryCount(header);
    u32 extra = (header->countAndFlags & 0x8000) ? 8 : 0;
    return Archive_SectorTableSize(count) + count * (sizeof(u32) + extra);
}

#endif
