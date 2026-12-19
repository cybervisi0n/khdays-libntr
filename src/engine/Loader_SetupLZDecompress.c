/* Reads an LZ-compressed file's header, allocates (or checks) the destination buffer for its
 * decompressed size and initialises the decompression context; returns the buffer. */

#include "game/file_loader.h"

void *Loader_SetupLZDecompress(LoaderRequest *self, FSFile *file, void *existing, int maxSize, GameHeap *heap, int id) {
    int hdr;
    void *buf;
    unsigned size;

    (void)id;
    FS_ReadFile(file, &hdr, 4);
    size = (unsigned)hdr >> 8;
    if (existing == 0) {
        buf = ExpHeap_AllocOrDefault(size, 0x20, heap);
    } else {
        if ((int)size > maxSize) return 0;
        buf = existing;
    }
    self->dest = buf;
    self->size = size;
    MI_InitUncompContextLZ(&self->uncomp, (u8 *)buf, (const MICompressionHeader *)&hdr);
    return buf;
}
