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

int SND_RegisterSeq(const void *path, int arg)
{
    (void)path; (void)arg;
    return 0;
}

void GX_SendFifoWords(unsigned int command, const void *src, unsigned int words)
{
    (void)command; (void)src; (void)words;
}

fx32 VEC_NormalizeRet(const VecFx32 *src, VecFx32 *dst)
{
    fx32 mag = VEC_Mag(src);

    VEC_Normalize(src, dst);
    return mag;
}
