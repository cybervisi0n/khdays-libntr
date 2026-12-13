#include <nitro.h>
#include "stubs.h"

void *NNS_FndAllocFromDefaultExpHeapEx(unsigned int size, int alignment)
{
    (void)size; (void)alignment;
    return 0;
}

fx32 VEC_DotProductFx16(const VecFx32 *point, const VecFx16 *normal)
{
    (void)point; (void)normal;
    return 0;
}

void NNS_FndAppendDoubleListObject(void *list, void *object)
{
    (void)list; (void)object;
}

void GX_SendFifoWords(unsigned int command, const void *src, unsigned int words)
{
    (void)command; (void)src; (void)words;
}
