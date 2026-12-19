#include "game/ov302.h"

extern u32 Wcslen(const u16 *text);
extern u16 *StrCopy16(u16 *dest, const u16 *src);
extern void *NNSi_FndAllocFromDefaultExpHeap(u32 size);

u16 *Ov302_DupWideString(const u16 **end, const u16 *text)
{
    u16 *copy;
    int size;

    size = (Wcslen(text) + 1) * sizeof(*text);
    copy = NNSi_FndAllocFromDefaultExpHeap(size);

    StrCopy16(copy, text);
    if (end != 0) {
        *end = (const u16 *)((const u8 *)text + size);
    }
    return copy;
}
