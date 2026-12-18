/* Samples the pad once per frame: keeps the previous state, reads the buttons (REG_KEYINPUT plus
 * the ARM7-shared X/Y/debug bits, active-low, masked to 0x2fff) unless the lid is closed, derives
 * the newly pressed set and stamps the change time (vblank count) of every button that changed.
 * Always returns 1. */

#include "nitro/types.h"

u16 gPadPrevious;
extern u16 gPadHeld;
extern u16 gPadPressed;
extern unsigned int gPadPressTimes[];
extern unsigned int VBlank_GetCount(void);   /* GetVBlankCount */

int Pad_Sample(void)
{
    u16 bit = 1;
    u16 prev;
    u16 cont;
    unsigned int now;
    int i;

    gPadPrevious = gPadHeld;
    if ((*(volatile u16 *)0x027fffa8 & 0x8000) >> 15) {
        cont = 0;
    } else {
        cont = ((*(volatile u16 *)0x04000130 | *(volatile u16 *)0x027fffa8) ^ 0x2fff) & 0x2fff;
    }
    gPadHeld = cont;
    prev = gPadPrevious;
    cont = (u16)gPadHeld;     /* the cast gives the reloaded state its own value, allocated after prev */
    gPadPressed = ~prev & cont;
    now = VBlank_GetCount();
    for (i = 0; i < 12; i++) {
        if ((u16)(prev ^ cont) & bit) {
            gPadPressTimes[i] = now;
        }
        bit = bit << 1;
    }
    return 1;
}
