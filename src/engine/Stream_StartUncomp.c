/* Starts a streamed decompression of `file`: the first 0x200-byte block is read into the reader,
 * the header's size (word >> 8) picks the destination (allocated 32-byte aligned from `heap`
 * when none is given, else it must fit in *pSize), *pSize becomes the size and the uncompress
 * context (+0x400) is set up (MI_InitUncompContextLZ). The block after the header is fed at once
 * (func_02004484); unless that already finished (*pDone), block 0 of the double buffer is queued
 * with FS_ReadFileAsync. Returns the destination (0 when it does not fit). */

#include "game/file_loader.h"

extern int func_02004484(void *context, void *src, int len);

void *Stream_StartUncomp(LoaderStream *rd, FSFile *file, void *dest, int *pSize, GameHeap *heap, int unused,
                    int *pDone)
{
    int size;
    LoaderStream *m = gFileLoader.reader;

    rd->readLen[0] = FS_ReadFile(file, rd->sector[0], 0x200);
    size = *(unsigned *)rd->sector[0] >> 8;
    if (dest == 0) {
        dest = ExpHeap_AllocOrDefault(size, 0x20, heap);
    } else if (size > *pSize) {
        return 0;
    }
    *pSize = size;
    MI_InitUncompContextLZ(&rd->uncomp, (u8 *)dest, (const MICompressionHeader *)rd->sector[0]);
    m->readLen[0] -= 4;
    *pDone = func_02004484(&m->uncomp, m->sector[0] + 4, m->readLen[0]) == 0;
    if (*pDone == 0) {
        rd->readIdx = 0;
        rd->useIdx = 1;
        rd->readLen[1] = 0;
        rd->readLen[0] = 0;
        rd->readLen[rd->readIdx] =
            FS_ReadFileAsync(file, rd->sector[rd->readIdx], 0x200);
    }
    return dest;
}
