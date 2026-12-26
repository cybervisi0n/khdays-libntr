/* Ov000_FreshBootGfxSetup -- Scene 1 (boot/logo) fresh-boot graphics setup, ov000.
 * Reached from the scene-1 ctor Ov000_TitleInit on a fresh boot. Brings up the
 * 2D/3D display for the first screen: assigns VRAM banks (tex/OBJ-ext-pltt/BG/subBG/
 * subOBJ), programs both display engines (DISPCNT, BG control regs), loads the logo
 * archive (Archive_LoadFile) and 8 sub-resources into the scene heap, wires up the
 * animation/sequence players (Bg_LoadPaletteForScreen/ae0), copies a 0x200-byte palette, and
 * returns the scene's running state fn. arg selects the entry variant (0=fresh). */

#include "nitro/gx/gx.h"
#include "nitro/gx/gx_vramcnt.h"
#include "nitro/mi/memory.h"
#include "nnsys/gfd/VramManager/gfd_FramePlttVramMan.h"
#include "nnsys/gfd/VramManager/gfd_FrameTexVramMan.h"


#include "nitro/types.h"
#include "game/archive.h"
#ifdef SDK_BUILD_LINUX
#include "logo_linux.h"
#include "nnsys/g2d/load/g2d_NSC_load.h"
#include "nnsys/g2d/g2d_Load.h"
#include "nnsys/gfd/VramTransferMan/gfd_VramTransferManager.h"
#endif

typedef void          *StateFn;

extern void *NNSi_FndGetCurrentRootHeap(void);
extern void  Ov000_PreloadLogoResources(void *heap);
extern void  SetMasterBrightnessMain(int);
extern void  SetMasterBrightnessSub(int);








#ifndef SDK_BUILD_LINUX
extern void  RegisterSeqAndInit(void *, u32, int, int);
extern void  BindAnimTrack(void *, int, void *, int);
#endif
extern void  Projection_LoadDefaults(void *);
#ifndef SDK_BUILD_LINUX
extern u32   Archive_LoadFile(u32 addr, int mode);
#endif
extern void  Res_LoadSpriteSet(void *slot, u32 handle, int, int, int);
extern void  Bg_LoadPaletteForScreen(int, void *, void *, int, int);
extern void  Gfx_EnqueueTableCmdAt14(int, u32, int, u32);
extern void  Ov000_Title_CreateLogoObjects(void);
extern void  SetGameMode(int);
extern void  Touch_StartAutoSampling(void);
extern void  Header_InitWithLimits(void *, void *);
extern void  Ov000_RestoreReentryGraphics(void);
extern int   Anim_GetLengthQ12(void *, int);
extern void  Anim_SetFrameWrapped(void *, int, int);
extern int   SoundStrm_HasPlaybackPos(int);
extern void  StampByteAndInvokeSubStructAt(int, int);
extern void  Ov000_HandoffState(void);
#ifdef SDK_BUILD_LINUX
extern void Ov000_ShowErrorAndHalt(void);
#endif
extern void  Ov000_LogoFadeState(void);
extern void  Ov000_ReentryState(void);
extern signed char data_ov000_0205a9d4[];

#ifdef SDK_BUILD_LINUX
extern void *Archive_LoadFile(const char *name, u32 mode);
extern void *Archive_GetMember(void *file, int section, int index);

static void LoadLogoTiles(Ov000LogoTiles *tiles, void *archive, const signed char *members)
{
    void *screen = Archive_GetMember(archive, 6, members[0]);
    NNSG2dBinaryFileHeader *characters = Archive_GetMember(archive, 1, members[1]);
    NNSG2dBinaryFileHeader *palette = Archive_GetMember(archive, 0, members[2]);

    MI_CpuFill8(tiles, 0, sizeof(*tiles));
    if (screen != NULL) {
        NNS_G2dGetUnpackedScreenData(screen, &tiles->screen);
    }
    if (characters != NULL) {
        const NNSG2dBinaryBlockHeader *block = NNS_G2dFindBinaryBlock(characters, NNS_G2D_BINBLK_SIG_CHARACTERDATA);
        if (block != NULL) {
            const WIN_NNSG2dCharacterData *data = (const void *)(block + 1);
            tiles->characters = (const u8 *)data + data->pRawData;
            tiles->characterSize = data->szByte;
        }
    }
    if (palette != NULL) {
        const NNSG2dBinaryBlockHeader *block = NNS_G2dFindBinaryBlock(palette, NNS_G2D_BINBLK_SIG_PALETTEDATA);
        if (block != NULL) {
            const WIN_NNSG2dPaletteData *data = (const void *)(block + 1);
            tiles->palette = (const u8 *)data + data->pRawData;
            tiles->paletteSize = data->szByte;
            tiles->paletteFormat = data->fmt;
        }
    }
}

