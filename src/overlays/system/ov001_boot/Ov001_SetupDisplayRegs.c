/* Boot display setup: initialises the 3D engine, VRAM banks, graphics mode, backgrounds, blending,
 * viewport and the sub screen. */

#include "nitro/gx/gx.h"
#include "nitro/gx/g3imm.h"
#include "nitro/gx/gx_vramcnt.h"
#include "nnsys/g3d/util.h"



extern void G3X_InitMtxStack(void);





extern void Ov001_SetupSubScreenBanks(void);
extern void DispCnt_ApplyPendingMode(void);

void Ov001_SetupDisplayRegs(void) {
    volatile unsigned int *reg_dispcnt = &reg_GX_DISPCNT;
    volatile unsigned short *reg_bg0cnt = &reg_G2_BG0CNT;
    volatile unsigned short *reg_bg1cnt = &reg_G2_BG1CNT;
    volatile unsigned short *reg_bldcnt = &reg_G2_BLDCNT;
    volatile unsigned short *reg_disp3dcnt = &reg_G3X_DISP3DCNT;
    volatile unsigned int *reg_04001000 = &reg_GXS_DB_DISPCNT;

    NNS_G3dInit();
    G3X_InitMtxStack();
    GX_SetBankForTex(7);
    GX_SetBankForTexPltt(0x60);
    GX_SetBankForBG(0x10);
    GX_SetBankForBGExtPltt(0);
    GX_SetGraphicsMode(1, 0, 1);

    *reg_dispcnt = (*reg_dispcnt & ~0x1f00) | 0x300;
    *reg_dispcnt &= ~0x7000000;
    *reg_dispcnt &= ~0x38000000;

    *reg_bg1cnt = (unsigned short)((*reg_bg1cnt & 0x43) | 0x400);
    *reg_bg0cnt = (unsigned short)((*reg_bg0cnt & ~3) | 1);
    *reg_bg1cnt = (unsigned short)(*reg_bg1cnt & ~3);
    *reg_disp3dcnt = (unsigned short)(*reg_disp3dcnt & ~0x3002);
    *reg_disp3dcnt = (unsigned short)((*reg_disp3dcnt & ~0x3000) | 0x10);
    *reg_bldcnt = 0;
    G3_SwapBuffers(GX_SORTMODE_AUTO, GX_BUFFERMODE_W);
    *reg_disp3dcnt = (unsigned short)(*reg_disp3dcnt & 0xcffb);
    *reg_disp3dcnt = (unsigned short)((*reg_disp3dcnt & ~0x3000) | 8);
    G3_ViewPort(0, 0, 255, 191);

    Ov001_SetupSubScreenBanks();
    DispCnt_ApplyPendingMode();
    *reg_04001000 |= 0x10000;
}
