/* Ov000_RestoreReentryGraphics -- Scene 1 (boot/logo) re-entry graphics restore, ov000.
 * Called by Ov000_FreshBootGfxSetup on a non-fresh entry (arg != 0). Re-arms the two
 * animation players (ids 1 and 5) from their saved heap slots, then re-streams the
 * region-specific secondary resource (heap[2]) into sub-BG3 character VRAM at 0x9000
 * (load Archive_LoadFile, resolve GetResourceSubBlock_CHAR2, DC_FlushRange, GX_LoadBG0Char, free).
 * No-op tail when heap[2] is absent. */

#include "nitro/gx/gx_load.h"


#ifndef SDK_BUILD_LINUX
#include "game/engine.h"
#endif
#include "game/archive.h"

#ifdef SDK_BUILD_LINUX
#include "logo_linux.h"
#include "nnsys/g2d/g2d_Load.h"

extern void *NNSi_FndGetCurrentRootHeap(void);
extern void *Archive_LoadFile(const char *key, u32 mode);
extern void NNSi_FndFreeFromDefaultHeap(void *handle);

void Ov000_RestoreReentryGraphics(void)
{
    Ov000LogoState *logo = NNSi_FndGetCurrentRootHeap();
    const u32 *scene = (const void *)logo->scene;
    Ov000_QueueLogoTiles(&logo->tiles[7], FALSE);
    Ov000_QueueLogoTiles(&logo->tiles[3], TRUE);
    Ov000_QueueLogoScreens(logo, 7, 3);

    if (scene[2] != 0) {
        u32 handle = ARCHIVE_HANDLE(Archive_DecodeHeader(scene[2]), 2);
        void *file = Archive_LoadFile((const char *)(uintptr_t)handle, 0xe);
        if (file != NULL) {
            const NNSG2dBinaryBlockHeader *block =
                NNS_G2dFindBinaryBlock(file, NNS_G2D_BINBLK_SIG_CHARACTERDATA);
            if (block != NULL) {
                const WIN_NNSG2dCharacterData *data = (const void *)(block + 1);
                GXS_LoadBG1Char((const u8 *)data + data->pRawData, 0x9000, data->szByte);
            }
            NNSi_FndFreeFromDefaultHeap(file);
        }
    }
}
#else
extern void *NNSi_FndGetCurrentRootHeap(void);
extern void  Bg_LoadPaletteForScreen(int, void *, void *, int, int);
extern void *Archive_LoadFile(unsigned int addr, int mode);
extern void  GetResourceSubBlock_CHAR2(void *handle, void **out);

extern void  NNSi_FndFreeFromDefaultHeap(void *handle);

void Ov000_RestoreReentryGraphics(void) {
    int *h = (int *)NNSi_FndGetCurrentRootHeap();
    Bg_LoadPaletteForScreen(1, (void *)h[0x6b], (void *)h[0x69], 0, *(int *)(h[0x6b] + 8));
    Gfx_EnqueueTableCmdAt14(1, (void *)h[0x6a], 0, *(int *)(h[0x6a] + 0x10));
    Gfx_EnqueueTableCmdAtC(1, (void *)h[0x69], 0, *(int *)(h[0x69] + 8));
    Bg_LoadPaletteForScreen(5, (void *)h[0x5f], (void *)h[0x5d], 0, *(int *)(h[0x5f] + 8));
    Gfx_EnqueueTableCmdAt14(5, (void *)h[0x5e], 0, *(int *)(h[0x5e] + 0x10));
    Gfx_EnqueueTableCmdAtC(5, (void *)h[0x5d], 0, *(int *)(h[0x5d] + 8));
    if (h[2] != 0) {
        void *res;
        void *handle = Archive_LoadFile(ARCHIVE_HANDLE(h[2], 2), 0xe);
        GetResourceSubBlock_CHAR2(handle, &res);
        DC_FlushRange(*(void **)((char *)res + 0x14), *(int *)((char *)res + 0x10));
        GXS_LoadBG1Char(*(void **)((char *)res + 0x14), 0x9000, *(int *)((char *)res + 0x10));
        if (handle != 0) {
            NNSi_FndFreeFromDefaultHeap(handle);
        }
    }
}
#endif