void Ov000_QueueLogoTiles(const Ov000LogoTiles *tiles, BOOL sub)
{
    if (tiles->palette != NULL && tiles->screen != NULL) {
        u32 display = sub ? reg_GXS_DB_DISPCNT : reg_GX_DISPCNT;
        BOOL useExtended = tiles->screen->screenFormat == 0 && tiles->screen->colorMode == 1
            ? (display & 0x40000000) != 0
            : tiles->paletteFormat != GX_TEXFMT_PLTT16 && tiles->screen->screenFormat != 1;
        NNS_GFD_DST_TYPE destination = sub ? NNS_GFD_DST_2D_BG_PLTT_SUB : NNS_GFD_DST_2D_BG_PLTT_MAIN;
        if (useExtended) {
            destination = sub ? NNS_GFD_DST_2D_BG_EXTPLTT_SUB : NNS_GFD_DST_2D_BG_EXTPLTT_MAIN;
        }
        u32 offset = useExtended ? 0x2000 : 0;
        NNS_GfdRegisterNewVramTransferTask(destination, offset, (void *)tiles->palette, tiles->paletteSize);
    }
    if (tiles->characters != NULL) {
        NNS_GfdRegisterNewVramTransferTask(sub ? NNS_GFD_DST_2D_BG1_CHAR_SUB : NNS_GFD_DST_2D_BG1_CHAR_MAIN,
                                          0, (void *)tiles->characters, tiles->characterSize);
    }
}

void Ov000_QueueLogoScreens(const void *scene, unsigned mainIndex, unsigned subIndex)
{
    const Ov000LogoState *state = scene;
    const NNSG2dScreenData *main = state->tiles[mainIndex].screen;
    const NNSG2dScreenData *sub = state->tiles[subIndex].screen;
    if (main != NULL) {
        NNS_GfdRegisterNewVramTransferTask(NNS_GFD_DST_2D_BG1_SCR_MAIN, 0, (void *)main->rawData, main->szByte);
    }
    if (sub != NULL) {
        NNS_GfdRegisterNewVramTransferTask(NNS_GFD_DST_2D_BG1_SCR_SUB, 0, (void *)sub->rawData, sub->szByte);
    }
}
#endif

