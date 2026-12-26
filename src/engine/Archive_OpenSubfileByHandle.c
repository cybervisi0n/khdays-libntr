/* Opens a file inside a packed archive by its handle (game/archive.h): the handle names the archive
 * header (ARCHIVE_HANDLE_HEADER) and the subfile (ARCHIVE_HANDLE_INDEX), whose offset and size are
 * read from the header's tables. */

#include "nitro/types.h"
#include "nitro/fs/file.h"
#include "game/archive.h"

#ifdef SDK_BUILD_LINUX
#include "game/archive_linux.h"
#endif

BOOL Archive_OpenSubfileByHandle(FSFile *file, u32 id)
{
#ifdef SDK_BUILD_LINUX
    const ArchiveHeader *header = ARCHIVE_HANDLE_HEADER(id);
    const u16 *sectors = (const u16 *)(header + 1);
    u32 count = Archive_EntryCount(header);
    u32 index = ARCHIVE_HANDLE_INDEX(id);
    const u32 *sizes = (const u32 *)((const u8 *)sectors + Archive_SectorTableSize(count));
    const char *path = (const char *)sectors + Archive_TableSize(header);
    u32 sectorOffset;
    u32 start;
    u32 length;
    u32 fileSize;

    if (index >= count || !FS_OpenFile(file, path)) {
        return FALSE;
    }
    fileSize = FS_GetLength(file);
    sectorOffset = (u32)sectors[index] << 9;
    length = sizes[index] & 0x7fffffff;
    if (header->dataOffset > fileSize || sectorOffset > fileSize - header->dataOffset) {
        FS_CloseFile(file);
        return FALSE;
    }
    start = header->dataOffset + sectorOffset;
    if (length > fileSize - start || !FS_SeekFile(file, start, FS_SEEK_SET)) {
        FS_CloseFile(file);
        return FALSE;
    }
    file->prop.file.top = start;
    file->prop.file.bottom = start + length;
    return TRUE;
#else
    u32 mask = 0x00fffffc;
    u32 base = ARCHIVE_HANDLE_HEADER(id);
    u16 idx  = (u16)ARCHIVE_HANDLE_INDEX(id);
    u8 *p = (u8 *)base;
    u32 top = *(u32 *)(p + 0xc) + ((u32)*(u16 *)(p + idx * 2 + 0x10) << 9);
    FSArchive *arc = *(FSArchive **)(p + 8);
    s32 half = (s32)((*(u16 *)(p + 2) & (mask >> 15)) + 1) / 2;
    u8 *q = p + (u32)((u16)(half * 2)) * 2;
    u32 raw = *(u32 *)(q + idx * 4 + 0x10) & 0x7fffffff;
    return FS_OpenFileDirect(file, arc, top, top + raw, 0);
#endif
}
