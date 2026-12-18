/* main 0x0203d1bc-0x0203d210: the CodeWarrior exception-table index of the seven functions built
 * with exception tables.  Each entry names the function, its code size with bit 0 set (the
 * unwind descriptor is stored inline, not through a pointer) and that inline descriptor. */

#include "nitro/types.h"
#include <stdlib.h>

typedef struct ExceptionTableIndex {
    void (*function)(void);   /* 0x00: function start */
    u32 sizeAndFlags;         /* 0x04: code size | 1 (descriptor stored inline) */
    u32 descriptor;           /* 0x08: inline unwind descriptor */
} ExceptionTableIndex;

extern void StackAlloc_FreeIfSet(void);
extern void func_020200b4(void);
extern void OSi_FreeStackAlloc(void);
extern void StackAlloc_FreeIfSetB(void);
#ifndef SDK_PORT
extern void __call_static_initializers(void);
#endif

const ExceptionTableIndex data_0203d1bc[7] = {
    { StackAlloc_FreeIfSet, 0x14 | 1, 0x00100000 },
    { (void (*)(void))strtoul, 0x3e8 | 1, 0x0060ff00 },
    { (void (*)(void))strtol, 0xc8 | 1, 0x00600300 },
    { func_020200b4, 0x14 | 1, 0x00000000 },
    { OSi_FreeStackAlloc, 0x18 | 1, 0x00000000 },
    { StackAlloc_FreeIfSetB, 0x14 | 1, 0x00100000 },
#ifdef SDK_PORT
    { NULL, 0x2c | 1, 0x00100100 },
#else
    { __call_static_initializers, 0x2c | 1, 0x00100100 },
#endif
};
