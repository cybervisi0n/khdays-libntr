/* Ov005_SetVramBankPlan -- ov005 VRAM bank plan: TEX to bank 2, OBJ ext-palette to 0x60, main BG to
 * 1, main OBJ to 0x10, sub BG to 4, sub OBJ to 8. */

#include "nitro/gx/gx_vramcnt.h"








void Ov005_SetVramBankPlan(void) {
    GX_SetBankForTex(2);
    GX_SetBankForTexPltt(0x60);
    GX_SetBankForBG(1);
    GX_SetBankForOBJ(0x10);
    GX_SetBankForSubBG(4);
    GX_SetBankForSubOBJ(8);
}
