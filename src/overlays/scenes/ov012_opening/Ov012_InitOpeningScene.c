#ifdef SDK_BUILD_LINUX
/* The opening script op/scr.z plays mv/802.mods on the lower screen.
 * libntr does not implement the DS video decoder. Feed decoded pixels to
 * the direct-colour background and keep input on the normal frame loop. */
#include <stdio.h>
#include "nitro.h"
#include "game/object_system.h"

#include "opening_linux.h"

extern void Gfx_Reset2DEngines(void);
extern void SetMasterBrightnessSub(int level);
extern void SetMasterBrightnessMain(int level);
extern void MsgQueue_SetMoviePlaying(int playing);
extern void Session_SetMoviePlaying(int playing);
extern int Ov012_SetHeapFlag8CheckFlag10(void);
extern u16 gPadPressed;
extern unsigned VBlank_GetCount(void);

static void StopOpening(Opening *scene)
{
    if (scene->video) {
        pclose(scene->video);
        scene->video = NULL;
    }
    MsgQueue_SetMoviePlaying(0);
    Session_SetMoviePlaying(0);
    SetMasterBrightnessMain(-16);
    SetMasterBrightnessSub(-16);
}

static int Clamp5(int sample)
{
    return sample < 0 ? 0 : sample > 255 ? 31 : sample >> 3;
}

static int RunOpening(void)
{
    Opening *scene = data_ov012_0205cb20;
    if (scene->flags & 8) return 0;
    if (scene->video && !(gPadPressed & PAD_BUTTON_START)) {
        unsigned now = VBlank_GetCount();
        if ((int)(now - scene->nextFrame) < 0) return 0;
        if (fread(scene->planes, sizeof(scene->planes), 1, scene->video) == 1) {
            /* FFmpeg exposes MobiClip's Y/Cg/Co planes as planar 4:2:0.
             * Apply the DS blitter's checkerboard bias before RGB555 packing. */
            for (int y = 0; y < 160; ++y) {
                for (int x = 0; x < 256; ++x) {
                    int uv = (y / 2) * 128 + x / 2;
                    int luma = scene->planes[y * 256 + x] - ((x + y) & 1) * 4;
                    int cg = scene->planes[256 * 160 + uv] - 128;
                    int co = scene->planes[256 * 160 + 128 * 80 + uv] - 128;
                    scene->pixels[y][x] = 0x8000 | GX_RGB(Clamp5(luma + co - cg),
                        Clamp5(luma + cg), Clamp5(luma - co - cg));
                }
            }
            GX_LoadBG2Scr(scene->pixels, 16 * 256 * 2, sizeof(scene->pixels));
            scene->nextFrame = now + 4;
            return 0;
        }
    }
    StopOpening(scene);
    return Ov012_SetHeapFlag8CheckFlag10();
}

void *Ov012_InitOpeningScene(int alternateMode)
{
    Opening *scene = Obj_GetCurrent()->aux;
    data_ov012_0205cb20 = scene;
    scene->flags = alternateMode ? 0 : 0x10;
    Gfx_Reset2DEngines();
    GX_SetBankForBG(GX_VRAM_BG_128_A);
    GX_SetGraphicsMode(GX_DISPMODE_GRAPHICS, GX_BGMODE_5, GX_BG0_AS_2D);
    G2_SetBG2ControlDCBmp(GX_BG_SCRSIZE_DCBMP_256x256, 0, 0);
    GX_SetVisiblePlane(GX_PLANEMASK_BG2);
    GX_SetDispSelect(GX_DISP_SELECT_SUB_MAIN);
    SetMasterBrightnessMain(0);
    SetMasterBrightnessSub(0);
    MsgQueue_SetMoviePlaying(1);
    Session_SetMoviePlaying(1);
    scene->nextFrame = VBlank_GetCount();
    scene->video = popen("ffmpeg -nostdin -loglevel fatal -threads 1 -i mv/802.mods "
                         "-an -pix_fmt yuv420p -f rawvideo pipe:1", "r");
    return RunOpening;
}

void Ov012_CloseOpening(void)
{
    StopOpening(data_ov012_0205cb20);
    data_ov012_0205cb20 = NULL;
    GX_SetDispSelect(GX_DISP_SELECT_MAIN_SUB);
}
#else
/* Initializes the opening scene, clears its script workspace, loads the NFTR font and opening
 * archives, builds 41 sprite resource sets, starts op/scr.z and returns the opening-scene update
 * callback. */

#include "nitro/gx/gx_load.h"
#include "nitro/mi/memory.h"


#include "nitro/types.h"
#include "game/archive.h"

typedef struct SpriteResSet {
    int words[3];
} SpriteResSet;

