#include "game/ov002.h"
/* Upload one 0x80-byte tile row to BG3 char VRAM at 0x10c0, picking the row from
 * the far end of the table: index 3 - <current slot>. Ov105_WM_GetLinkLevel is
 * called twice and the first result discarded -- that is the ROM, not a
 * transcription slip. */

#include "nitro/gx/gx_load.h"

extern int Ov105_WM_GetLinkLevel(void);



void Ov002_UploadHudTileRow(void) {
    int offset;

    Ov105_WM_GetLinkLevel();
    offset = (3 - Ov105_WM_GetLinkLevel()) * 0x80 + 0x20;
    GX_LoadBG3Char((void *)(data_ov002_0207fa18.state->pTileData + offset), 0x10c0, 0x80);
}
