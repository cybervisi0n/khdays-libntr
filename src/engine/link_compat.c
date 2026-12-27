/* Compatibility entry points for SDK routines and compiler helpers named in the decompilation. */
#include <ctype.h>
#include <limits.h>
#include <stdlib.h>
#include <string.h>

#include <nitro.h>
#include <nnsys/g3d.h>
#include <nnsys/fnd.h>
#include <nnsys/snd.h>
#include "game/heap.h"

#undef STD_StrCat

extern int data_027e0088;
extern u32 data_0204c168[10];

#ifdef SDK_BUILD_LINUX
extern u8 data_027e0080;
extern int GetMasterBrightnessMain(void);
extern int GetMasterBrightnessSub(void);
#endif

void ScaleVec3Fx12(fx32 scale, const VecFx32 *src, VecFx32 *dst)
{
    dst->x = FX_Mul(scale, src->x);
    dst->y = FX_Mul(scale, src->y);
    dst->z = FX_Mul(scale, src->z);
}

#ifdef SDK_PORT
void MIi_CpuClearFast(u32 value, void *dst, u32 size)
{
    MIi_CpuClear32(value, dst, size);
}

/* libntr performs division and square root in software on the host. */
void CP_SaveContext(CPContext *context)
{
    memset(context, 0, sizeof(*context));
}

void CPi_RestoreContext(const CPContext *context)
{
    (void)context;
}
#endif

int INITi_CpuClear32_0x01ff86fc(u32 value, void *dst, u32 size)
{
    MIi_CpuClear32(value, dst, size);
    return 0;
}

void *NNSi_FndAllocFromDefaultExpHeap(u32 size)
{
    GameHeap *heap = Heap_GetCurrent();
    return heap ? AllocFromExpHeapWrapper(size, heap) : NULL;
}

int NNSi_FndFreeFromDefaultHeap(void *block)
{
    if (block) {
        NNSFndHeapHandle heap = NNS_FndFindContainHeap(block);
        if (heap)
            NNS_FndFreeToExpHeap(heap, block);
    }
    return 0;
}

NNSFndAllocator *NNSi_FndGetAllocatorForDefaultHeap(int index)
{
    GameHeap *heap = Heap_GetCurrent();
    (void)index;
    return heap ? &heap->allocator : NULL;
}

void *AllocatorAllocForExpHeap(NNSFndAllocator *allocator, u32 size)
{
    return NNS_FndAllocFromExpHeapEx(allocator->pHeap, size, (int)allocator->heapParam1);
}

void AllocatorFreeForExpHeap(NNSFndAllocator *allocator, void *block)
{
    NNS_FndFreeToExpHeap(allocator->pHeap, block);
}

void *AllocatorAllocForFrmHeap(NNSFndAllocator *allocator, u32 size)
{
    return NNS_FndAllocFromFrmHeapEx(allocator->pHeap, size, (int)allocator->heapParam1);
}

void AllocatorFreeForFrmHeap(NNSFndAllocator *allocator, void *block)
{
    /* Individual allocations in a frame heap cannot be freed. */
    (void)allocator;
    (void)block;
}

void *AllocatorAllocForUnitHeap(NNSFndAllocator *allocator, u32 size)
{
    return size <= NNS_FndGetMemBlockSizeForUnitHeap(allocator->pHeap)
         ? NNS_FndAllocFromUnitHeap(allocator->pHeap) : NULL;
}

void AllocatorFreeForUnitHeap(NNSFndAllocator *allocator, void *block)
{
    NNS_FndFreeToUnitHeap(allocator->pHeap, block);
}

void *AllocatorAllocForSDKHeap(NNSFndAllocator *allocator, u32 size)
{
    return OS_AllocFromHeap((OSArenaId)allocator->heapParam1, (OSHeapHandle)allocator->heapParam2, size);
}

void AllocatorFreeForSDKHeap(NNSFndAllocator *allocator, void *block)
{
    OS_FreeToHeap((OSArenaId)allocator->heapParam1, (OSHeapHandle)allocator->heapParam2, block);
}

#include "game/vblank.h"
void OSi_VBlankInterruptHandler(void)
{
#ifdef SDK_BUILD_LINUX
    u8 pendingBrightness = data_027e0080 & 3;
    data_027e0080 &= ~pendingBrightness;
    if (pendingBrightness & 1) {
        GX_SetMasterBrightness(GetMasterBrightnessMain());
    }
    if (pendingBrightness & 2) {
        GXS_SetMasterBrightness(GetMasterBrightnessSub());
    }
#endif
    VBlankCallbackEntry *entry = data_027e008c;
    while (entry) {
        VBlankCallbackEntry *next = entry->next;
        if (entry->active) entry->callback();
        entry = next;
    }
    ++data_027e0088;
    OS_SetIrqCheckFlag(OS_IE_V_BLANK);
}

u32 VBlank_GetCount(void)
{
    return data_027e0088;
}

int Mem_CompareBytes(const void *a, const void *b, u32 size)
{
    return memcmp(a, b, size);
}

int func_0202019c(const char *a, const char *b, u32 size)
{
    while (size--) {
        int first = tolower((unsigned char)*a++);
        int second = tolower((unsigned char)*b++);
        if (first != second || first == 0)
            return first - second;
    }
    return 0;
}

int func_020200b4(const char *text)
{
    return atoi(text);
}

/* CodeWarrior's 32-bit division helpers return quotient and remainder in two registers.
 * The decompiled callers consume either the low word or both words of the packed result. */
u64 func_02020400(int numerator, int denominator)
{
    if (denominator == 0)
        return (u64)(u32)numerator << 32;

    s64 n = numerator;
    return ((u64)(u32)(n % denominator) << 32) | (u32)(n / denominator);
}

