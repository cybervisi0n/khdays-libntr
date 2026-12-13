/* Re-enables the BG layers of both engines, resets the brightness, restores the graphics mode and
 * VBlank callback and refreshes the scene. */

#include "nitro/types.h"
#include "nitro/gx/gx.h"
#include "game/engine.h"

extern char *data_0204be08;
extern char gPauseRefreshName[16];

extern void Ov002_UpdatePanelBlend(void);
extern int Ov106_GetBrightness(void);

/* GBATEK: DISPCNT, main engine. */
#define REG_DISPCNT (*(volatile u32 *)0x04000000)

void Gfx_RestoreAfterPause(void)
{
    char *heap = (&data_0204be08)[1];

    if ((LoadGlobalU16At0() & 8) != 0) {
        REG_DISPCNT = (REG_DISPCNT & 0xffffe0ff) | 0x100;
    } else {
        REG_DISPCNT = (REG_DISPCNT & 0xffffe0ff) | 0x1f00;
    }

    G2x_SetBlendBrightness_(0x04000050, 1, 0);

    {
        volatile u32 *subDispCnt = (volatile u32 *)0x04001000;
        u32 attr = (*subDispCnt & 0x1f00) >> 8;
        G2x_SetBlendBrightness_(0x04001050, attr, 0);
    }

    if (*(int *)(heap + 0xe4) != 0) {
        GX_SetGraphicsMode(0xe, 4, 1);
    }

    VBlank_UnregisterCallback(1, gPauseRefreshName);
    Ov002_UpdatePanelBlend();

    if (LoadGlobalU16At0() == 0x2a) {
        G2x_SetBlendBrightness_(0x04000050, 1, Ov106_GetBrightness());
    }
}
