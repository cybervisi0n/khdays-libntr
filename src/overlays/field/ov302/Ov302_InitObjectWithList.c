#include "game/ov302.h"
#include "nitro/mi/memory.h"

extern void *Archive_LoadFile(char *name, u32 kind);
extern char gOv302UiCmStrWorldIdTextPath[];

#ifdef SDK_ARM9
extern void Ov002_InitResourceRecord(struct unk_struct_ov302_resource *resource, char *path);
#endif

void Ov302_InitObjectWithList(struct unk_struct_ov302 *query, const struct unk_struct_ov302_init *init)
{
    MI_CpuFill8(query, 0, sizeof(*query));
    NNS_FND_INIT_LIST(&query->entries, struct unk_struct_ov008_mission_list_entry, link);
#ifdef SDK_ARM9
    Ov002_InitResourceRecord(&query->resource, gOv302UiCmStrWorldIdTextPath);
#else
    {
        u32 *buffer = Archive_LoadFile(gOv302UiCmStrWorldIdTextPath, 0xe);

        query->resource.buffer = buffer;
        if (buffer != 0) {
            query->resource.count = buffer[1];
            query->resource.entries = (u8 *)buffer + buffer[0];
        }
    }
#endif
    query->selector = init->selector;
    query->records = Archive_LoadFile(init->archive, 0xe);
#ifndef SDK_ARM9
    if (query->records == 0) {
        return;
    }
#endif
    Ov302_QueryFieldBySelector(query, init->selector, init->value);
}