StateFn Ov000_FreshBootGfxSetup(int arg) {
    u32 *h = (u32 *)NNSi_FndGetCurrentRootHeap();
#ifdef SDK_BUILD_LINUX
    const void *logoArchive;
#endif
    Ov000_PreloadLogoResources(h);
#ifdef SDK_BUILD_LINUX
    logoArchive = Archive_DecodeHeader(h[1]);
#endif
    if (arg == 0) {
        SetMasterBrightnessMain(0x10);
        SetMasterBrightnessSub(0x10);
    } else {
        SetMasterBrightnessMain(-0x10);
        SetMasterBrightnessSub(-0x10);
    }
    GX_SetBankForTex(3);
    GX_SetBankForTexPltt(0x60);
    GX_SetBankForBG(0x10);
    GX_SetBankForSubBG(4);
    GX_SetBankForSubOBJ(8);
    NNS_GfdInitFrmTexVramManager(2, 1);
    NNS_GfdInitFrmPlttVramManager(0x8000, 1);
    GX_SetGraphicsMode(1, 0, 1);

    {
        vu16 *bg1 = &reg_G2_BG1CNT;
        *bg1 = (*bg1 & 0x43) | 0x84;
        reg_GX_DISPCNT = (reg_GX_DISPCNT & ~0x1f00) | 0x300;
        reg_G2_BG0CNT = reg_G2_BG0CNT & ~3;
        *bg1 = (*bg1 & ~3) | 1;
    }
    GXS_SetGraphicsMode(0);

    {
        reg_G2S_DB_BG1CNT = (reg_G2S_DB_BG1CNT & 0x43) | 0x4084;
        reg_G2S_DB_BG2CNT = (reg_G2S_DB_BG2CNT & 0x43) | 0x4284;
        reg_G2S_DB_BG3CNT = (reg_G2S_DB_BG3CNT & 0x43) | 0x404;
        reg_GXS_DB_DISPCNT = (reg_GXS_DB_DISPCNT & ~0x1f00) | 0x1200;
        reg_GXS_DB_DISPCNT = (reg_GXS_DB_DISPCNT & 0xffcfffefu) | 0x10;
        reg_G2S_DB_BG1CNT = (reg_G2S_DB_BG1CNT & ~3) | 3;
        reg_G2S_DB_BG2CNT = (reg_G2S_DB_BG2CNT & ~3) | 2;
        reg_G2S_DB_BG3CNT = (reg_G2S_DB_BG3CNT & ~3) | 1;
    }

#ifdef SDK_BUILD_LINUX
    Ov000LogoState *logo = (Ov000LogoState *)h;
    ModelInst *model = &logo->model;
    u32 modelHandle = ARCHIVE_HANDLE(logoArchive, 0);
    if (!RegisterSeqAndInit(model, (const void *)(uintptr_t)modelHandle, 1, 0xe)) {
        return (StateFn)Ov000_ShowErrorAndHalt;
    }
    BindAnimTrack(model, 0, &model->animBlock, 0);
    BindAnimTrack(model, 2, &model->animBlock, 0);
#else
    RegisterSeqAndInit((void *)(h + 3), ARCHIVE_HANDLE(h[1], 0), 1, 0xe);
    BindAnimTrack((void *)(h + 3), 0, (void *)(h + 0x3b), 0);
    BindAnimTrack((void *)(h + 3), 2, (void *)(h + 0x3b), 0);
#endif
    Projection_LoadDefaults((void *)(h + 0x45));
#ifdef SDK_BUILD_LINUX
    u32 tilesHandle = ARCHIVE_HANDLE(logoArchive, 1);
    logo->tilesArchive = Archive_LoadFile((const char *)(uintptr_t)tilesHandle, 0xe);
    if (logo->tilesArchive == NULL) {
        return (StateFn)Ov000_ShowErrorAndHalt;
    }
    for (int i = 0; i < 8; ++i) {
        LoadLogoTiles(&logo->tiles[i], logo->tilesArchive, data_ov000_0205a9d4 + i * 3);
    }
    Ov000_QueueLogoTiles(&logo->tiles[4], FALSE);
    Ov000_QueueLogoTiles(&logo->tiles[0], TRUE);
    if (logo->tiles[7].palette != NULL && logo->tiles[7].paletteSize >= 0x200) {
        MIi_CpuCopy32(logo->tiles[7].palette, h + 0x131b, 0x200);
    }
#else
    h[0x53] = Archive_LoadFile(ARCHIVE_HANDLE(h[1], 1), 0xe);

    {
        int i = 0;
        signed char *tbl = data_ov000_0205a9d4;
        u32 *slot = h + 0x54;
        do {
            Res_LoadSpriteSet(slot, h[0x53], tbl[0], tbl[1], tbl[2]);
            i++;
            tbl += 3;
            slot += 3;
        } while (i < 8);
    }

    Bg_LoadPaletteForScreen(1, (void *)h[0x62], (void *)h[0x60], 0, *(int *)(h[0x62] + 8));
    Gfx_EnqueueTableCmdAt14(1, h[0x61], 0, *(u32 *)(h[0x61] + 0x10));
    Bg_LoadPaletteForScreen(5, (void *)h[0x56], (void *)h[0x54], 0, *(int *)(h[0x56] + 8));
    Gfx_EnqueueTableCmdAt14(5, h[0x55], 0, *(u32 *)(h[0x55] + 0x10));

    MIi_CpuCopy32(*(void **)(h[0x6b] + 0xc), h + 0x131b, 0x200);
#endif

    if (arg != 1) {
        *((u8 *)h + 0x4c2e) = 0;
        *((u8 *)h + 0x4c2f) = 0;
    }
    if (arg == 2) {
        *((u8 *)h + 0x4c2d) = 0;
    }
    h[0x1316] = (arg != 0);

#ifdef SDK_BUILD_LINUX
    const void *cellContainer = h[2] != 0 ? Archive_DecodeHeader(h[2]) : logoArchive;
    if (!Ov000_LoadMenuCells(logo, ARCHIVE_HANDLE(cellContainer, h[2] != 0 ? 1 : 2))) {
        return (StateFn)Ov000_ShowErrorAndHalt;
    }
#else
    Ov000_Title_CreateLogoObjects();
#endif
    SetGameMode(0);
    Touch_StartAutoSampling();
    h[0x130f] = 0;
    Header_InitWithLimits(h + 0x12fa, 0);

    if (arg != 0) {
        int n;
        Ov000_RestoreReentryGraphics();
        n = Anim_GetLengthQ12((void *)(h + 3), 0);
        Anim_SetFrameWrapped((void *)(h + 3), 0, n - 1);
        n = Anim_GetLengthQ12((void *)(h + 3), 2);
        Anim_SetFrameWrapped((void *)(h + 3), 2, n - 1);
        reg_GX_DISPCNT = (reg_GX_DISPCNT & ~0x1f00) | 0x300;
        if (SoundStrm_HasPlaybackPos(0) == 0) {
            StampByteAndInvokeSubStructAt(0, 0);
        }
    }

    if (h[0x1311] != 0) {
        h[0] = 0x38;
        return (StateFn)Ov000_HandoffState;
    }
    h[0] = 0;
    return (arg == 0) ? (StateFn)Ov000_LogoFadeState : (StateFn)Ov000_ReentryState;
}
