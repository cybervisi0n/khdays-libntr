/* Sets up the battle's 3D rendering: VRAM banks, display control, texture and palette VRAM
 * managers, display swap and clear colour, then loads the shop table. */

#include "nitro/gx/gx_vramcnt.h"
#include "nitro/gx/g3x.h"
#include "nnsys/gfd/VramManager/gfd_FramePlttVramMan.h"
#include "nnsys/gfd/VramManager/gfd_FrameTexVramMan.h"


#include "nitro/types.h"








extern void Ov002_SetDisplaySwap(int top);
extern void Ov002_LoadShopTable(void);

static volatile u16 *const REG_DISP3DCNT = (volatile u16 *)0x04000060;

void Ov022_SetupRenderState(void)
{
    u32 mask;
    NNSGfdFrmTexVramState matrixState;

    GX_SetBankForTex(0xf);
    GX_SetBankForTexPltt(0x60);

    mask = 0xffffcffd;
    *REG_DISP3DCNT = *REG_DISP3DCNT & mask;
    *REG_DISP3DCNT = *REG_DISP3DCNT & 0xcffb;
    *REG_DISP3DCNT = (*REG_DISP3DCNT & ~0x3000) | 8;

    NNS_GfdResetFrmTexVramState();
    NNS_GfdInitFrmTexVramManager(4, 1);

    matrixState.address[0] = 0;
    matrixState.address[1] = 0x20000;
    matrixState.address[2] = 0;
    matrixState.address[3] = 0x20000;
    matrixState.address[4] = 0;
    matrixState.address[5] = 0;
    matrixState.address[6] = 0;
    matrixState.address[7] = 0x20000;
    matrixState.address[8] = 0;
    matrixState.address[9] = 0x20000;
    NNS_GfdSetFrmTexVramState(&matrixState);
    NNS_GfdResetFrmPlttVramState();
    NNS_GfdInitFrmPlttVramManager(0x8000, 1);
    Ov002_SetDisplaySwap(1);
    G3X_SetClearColor(0, 0x1f, 0x7fff, 0x3f, 0);
    Ov002_LoadShopTable();
}
