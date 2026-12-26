/* Ov000_ReentryState -- Scene 1 (boot/logo) re-entry scene state, ov000.
 * The initial state fn the ctor returns on a non-fresh entry (arg != 0). Does the
 * one-time sub-screen bring-up: clears BG1/BG2 char, sets the sub graphics mode and
 * BG control regs, re-arms animation player 5, programs the sub blend-alpha, sets BG
 * priorities, runs the object/text init (Ov000_RefreshMenuLayout / Ov000_RegisterLogoObjects)
 * and the scroll-bounds setup (Camera_CommitMatricesEx), then hands off to Ov000_TickBootFadeIn. */

#include "nitro/mi/memory.h"


#include "nitro/types.h"
#include "game/engine.h"
#include "nitro/gx/gx.h"
#include "nitro/gx/g2.h"

typedef void          *StateFn;

extern void *NNSi_FndGetCurrentRootHeap(void);
extern void *G2S_GetBG1CharPtr(void);
extern void *G2S_GetBG2CharPtr(void);
extern void  Bg_LoadPaletteForScreen(int, void *, void *, int, int);
extern void  Ov000_RefreshMenuLayout(void);
extern void  Ov000_RegisterLogoObjects(void);
extern void  Camera_CommitMatricesEx(void *, int, int, int, int);
extern void  Scene_DrawNode(void *);
extern void  Ov000_TickBootFadeIn(void);
#ifdef SDK_BUILD_LINUX
extern void Ov000_DrawTitleModel(void *scene);
extern void Ov000_RestoreReentryGraphics(void);
#endif

StateFn Ov000_ReentryState(void) {
    int *h = (int *)NNSi_FndGetCurrentRootHeap();
    MIi_CpuClearFast(0, G2S_GetBG1CharPtr(), 0x20);
    MIi_CpuClearFast(0, G2S_GetBG2CharPtr(), 0x20);
    GXS_SetGraphicsMode(0);

#ifdef SDK_BUILD_LINUX
    reg_G2S_DB_BG1CNT = (reg_G2S_DB_BG1CNT & 0x40) | 0x4087;
    reg_G2S_DB_BG2CNT = (reg_G2S_DB_BG2CNT & 0x40) | 0x4286;
    reg_G2S_DB_BG3CNT = (reg_G2S_DB_BG3CNT & 0x40) | 0x405;
    reg_GXS_DB_DISPCNT = (reg_GXS_DB_DISPCNT & ~0x1f00) | 0x1200;
    G2S_SetBlendAlpha(0x10, 0x22, 0x10, 0);
    Ov000_RestoreReentryGraphics();
    h[0] = 0;
#else
    {
        vu16 *sub = (vu16 *)0x0400100a;
        vu32 *subd = (vu32 *)0x04001000;
        sub[0] = (sub[0] & 0x43) | 0x4084;
        sub[1] = (sub[1] & 0x43) | 0x4284;
        sub[2] = (sub[2] & 0x43) | 0x404;
        *subd = (*subd & ~0x1f00) | 0x1200;
    }

    Bg_LoadPaletteForScreen(5, (void *)h[0x5f], (void *)h[0x5d], 0, *(int *)(h[0x5f] + 8));
    Gfx_EnqueueTableCmdAt14(5, (void *)h[0x5e], 0, *(int *)(h[0x5e] + 0x10));
    Gfx_EnqueueTableCmdAtC(5, (void *)h[0x5d], 0, *(int *)(h[0x5d] + 8));

    G2x_SetBlendAlpha_(0x04001050, 0x10, 0x22, 0x10, 0);

    {
        vu16 *sub = (vu16 *)0x0400100a;
        sub[0] = (sub[0] & ~3) | 3;
        sub[1] = (sub[1] & ~3) | 2;
        sub[2] = (sub[2] & ~3) | 1;
    }
#endif

    Ov000_RefreshMenuLayout();
    Ov000_RegisterLogoObjects();
#ifdef SDK_BUILD_LINUX
    Ov000_DrawTitleModel(h);
#else
    Camera_CommitMatricesEx((void *)(h + 0x45), 0x3b33, -0x3b33, -0x4d9a, 0x4d9a);
    Scene_DrawNode((void *)(h + 3));
#endif
    return (StateFn)Ov000_TickBootFadeIn;
}
