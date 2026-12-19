/* Loads a variable-record archive and locates its first record. */
#include "nitro/mi/memory.h"
#include "message_archive.h"

extern void *Archive_LoadFile(const char *name, u32 kind);

void Ov000_InitResourceRecord(Ov000MessageArchive *archive, const char *name) {
    const u32 *data;
    u32 offset;

    MI_CpuFill8(archive, 0, sizeof(*archive));
    data = Archive_LoadFile(name, 14);
#ifdef SDK_BUILD_LINUX
    if (data == 0) {
        return;
    }
#endif
    archive->data = data;
    offset = data[0];
    archive->count = data[1];
    archive->firstRecord = (const u8 *)archive->data + offset;
}
