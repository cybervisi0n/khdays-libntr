#ifndef GAME_ARCHIVE_H
#define GAME_ARCHIVE_H

/* A file handle naming a subfile of a packed archive that is already in memory.
 *
 * Archive_LoadFile and the loaders take either a file name or such a handle: bit 31 set, the
 * archive header's address in bits 9-30 and the subfile's index in bits 0-8. The address is kept
 * as 24 bits counted from ARCHIVE_HANDLE_BASE, word-aligned ((header + 0x8000) & 0xfffffc is
 * header - 0x01ff8000 modulo 16 MB, since 0x01ff8000 + 0x8000 is 0x02000000), so a header can lie
 * anywhere in the DS's 16 MB main RAM window from 0x01ff8000: that window is the bound.
 * Archive_OpenSubfileByHandle and Archive_SubfileIsCompressed read it back with
 * ARCHIVE_HANDLE_HEADER and ARCHIVE_HANDLE_INDEX. */

#include "nitro/types.h"

#define ARCHIVE_HANDLE_BASE 0x01ff8000
#define ARCHIVE_HANDLE_MASK 0x00fffffc

#ifdef SDK_BUILD_LINUX
#include <stdint.h>
#include "nitro/memorymap.h"

static inline BOOL Archive_IsHandle(const void *key)
{
    uintptr_t value = (uintptr_t)key;
    return (value <= UINT32_MAX || value == (uintptr_t)(intptr_t)(s32)value) &&
           (value & 0x80000000u) != 0;
}

static inline u32 Archive_EncodeHeader(const void *header)
{
    return (u32)((uintptr_t)header - HW_MAIN_MEM);
}

static inline const void *Archive_DecodeHeader(u32 offset)
{
    return (const void *)((uintptr_t)HW_MAIN_MEM + offset);
}

#define ARCHIVE_HANDLE(header, index) \
    ((Archive_EncodeHeader((const void *)(header)) << 7) | 0x80000000u | (index))
#define ARCHIVE_HANDLE_HEADER(handle) \
    Archive_DecodeHeader(((u32)(handle) >> 7) & ARCHIVE_HANDLE_MASK)
#else
#define ARCHIVE_HANDLE(header, index) \
    (((((u32)(header) + 0x8000) & ARCHIVE_HANDLE_MASK) << 7) | 0x80000000 | (index))

#define ARCHIVE_HANDLE_HEADER(handle) ((((u32)(handle) >> 7) & ARCHIVE_HANDLE_MASK) + ARCHIVE_HANDLE_BASE)
#endif
#define ARCHIVE_HANDLE_INDEX(handle) ((u32)(handle) & 0x1ff)

#endif
