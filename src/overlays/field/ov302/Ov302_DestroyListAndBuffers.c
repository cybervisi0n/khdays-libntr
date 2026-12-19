#include "game/ov302.h"

extern void NNSi_FndFreeFromDefaultHeap(void *buffer);

#ifdef SDK_ARM9
extern void Ov002_FreeResourceRecordBuffer(struct unk_struct_ov302_resource *resource);
#endif

void Ov302_DestroyListAndBuffers(struct unk_struct_ov302 *query)
{
#ifdef SDK_ARM9
    Ov002_FreeResourceRecordBuffer(&query->resource);
#else
    if (query->resource.buffer != 0) {
        NNSi_FndFreeFromDefaultHeap(query->resource.buffer);
    }
#endif
    Ov302_DestroyAllListObjects(query);
    if (query->records != 0) {
        NNSi_FndFreeFromDefaultHeap((void *)query->records);
        query->records = 0;
    }
}
