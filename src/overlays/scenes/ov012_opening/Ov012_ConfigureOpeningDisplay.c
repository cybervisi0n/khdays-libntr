/* Configures the opening scene display: darkens both engines, resets GX state, runs the selected
 * ov024 display teardown, assigns main BG VRAM, and sets BG0/BG1/BG2 control and LCD power routing.
 */

#include "nitro/gx/gx.h"
#include "nitro/gx/gx_vramcnt.h"


#include "game/engine.h"

extern void Ov024_RunDisplayTeardownSteps(int doMain, int doSub);




void Ov012_ConfigureOpeningDisplay(void) {
    SetMasterBrightnessMain(-0x10);
    SetMasterBrightnessSub(-0x10);
    Gfx_Reset2DEngines();
    Ov024_RunDisplayTeardownSteps(0, 1);
    GX_SetGraphicsMode(1, 0, 0);
    GX_SetBankForBG(3);
    GX_SetBankForBGExtPltt(0);
    {
        volatile unsigned short *bg = (volatile unsigned short *)0x04000008;

        bg[0] = bg[0] & 0x43 | 0x84;
        bg[1] = bg[1] & 0x43 | 0x290;
        bg[2] = bg[2] & 0x43 | 0x4a0;
        *(volatile unsigned int *)0x04000000 &= ~0x1f00;
        bg[0] = bg[0] & ~3 | 2;
        bg[1] = bg[1] & ~3 | 1;
        bg[2] = bg[2] & ~3;
        *(volatile unsigned short *)0x04000304 &= ~0x8000;
    }
}