u64 Math_DivMod(u32 numerator, u32 denominator)
{
    if (denominator == 0)
        return (u64)numerator << 32;

    return ((u64)(numerator % denominator) << 32) | (numerator / denominator);
}

s64 func_020201b8(s64 numerator, s64 denominator)
{
    if (denominator == 0)
        return 0;
    if (numerator == LLONG_MIN && denominator == -1)
        return LLONG_MIN;
    return numerator / denominator;
}

u64 func_02020368(u64 numerator, u64 denominator)
{
    return denominator ? numerator / denominator : 0;
}

u64 func_02020374(u64 numerator, u64 denominator)
{
    return denominator ? numerator % denominator : numerator;
}

u64 func_020203d0(u64 value, unsigned int shift)
{
    return shift < 64 ? value << shift : 0;
}

u16 *StrCopy16(u16 *dst, const u16 *src)
{
    u16 *start = dst;
    while ((*dst++ = *src++) != 0) {
    }
    return start;
}

u16 *StrNCopy16(u16 *dst, const u16 *src, int count)
{
    u16 *start = dst;
    while (count > 0 && *src != 0) {
        *dst++ = *src++;
        --count;
    }
    while (count > 0) {
        *dst++ = 0;
        --count;
    }
    return start;
}

u32 Wcslen(const u16 *text)
{
    const u16 *end = text;
    while (*end)
        ++end;
    return (u32)(end - text);
}

char *STD_StrCat(char *dst, const char *src)
{
    return strcat(dst, src);
}

char *STD_StrnCat(char *dst, const char *src, int count)
{
    return count > 0 ? strncat(dst, src, (size_t)count) : dst;
}

void STD_WStrCat(u16 *dst, const u16 *src)
{
    StrCopy16(dst + Wcslen(dst), src);
}

void func_02016284(u32 seed)
{
    data_0204c168[0] = seed;
    data_0204c168[1] = 0x5d588b65;
    data_0204c168[2] = 0x269ec3;
}

void Util_QuickSortWithWork(void *base, int count, u32 width,
                            int (*compare)(const void *, const void *), void *work)
{
    (void)work;
    if (count > 1 && width != 0)
        qsort(base, (size_t)count, width, compare);
}

void Word_Clear(NNSSndHandle *handle)
{
    NNS_SndHandleInit(handle);
}

void Word_ClearB(NNSSndStrmHandle *handle)
{
    NNS_SndStrmHandleInit(handle);
}

void Camera_BuildProjectionMtx(fx32 sine, fx32 cosine, fx32 aspect,
                               fx32 near, fx32 far, fx32 scale, MtxFx44 *out)
{
    MTX_PerspectiveW(sine, cosine, aspect, near, far, scale, out);
}

const MtxFx43 *G3d_GetInverseCameraMtx(void)
{
    return NNS_G3dGlbGetInvV();
}

void Gfx_ApplyBaseTransform(void)
{
    NNS_G3dGlbFlushP();
}

void func_01ff9044(MtxFx33 *out, const VecFx32 *axis, fx32 sine, fx32 cosine)
{
    MTX_RotAxis33(out, axis, sine, cosine);
}

void func_01ffcf48(const VecFx32 *a, const VecFx16 *b, VecFx32 *out)
{
    VecFx32 b32 = { b->x, b->y, b->z };
    VEC_CrossProduct(a, &b32, out);
}

void func_01ffcfd0(const VecFx32 *src, VecFx16 *out)
{
    VecFx32 normalized;
    VEC_Normalize(src, &normalized);
    out->x = (fx16)normalized.x;
    out->y = (fx16)normalized.y;
    out->z = (fx16)normalized.z;
}

void Gfd_LoadTex(const void *src, u32 offset, u32 size)
{
    GX_BeginLoadTex();
    GX_LoadTex(src, offset, size);
    GX_EndLoadTex();
}

void Gfd_LoadTexPltt(const void *src, u32 offset, u32 size)
{
    GX_BeginLoadTexPltt();
    GX_LoadTexPltt(src, offset, size);
    GX_EndLoadTexPltt();
}

void DoTransfer2dObjExtPlttMain(const void *src, u32 offset, u32 size)
{
    GX_BeginLoadOBJExtPltt();
    GX_LoadOBJExtPltt(src, offset, size);
    GX_EndLoadOBJExtPltt();
}

void DoTransfer2dBGExtPlttMain(const void *src, u32 offset, u32 size)
{
    GX_BeginLoadBGExtPltt();
    GX_LoadBGExtPltt(src, offset, size);
    GX_EndLoadBGExtPltt();
}

void Gfd_LoadSubObjExtPltt(const void *src, u32 offset, u32 size)
{
    GXS_BeginLoadOBJExtPltt();
    GXS_LoadOBJExtPltt(src, offset, size);
    GXS_EndLoadOBJExtPltt();
}

void Gfd_LoadSubBgExtPltt(const void *src, u32 offset, u32 size)
{
    GXS_BeginLoadBGExtPltt();
    GXS_LoadBGExtPltt(src, offset, size);
    GXS_EndLoadBGExtPltt();
}

void BootInitHookNoOp(void)
{
}

BOOL CTRDGi_IsAgbCartridge(WMBssDesc *desc)
{
    (void)desc;
    return CTRDGi_IsAgbCartridgeAtInit();
}

int IntArray_Get(const int *values, int index)
{
    return values[index];
}

int FSi_WaitForCardThread(void)
{
    CARD_WaitRomAsync();
    return 0;
}

int func_02016264(void **list)
{
    *list = NULL;
    return 0;
}

int func_0201696c(NNSFndAllocator *allocator, void *block)
{
    if (allocator && block)
        NNS_FndFreeToAllocator(allocator, block);
    return 0;
}