extern int data_ov012_0205cb20;
extern char gOv012TextFontEu10AllPath[];
extern int data_ov012_0205c2d0;
extern char gOv012OpOpPath[];
extern int data_ov012_0205caf4;
extern char gOv012OpScrPath[];
#define FS_OVERLAY_ID_ov024 24u

extern void *NNSi_FndGetCurrentRootHeap(void);
extern void LoadOverlaySync(int processor, int overlayId);
extern void Ov012_ConfigureOpeningDisplay(void);
extern void Font_LoadUTF16(void *dst, const void *path);

extern void *Msg_OpenContainerAndReadHeader(const void *path, int heapId);
extern void *Archive_LoadFile(u32 archiveEntry, int heapId);
extern u32 GetLanguage(void);
extern void ZeroHalfThenFree(void *header);
extern void Res_LoadSpriteSet(SpriteResSet *set, void *archive, int character,
                         int screen, int palette);
extern void StoreGlobalArrayEntry(int slot, const void *table);
extern void Stream_DecodeIntoStagingBuffer(void *dst, const void *path, void *unused,
                         void *workspace);
extern void Ov012_RunOpeningScene(void);

void *Ov012_InitOpeningScene(int alternateMode) {
    char *root;
    void *header;
    u32 archiveEntry;
    int paletteIndex;
    int resourceIndex;
    int screenIndex;
    u32 rawKeys;
    u16 keys;
    char *workspace;
    SpriteResSet *nextSet;

    root = (char *)NNSi_FndGetCurrentRootHeap();
    LoadOverlaySync(0, FS_OVERLAY_ID_ov024);
    Ov012_ConfigureOpeningDisplay();
    data_ov012_0205cb20 = (int)root;
    *(u16 *)(root + 0) = 0;
    *(u16 *)(root + 2) = 0;
    if (alternateMode == 0) {
        *(u16 *)(root + 2) |= 0x10;
    }
    *(int *)(root + 0x8be8) = -1;
    *(int *)(root + 0x8bd8) = *(int *)(root + 0x8bdc) = 0;
    workspace = root + 0x198;
    *(u8 *)(root + 0x8be0) = 0;
    *(u8 *)(root + 0x8bf0) = 0;
    MI_CpuFill8(workspace + 0x8400, 0, 0x5a4);
    Font_LoadUTF16(root + 0x8b40, gOv012TextFontEu10AllPath);
    GX_LoadBGPltt(&data_ov012_0205c2d0, 0x1a0, 0x20);
    GXS_LoadBGPltt(&data_ov012_0205c2d0, 0x1a0, 0x20);
    *(void **)(root + 0x85a4) = root + 0x8b4c;
    header = Msg_OpenContainerAndReadHeader(gOv012OpOpPath, 0xe);
    archiveEntry = ARCHIVE_HANDLE(header, 0);
    *(void **)(root + 0x8bf8) = Archive_LoadFile(archiveEntry, 0xe);
    *(void **)(root + 0x8bfc) =
        Archive_LoadFile(archiveEntry | (GetLanguage() & 0x1ff), 0xe);
    ZeroHalfThenFree(header);

    resourceIndex = 0;
    paletteIndex = 0;
    screenIndex = 0;
    do {
        Res_LoadSpriteSet((SpriteResSet *)(root + 0x8c00 + resourceIndex * 12),
                      *(void **)(root + 0x8bf8), screenIndex, screenIndex,
                      paletteIndex);
        nextSet = (SpriteResSet *)(root + 0x8c00 + (resourceIndex + 1) * 12);
        resourceIndex += 2;
        Res_LoadSpriteSet(nextSet,
                      *(void **)(root + 0x8bf8), screenIndex + 1,
                      screenIndex + 1, -1);
        if (paletteIndex < 13) {
            nextSet = (SpriteResSet *)(root + 0x8c00 + resourceIndex * 12);
            resourceIndex++;
            Res_LoadSpriteSet(nextSet,
                          *(void **)(root + 0x8bfc), paletteIndex,
                          paletteIndex, -1);
        }
        paletteIndex++;
        screenIndex += 2;
    } while (paletteIndex < 14);

    StoreGlobalArrayEntry(3, &data_ov012_0205caf4);
    Stream_DecodeIntoStagingBuffer(root + 4, gOv012OpScrPath, 0, root + 0x8598);
    *(u16 *)(root + 2) |= 1;
    *(u8 *)(root + 0x8be1) = 0;
    rawKeys = *(volatile u16 *)0x04000130 | *(volatile u16 *)0x027fffa8;
    keys = (rawKeys ^ 0x2fff) & 0x2fff;
    *(int *)(root + 0x8bec) = keys & 8;
    return (void *)Ov012_RunOpeningScene;
}
#endif
