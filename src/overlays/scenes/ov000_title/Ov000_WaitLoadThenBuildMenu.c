#ifndef SDK_BUILD_LINUX
#include "game/engine.h"

extern void Ov000_StartNewGameMode(void);
extern void Ov000_ModeSelect_InitObjects(void);
extern void Ov000_SetupLogoTileSurfaces(void);

extern void Ov000_DispatchIndexedCallback(void);
extern char *data_ov000_0205ac28;
#endif

/* Waits for the pending load; once it lands, builds the three menu layers, records the 64-bit
 * timestamp and hands over to the menu tick. */

#include "nitro/os/common/tick.h"

#ifdef SDK_BUILD_LINUX
#include "new_game_context.h"
#include "game/archive.h"
#include "nnsys/g2d/g2d_Load.h"
#include "nnsys/g2d/fmt/g2d_Character_data.h"
#include "nnsys/g2d/load/g2d_NSC_load.h"
#include "nitro/gx/g2.h"
#include "nitro/gx/gx_load.h"
#include "nitro/mi/memory.h"

extern Ov000NewGameHostContext *data_ov000_0205ac28;
extern void *Archive_LoadFile(const char *key, u32 mode);
extern void *Archive_GetMember(void *arc, int type, int index);
extern void Ov000_InitResourceRecord(Ov000MessageArchive *archive, const char *path);
extern void *Ov000_GetVarRecordByIndex(const Ov000MessageArchive *archive, int index);
extern int NNSi_FndFreeFromDefaultHeap(void *allocation);
extern int TileTextRenderer_Init(TileTextRenderer *renderer, int layer, FontResource *font,
                                 const TileTextFrame *frame);
extern void Text_DrawDirectional(TileTextRenderer *renderer, int x, int y, int firstColor,
                                 unsigned flags, const void *record);
extern int Text_UploadTileBuffer(TileTextRenderer *renderer);
extern void Ov000_ShowErrorAndHalt(void);
extern const char gOv000UiNewgameNgmTextPath[];
extern const u16 data_02042958[];
extern const int data_ov000_0205a8d4[10];
extern const int data_ov000_0205a884[10];
extern const int data_ov000_0205a8ac[10];

static BOOL LoadNewGameBackground(const void *archive)
{
    u32 handle = ARCHIVE_HANDLE(archive, 0);
    void *file = Archive_LoadFile((const char *)(uintptr_t)handle, 14);
    if (file == NULL) {
        return FALSE;
    }
    void *chars = Archive_GetMember(file, 1, 0);
    void *colors = Archive_GetMember(file, 0, 0);
    const NNSG2dBinaryBlockHeader *charBlock = chars != NULL
        ? NNS_G2dFindBinaryBlock(chars, NNS_G2D_BINBLK_SIG_CHARACTERDATA) : NULL;
    const NNSG2dBinaryBlockHeader *colorBlock = colors != NULL
        ? NNS_G2dFindBinaryBlock(colors, NNS_G2D_BINBLK_SIG_PALETTEDATA) : NULL;
    if (charBlock != NULL && colorBlock != NULL) {
        const WIN_NNSG2dCharacterData *character = (const void *)(charBlock + 1);
        const WIN_NNSG2dPaletteData *palette = (const void *)(colorBlock + 1);
        GXS_LoadBG1Char((const u8 *)character + character->pRawData, 0, character->szByte);
        GXS_LoadBGPltt((const u8 *)palette + palette->pRawData, 0, palette->szByte);
    }
    void *screenFile = Archive_GetMember(file, 6, 0);
    NNSG2dScreenData *screen;
    MIi_CpuClearFast(0, G2S_GetBG1ScrPtr(), 0x1000);
    if (screenFile != NULL && NNS_G2dGetUnpackedScreenData(screenFile, &screen)) {
        GXS_LoadBG1Scr(screen->rawData, 0, screen->szByte);
    }
    NNSi_FndFreeFromDefaultHeap(file);
    return charBlock != NULL && colorBlock != NULL;
}

static void DrawNewGameRecord(Ov000NewGameHostContext *context, unsigned surface,
                              int record, int x, int y, int color)
{
    const void *text = Ov000_GetVarRecordByIndex(&context->messages, record);
    Text_DrawDirectional(&context->text[surface], x + 1, y + 1, 1, 0, text);
    Text_DrawDirectional(&context->text[surface], x, y, color, 0, text);
}

