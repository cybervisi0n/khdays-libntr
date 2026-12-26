#include <nitro.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "game/object_system.h"
#include "stubs.h"
#ifdef SDK_BUILD_LINUX
#include "game/archive.h"
#include "game/file_loader.h"
#include "game/resource_cache.h"

extern void *Archive_LoadFile(const char *key, u32 mode);
extern GameHeap *Heap_GetCurrent(void);
#endif
#include "nnsys/gfd/VramTransferMan/gfd_VramTransferManager.h"
#include "nnsys/g2d/g2d_CharCanvas.h"

void *NNS_FndAllocFromDefaultExpHeapEx(unsigned int size, int alignment)
{
#ifdef SDK_BUILD_LINUX
    return ExpHeap_AllocOrDefault(size, alignment, NULL);
#else
    (void)size; (void)alignment;
    return 0;
#endif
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

#ifdef SDK_BUILD_LINUX
ResourceSlot *SND_RegisterSeq(const void *path, int mode)
{
    BOOL isHandle = Archive_IsHandle(path);
    ResourceSlot *slot = ResCache_FindSlot(path);

    if (slot == NULL || (!isHandle && strlen(path) >= sizeof(slot->key.name))) {
        gFileLoader.heap = NULL;
        return NULL;
    }
    if (slot->references != 0) {
        ++slot->references;
        gFileLoader.heap = NULL;
        return slot;
    }

    GameHeap *heap = gFileLoader.heap != NULL ? gFileLoader.heap : Heap_GetCurrent();
    void *data = Archive_LoadFile(path, mode);
    gFileLoader.heap = NULL;
    if (data == NULL) {
        return NULL;
    }

    slot->references = 1;
    slot->users = 0;
    slot->textureUsers = 0;
    slot->mode = mode;
    slot->heap = heap;
    slot->data = data;
    slot->keyIsHandle = isHandle;
    if (isHandle) {
        slot->key.handle = (u32)(uintptr_t)path;
    } else {
        strcpy(slot->key.name, path);
    }
    return slot;
}
#else
int SND_RegisterSeq(const void *path, int arg)
{
    (void)path; (void)arg;
    return 0;
}
#endif

void GX_SendFifoWords(unsigned int command, const void *src, unsigned int words)
{
#ifdef SDK_BUILD_LINUX
    u32 list[1 + G3OP_SHININESS_NPARAMS];

    if (words > G3OP_SHININESS_NPARAMS) {
        OS_Terminate();
        return;
    }
    list[0] = command;
    if (words != 0) {
        memcpy(list + 1, src, words * sizeof(*list));
    }
    MI_SendGXCommand(3, list, (words + 1) * sizeof(*list));
#else
    (void)command; (void)src; (void)words;
#endif
}

fx32 VEC_NormalizeRet(const VecFx32 *src, VecFx32 *dst)
{
    fx32 mag = VEC_Mag(src);

    VEC_Normalize(src, dst);
    return mag;
}

void StoreGlobalPairAt118(u32 icache, u32 dcache)
{
    CARD_SetCacheFlushThreshold(icache, dcache);
}

void GfxQueue_Configure(NNSGfdVramTransferTask *queue, u32 capacity)
{
    NNS_GfdInitVramTransferManager(queue, capacity);
}

void FrameStep_UpdateTaskQueue(void)
{
    NNS_GfdDoVramTransfer();
}

/* Unported entry points. Stop at the missing operation when continuing would
 * consume invalid game data or leave a subsystem in an inconsistent state. */
struct MobiClipAudioTrack;
struct MobiClipBlitRequest;
struct MobiClipDeblockRequest;

#ifdef SDK_BUILD_ARM
static void missing_game_function(const char *name)
{
    OS_Panic("khdays: %s is not implemented\n", name);
}
#else
static _Noreturn void missing_game_function(const char *name)
{
    fprintf(stderr, "khdays: %s is not implemented\n", name);
    abort();
}
#endif

#define UNPORTED(result, name, args) \
    result name args { missing_game_function(#name); }

#ifdef SDK_BUILD_LINUX
void DispCnt_ApplyPendingMode(void)
{
    GX_DispOn();
}
#else
UNPORTED(void, DispCnt_ApplyPendingMode, (void))
#endif
#ifdef SDK_BUILD_LINUX
int GFXi_EnqueueCommand(int type, u32 offset, const void *src, u32 size)
{
    if ((unsigned int)type >= NNS_GFD_DST_MAX) {
        return FALSE;
    }
    return NNS_GfdRegisterNewVramTransferTask((NNS_GFD_DST_TYPE)type, offset, (void *)src, size);
}

void GXi_FlushCommandList(void)
{
    /* Linux submits geometry command lists to libntr as they are issued. */
}
#else
UNPORTED(int, GFXi_EnqueueCommand, (int type, u32 offset, const void *src, u32 size))
UNPORTED(void, GXi_FlushCommandList, (void))
#endif
UNPORTED(void, GFXi_SaveStateTo, (void *state))
UNPORTED(void, MaterialColorScale_SetRgb555, (u32 value))
UNPORTED(void, NNSi_FndDestroyDoubleList, (void *list))
#ifdef SDK_BUILD_LINUX
void *NNSi_FndGetCurrentRootHeap(void)
{
    return Obj_GetCurrent()->aux;
}
#else
UNPORTED(void *, NNSi_FndGetCurrentRootHeap, (void))
#endif
UNPORTED(void, NNSi_G3dSendTexMtxMode0, (void))
UNPORTED(void, NNSi_G3dSendTexMtxMode2, (void))
UNPORTED(u32, NTRi_GetRegionTableSize, (u8 *node, void *region))
UNPORTED(void, Node_SeedTransform, (void))
UNPORTED(int, OSi_FreeStackAlloc, (void *block))
UNPORTED(int, Ov024_MobiClip_AudioTransformDecode, (struct MobiClipAudioTrack *track))
UNPORTED(void, Ov024_MobiClip_BlitRows, (struct MobiClipBlitRequest *request))
UNPORTED(int, Ov105_WmInitCore, (void *buffer, int dma, u32 size))
UNPORTED(void, Pltt_Upload, (void *desc, int address, int slot, int *out))
UNPORTED(void, SNDi_BroadcastChannelOp, (int op))
UNPORTED(int, SNDi_ProcessEntry, (int index))
UNPORTED(void, SNDi_ProcessEntryAlt, (int voice))
UNPORTED(void, Text_AlignAnchor, (int *ctx, int x, int y, int width, u32 flags, int height, int dir))
UNPORTED(int, Text_DrawGlyph, (void *canvas, int word, int x, int y, int flags, u16 glyph))
#ifdef SDK_BUILD_LINUX
void Tilemap_FillRect(u16 *dst, int width, int height, int x, int y, int stride, int tile, int palette)
{
    NNS_G2dMapScrToCharText(dst, width, height, x, y, (NNSG2dTextBGWidth)stride, tile, palette);
}
#else
UNPORTED(void, Tilemap_FillRect, (u16 *dst, int width, int height, int x, int y, int stride, int tile, int palette))
#endif
UNPORTED(void, UploadNodeMatricesByFlags, (void))
UNPORTED(void, func_01ffa218, (void))
UNPORTED(void, func_01ffa2dc, (void))
UNPORTED(void, func_01ffa7fc, (VecFx32 *first, VecFx32 *second))
UNPORTED(BOOL, func_01ffae5c, (MtxFx33 *rot, const void *rot3, const void *rot5, u32 info))
UNPORTED(int, func_02004484, (void *state, void *src, int len))
UNPORTED(u32, func_020111c0, (int size, int a, int b))
UNPORTED(void, func_020116e4, (int member, int *out))
UNPORTED(void, func_02013408, (int bg, const void *screen, const void *characters,
                              const void *palette, const void *position,
                              const void *compression, int screenBase, int characterBase))
UNPORTED(void, func_02013484, (void *dst, void *src, int srcX, int srcY, int dstX, int dstY,
                              u32 dstWidth, u32 dstHeight, int width, int height))
UNPORTED(void, func_020145c0, (void *canvas, int x, int y, int width, const u16 *str,
                              void (*glyphCallback)(void), const void *size, void (*step)(void)))
UNPORTED(int, func_0201653c, (const VecFx32 *world, int *screenX, int *screenY))
UNPORTED(void, func_020166c4, (int a, int b, int *out, int *work))
#ifndef SDK_BUILD_ARM
UNPORTED(int, func_ov024_02087318_unk, (struct MobiClipAudioTrack *track))
UNPORTED(void, func_ov024_02092e60_unk, (struct MobiClipDeblockRequest *request))
#endif

#undef UNPORTED

/* NitroSystem's default VRAM callbacks report failure until a manager is installed. */
u32 Gfd_DefaultAllocTexVram(u32 size, BOOL compressed, u32 options)
{
    (void)size;
    (void)compressed;
    (void)options;
    return 0;
}

u32 Gfd_DefaultAllocPlttVram(u32 size, BOOL smallPalette, u32 options)
{
    (void)size;
    (void)smallPalette;
    (void)options;
    return 0;
}

int Gfd_DefaultFreeTexVram(u32 key)
{
    (void)key;
    return -1;
}

int Gfd_DefaultFreePlttVram(u32 key)
{
    (void)key;
    return -1;
}
