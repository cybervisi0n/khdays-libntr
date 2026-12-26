/* Msg_OpenContainerAndReadHeader -- load a "db_<lang>.p2" style resource table.
 *
 * Msg_BuildLangPath expands the caller's name into the real path; the file's 16-byte
 * header is read first, and its halfword at +2 carries the record count in bits
 * 0-8 and a flag in bit 15. The record table that follows the header is sized as
 * count * 4 bytes, plus 2 bytes per record with the record count rounded up to an
 * even number, plus another count * 8 bytes when the flag is set. A buffer of that
 * size plus the 16-byte header is taken from the default expanding heap, the header
 * is copied into it, word 1 is replaced by the caller's mode, word 2 takes the file's
 * archive pointer and word 3 is rebased onto the file's image base, and the record
 * table is read in directly behind the header. The file is closed and the buffer
 * returned; the caller owns it.
 */

#include "nitro/types.h"
#include "nitro/fs/file.h"
#include "stubs.h"

#ifdef SDK_BUILD_LINUX
#include <string.h>
#include "game/archive_linux.h"

extern int NNSi_FndFreeFromDefaultHeap(void *memory);
#else
typedef struct {
    u32 word[4];
} FileHeader;
#endif


extern void FSi_WaitForCardThread(void);
extern char *Msg_BuildLangPath(char *name);


void *Msg_OpenContainerAndReadHeader(const char *name, int mode)
{
#ifdef SDK_BUILD_LINUX
    FSFile file;
    ArchiveHeader header;
    ArchiveHeader *container = NULL;
    const char *path = Msg_BuildLangPath((char *)name);

    FS_InitFile(&file);
    FSi_WaitForCardThread();
    if (!FS_OpenFile(&file, path)) {
        return NULL;
    }
    if (FS_ReadFile(&file, &header, sizeof(header)) == sizeof(header)) {
        u32 tableSize = Archive_TableSize(&header);
        u32 headerSize = sizeof(header) + tableSize;
        size_t pathSize = strlen(path) + 1;

        if (headerSize <= header.dataOffset && header.dataOffset <= FS_GetLength(&file)) {
            container = NNS_FndAllocFromDefaultExpHeapEx(headerSize + pathSize, 4);
            if (container != NULL) {
                if (FS_ReadFile(&file, container + 1, tableSize) == (s32)tableSize) {
                    *container = header;
                    container->mode = mode;
                    memcpy((u8 *)container + headerSize, path, pathSize);
                } else {
                    NNSi_FndFreeFromDefaultHeap(container);
                    container = NULL;
                }
            }
        }
    }
    FS_CloseFile(&file);
    return container;
#else
    FSFile file;
    FileHeader header;
    u16 count;
    u32 size;
    u32 *buf;

    FS_InitFile(&file);
    FSi_WaitForCardThread();
    FS_OpenFile(&file, Msg_BuildLangPath((char *)name));
    FS_ReadFile(&file, &header, 0x10);

    {
        u16 countAndFlags = *(u16 *)((char *)&header + 2);
        u16 evenCount;

        count = countAndFlags & 0x1ff;
        evenCount = (count + 1) / 2 * 2;
        size = (u16)(evenCount * 2 + count * 4);
        if (countAndFlags & 0x8000) {
            size = (u16)(size + count * 8);
        }
    }

    buf = (u32 *)NNS_FndAllocFromDefaultExpHeapEx((u16)(size + 0x10), 4);
    *(FileHeader *)buf = header;
    buf[1] = mode;
    buf[2] = (int)FS_GetAttachedArchive(&file);
    buf[3] = buf[3] + FS_GetFileImageTop(&file);
    FS_ReadFile(&file, buf + 4, size);
    FS_CloseFile(&file);
    return buf;
#endif
}
