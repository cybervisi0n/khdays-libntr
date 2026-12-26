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

// Not found in libntr: SND_RegisterSeq
#ifdef SDK_BUILD_LINUX
struct ResourceSlot;
extern struct ResourceSlot *SND_RegisterSeq(const void *path, int arg);
#else
extern int SND_RegisterSeq(const void *path, int arg);
#endif

// Not found in libntr: GX_SendFifoWords
extern void GX_SendFifoWords(unsigned int command, const void *src, unsigned int words);

// libntr's VEC_Normalize returns void, while the SDK one returned the source magnitude: code that
// consumes the return value uses this wrapper, which reads the magnitude before normalising.
extern fx32 VEC_NormalizeRet(const VecFx32 *src, VecFx32 *dst);

#endif
