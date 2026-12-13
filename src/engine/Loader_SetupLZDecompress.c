/* Reads an LZ-compressed file's header, allocates (or checks) the destination buffer for its
 * decompressed size and initialises the decompression context; returns the buffer. */

#include "game/engine.h"
#include "game/heap.h"
#include "nitro/fs/file.h"
#include "nitro/mi/uncomp_stream.h"




void *Loader_SetupLZDecompress(char *self, void *file, int existing, int maxSize, int **heap) {
    int hdr;
    void *buf;
    unsigned size;

    FS_ReadFile((FSFile *)file, &hdr, 4);
    size = (unsigned)hdr >> 8;
    if (existing == 0) {
        buf = ExpHeap_AllocOrDefault(size, 0x20, (GameHeap *)heap);
    } else {
        if ((int)size > maxSize) return 0;
        buf = (void *)existing;
    }
    *(void **)(self + 0x28) = buf;
    *(unsigned *)(self + 0x2c) = size;
    MI_InitUncompContextLZ((MIUncompContextLZ *)(self + 0x14), (u8 *)buf, (const MICompressionHeader *)&hdr);
    return buf;
}
