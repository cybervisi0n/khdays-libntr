#ifndef OV000_NEW_GAME_CONTEXT_H
#define OV000_NEW_GAME_CONTEXT_H

#include "nitro/types.h"
#include "game/tile_text.h"
#include "message_archive.h"

typedef struct unk_struct_ov000_new_game_context {
    u8 pad_0000[0x14];
    u32 actionTickLow;
    u32 actionTickHigh;
    u16 inputMask;
    u16 pad_001e;
    int selection;
    int actionAccepted;
    u8 pad_0028[0x4b9c];
    int activeMode;
    int pendingMode;
    FontResource font;
    Ov000MessageArchive messages;
    TileTextRenderer text[3];
    void *archive;
} Ov000NewGameHostContext;

void Ov000_DrawNewGameText(Ov000NewGameHostContext *context, int mode);
void Ov000_TickFadeOutFromObjTimer(void);
void Ov000_TickFadeInFromObjTimer(void);
void Ov000_NavigateModeSelect(void);
void Ov000_SelectMenuSubMode(void);

#endif
