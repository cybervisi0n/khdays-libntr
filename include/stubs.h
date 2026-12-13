#ifndef STUBS_H
#define STUBS_H

#include "nitro/fx/fx.h"

// Add stub function declarations here

// Not found in libntrsystem: NNS_FndAllocFromDefaultExpHeapEx
extern void *NNS_FndAllocFromDefaultExpHeapEx(unsigned int size, int alignment);

// Not found in libntr: VEC_DotProductFx16
extern fx32 VEC_DotProductFx16(const VecFx32 *point, const VecFx16 *normal);

// Not found in libntrsystem: NNS_FndAppendDoubleListObject
extern void NNS_FndAppendDoubleListObject(void *list, void *object);

// Not found in libntr: GX_SendFifoWords
extern void GX_SendFifoWords(unsigned int command, const void *src, unsigned int words);

#endif