void Ov000_DrawNewGameText(Ov000NewGameHostContext *context, int mode)
{
    for (unsigned i = 0; i < sizeof(context->text) / sizeof(*context->text); ++i) {
        NNS_G2dCharCanvasClear(&context->text[i].canvas, 0);
    }
    switch (mode) {
    case 2:
        DrawNewGameRecord(context, 0, 0, 0, 0, 2);
        for (int i = 0; i < 3; ++i) {
            DrawNewGameRecord(context, 1, i + 2, 0x20 + (i == context->selection ? 8 : 0),
                              (i * 0x10) + 0xb, 2);
        }
        DrawNewGameRecord(context, 2, context->selection + 5, 0, 0, 2);
        DrawNewGameRecord(context, 2, 8, 0, 0x17, 4);
        break;
    case 3:
        DrawNewGameRecord(context, 0, 1, 0, 0, 2);
        DrawNewGameRecord(context, 1, 9, 0x40, 0xb, 2);
        DrawNewGameRecord(context, 1, context->selection + 2, 0x40, 0x2a, 2);
        DrawNewGameRecord(context, 2, 10, 0, 4, 2);
        DrawNewGameRecord(context, 2, 11, 0x46 + (context->actionAccepted == 1 ? 8 : 0),
                          0x19, 2);
        DrawNewGameRecord(context, 2, 12, 0xaa + (context->actionAccepted == 0 ? 8 : 0),
                          0x19, 2);
        break;
    }
    for (unsigned i = 0; i < sizeof(context->text) / sizeof(*context->text); ++i) {
        Text_UploadTileBuffer(&context->text[i]);
    }
}

static void *TickNewGameMenu(void)
{
    Ov000NewGameHostContext *context = data_ov000_0205ac28;
    switch (context->activeMode) {
    case 0: Ov000_TickFadeOutFromObjTimer(); break;
    case 1: Ov000_TickFadeInFromObjTimer(); break;
    case 2: Ov000_NavigateModeSelect(); break;
    case 3: Ov000_SelectMenuSubMode(); break;
    }
    return NULL;
}

void *Ov000_WaitLoadThenBuildMenu(void)
{
    Ov000NewGameHostContext *context = data_ov000_0205ac28;
    if (!LoadNewGameBackground(context->archive)) {
        return Ov000_ShowErrorAndHalt;
    }

    Ov000_InitResourceRecord(&context->messages, gOv000UiNewgameNgmTextPath);
    if (context->messages.data == NULL) {
        return Ov000_ShowErrorAndHalt;
    }
    NNS_G2dFontInitUTF16(&context->font.font, context->font.data);
    reg_G2S_DB_BG3CNT &= ~0x80;
    MIi_CpuClearFast(0, G2S_GetBG3ScrPtr(), 0x800);
    GXS_LoadBGPltt(data_02042958, 15 * 0x20, 0x20);
    const int *const config[] = {data_ov000_0205a8d4, data_ov000_0205a884, data_ov000_0205a8ac};
    for (unsigned i = 0; i < sizeof(config) / sizeof(*config); ++i) {
        TileTextFrame frame = {
            .x = config[i][1], .y = config[i][0],
            .width = config[i][2], .height = config[i][3],
            .charBase = config[i][4], .palette = config[i][5]
        };
        TileTextRenderer_Init(&context->text[i], 7, &context->font, &frame);
    }
    Ov000_DrawNewGameText(context, 2);
    u64 stamp = OS_GetTick();
    context->actionTickLow = (u32)stamp;
    context->actionTickHigh = (u32)(stamp >> 32);
    context->activeMode = 1;
    context->pendingMode = 2;
    return TickNewGameMenu;
}
#else
void *Ov000_WaitLoadThenBuildMenu(void) {
    void *next = 0;
    if (Obj_IsIdFree(*(int *)(data_ov000_0205ac28 + 0x4000 + 0xb00)) != 0) {
        long long stamp;
        Ov000_StartNewGameMode();
        Ov000_ModeSelect_InitObjects();
        Ov000_SetupLogoTileSurfaces();
        stamp = OS_GetTick();
        next = (void *)&Ov000_DispatchIndexedCallback;
        *(long long *)(data_ov000_0205ac28 + 0x14) = stamp;
    }
    return next;
}
#endif
