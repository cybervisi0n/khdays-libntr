/* Ov000_MenuFadeInState -- fade the ov000 menu back in after a re-entry.
 *
 * The state Ov000_HandoffState hands control to on a non-fresh entry into scene 1, i.e.
 * every time the player comes back to the menu from somewhere else.  Both screens start
 * blacked out and this state walks them back up over roughly a second and a half:
 *
 *   - first tick only (layoutReady): run the one-shot setup, main master brightness to 0
 *     and sub to full, DISPCNT display mode 1, seed both animation tracks from the frame
 *     counter, main blend brightness at full, then Ov000_ReleaseLogoResources;
 *   - if Ov000_IsConfirmPressed reports the fade should be skipped, jump straight to the end
 *     state: snap the counter to 0x79 and both tracks to their last frame, clear every
 *     blend, refresh the menu and go to Ov000_TickMenuLoop;
 *   - otherwise ramp.  Below frame 0x3c nothing is shown yet; from 0x3c the main blend
 *     brightness drops one step every two frames until it reaches 0, and the sub screen
 *     master brightness follows the same slope between 0x3c and 0x5c while the two layers
 *     cross-fade.  When the node animation reports done (bit 0 of BuildSlotMask) the entry
 *     tick is stamped and the next state is Ov000_TickMenuLoop; otherwise tick the counter.
 *
 * CODEGEN NOTE -- `level` has to be computed BEFORE the DISPCNT write.  The write goes
 * through a pointer, so mwcc has to assume it can alias ctx->counter and reloads it; with
 * the read first, the value the `>= 0x3c` test already loaded is reused, which is the
 * ROM's one-instruction-shorter form.
 */

#include "nitro/os/common/tick.h"


#include "menu_context.h"
#ifdef SDK_BUILD_LINUX
#include "logo_linux.h"
#include "nnsys/g3d/glbstate.h"
#include "nnsys/g3d/sbc.h"
#else
extern void G2x_SetBlendBrightnessExt_(u32 reg, int a, int b, int c, int d, int e);
extern void G2x_SetBlendAlpha_(u32 reg, int a, int b, int c, int d);
#endif

typedef void         *StateFn;



extern Ov000MenuContext *NNSi_FndGetCurrentRootHeap(void);
extern void      Ov000_FadeStateHookNoOp(void);
extern void      Ov000_RestoreReentryGraphics(void);
extern void      SetMasterBrightnessMain(int brightness);
extern void      SetMasterBrightnessSub(int brightness);
extern int       Anim_SetFrameWrapped(void *node, int track, int frame);
extern void      StampByteAndInvokeSubStructAt(int a, int b);
extern void      Ov000_ReleaseLogoResources(void);
extern int       Ov000_IsConfirmPressed(void);
extern int       Anim_GetLengthQ12(void *node, int track);
extern void      Ov000_FadePaletteToWhite(int level);
extern void      Ov000_RefreshMenuLayout(void);
extern void      Ov000_RegisterLogoObjects(void);
extern void      Camera_CommitMatricesEx(void *bounds, int a, int b, int c, int d);
extern void      Scene_DrawNode(void *node);

extern unsigned short       Sequence_UpdateTracks(void *node, int mask);
extern int       BuildSlotMask(void *node, int mask);
extern void      Ov000_TickMenuLoop(void);

#ifdef SDK_BUILD_LINUX
void Ov000_DrawTitleModel(void *scene)
{
    Ov000LogoState *logo = scene;
    ModelInst *model = &logo->model;
    if (model->resMdl == NULL) {
        return;
    }

    const s32 *camera = (const void *)(logo->scene + 0x114);
    const VecFx32 *target = (const void *)(camera + 5);
    const VecFx32 *eye = (const void *)(camera + 8);
    const VecFx32 *up = (const void *)(camera + 11);
    NNS_G3dGlbOrtho(0x3b33, -0x3b33, -0x4d9a, 0x4d9a, camera[3], camera[4]);
    NNS_G3dGlbLookAt(eye, up, target);
    NNS_G3dGlbSetBaseRot(&model->rot);
    NNS_G3dGlbSetBaseTrans(&model->trans);
    NNS_G3dGlbSetBaseScale(&model->scale);
    NNS_G3dGlbFlush();
    NNS_G3dDraw(&model->renderObj);
}

static void SetTitleFrame(NNSG3dAnmObj *animation, fx32 frame)
{
    if (animation != NULL) {
        NNS_G3dAnmObjSetFrame(animation, frame);
    }
}
#define TITLE_SUB_BLEND(a, b, c, d) G2S_SetBlendAlpha(a, b, c, d)
#define TITLE_MAIN_BLEND(a, b, c, d, e) G2_SetBlendBrightnessExt(a, b, c, d, e)
#else
#define TITLE_SUB_BLEND(a, b, c, d) G2x_SetBlendAlpha_(0x04001050, a, b, c, d)
#define TITLE_MAIN_BLEND(a, b, c, d, e) G2x_SetBlendBrightnessExt_(0x04000050, a, b, c, d, e)
#endif

StateFn Ov000_MenuFadeInState(void) {
    Ov000MenuContext *ctx;
    int level;
#ifdef SDK_BUILD_LINUX
    vu32 *dispcnt = &reg_GX_DISPCNT;
    Ov000LogoState *logo = (void *)NNSi_FndGetCurrentRootHeap();
    ModelInst *model = &logo->model;
#else
    vu32 *dispcnt = (vu32 *)0x04000000;
#endif

    ctx = NNSi_FndGetCurrentRootHeap();
    Ov000_FadeStateHookNoOp();
    if (ctx->layoutReady == 0) {
        Ov000_RestoreReentryGraphics();
        SetMasterBrightnessMain(0);
        SetMasterBrightnessSub(0x10);
        *dispcnt = (*dispcnt & ~0x1f00) | 0x100;
#ifdef SDK_BUILD_LINUX
        SetTitleFrame(model->anim[0], ctx->counter << 12);
        SetTitleFrame(model->anim[2], ctx->counter << 12);
#else
        Anim_SetFrameWrapped(ctx->node, 0, ctx->counter << 12);
        Anim_SetFrameWrapped(ctx->node, 2, ctx->counter << 12);
#endif
        TITLE_MAIN_BLEND(2, 2, 0, 0x10, 0);
        StampByteAndInvokeSubStructAt(0, 0);
        Ov000_ReleaseLogoResources();
        ctx->layoutReady = 1;
    }

    if (Ov000_IsConfirmPressed() != 0) {
        ctx->counter = 0x79;
#ifdef SDK_BUILD_LINUX
        for (unsigned i = 0; i <= 2; i += 2) {
            if (model->anim[i] != NULL) {
                SetTitleFrame(model->anim[i], NNS_G3dAnmObjGetNumFrame(model->anim[i]) - 1);
            }
        }
#else
        Anim_SetFrameWrapped(ctx->node, 0, Anim_GetLengthQ12(ctx->node, 0) - 1);
        Anim_SetFrameWrapped(ctx->node, 2, Anim_GetLengthQ12(ctx->node, 2) - 1);
#endif
        *dispcnt = (*dispcnt & ~0x1f00) | 0x300;
        TITLE_MAIN_BLEND(2, 0x20, 0, 0, 0);
        SetMasterBrightnessSub(0);
        Ov000_FadePaletteToWhite(0);
        TITLE_SUB_BLEND(0x10, 0x22, 0x10, 0);
        Ov000_RefreshMenuLayout();
        Ov000_RegisterLogoObjects();
#ifdef SDK_BUILD_LINUX
        Ov000_DrawTitleModel(logo);
#else
        Camera_CommitMatricesEx(ctx->scrollBounds, 0x3b33, -0x3b33, -0x4d9a, 0x4d9a);
        Scene_DrawNode(ctx->node);
#endif
        ctx->enterTick = OS_GetTick();
        return (StateFn)Ov000_TickMenuLoop;
    }

    if (ctx->counter >= 0x3c) {
        level = 0x10 - (ctx->counter - 0x3c) / 2;
        *dispcnt = (*dispcnt & ~0x1f00) | 0x300;
        if (level < 0) {
            level = 0;
        }
        TITLE_MAIN_BLEND(2, 2, 0x10 - level, level, 0);
        Ov000_FadePaletteToWhite(level);
    } else {
        TITLE_MAIN_BLEND(2, 0x20, 0, 0, 0);
        Ov000_FadePaletteToWhite(0x10);
    }

    if (ctx->counter < 0x3c) {
        SetMasterBrightnessSub(0x10);
    } else if (ctx->counter <= 0x5c) {
        SetMasterBrightnessSub(0x10 - (ctx->counter - 0x3c) / 2);
        TITLE_SUB_BLEND(0x10, 0x22, (ctx->counter - 0x3c) / 2,
                           0x10 - (ctx->counter - 0x3c) / 2);
    } else {
        SetMasterBrightnessSub(0);
        TITLE_SUB_BLEND(0x10, 0x22, 0x10, 0);
    }

    Ov000_RefreshMenuLayout();
    Ov000_RegisterLogoObjects();
#ifdef SDK_BUILD_LINUX
    Ov000_DrawTitleModel(logo);
#else
    Camera_CommitMatricesEx(ctx->scrollBounds, 0x3b33, -0x3b33, -0x4d9a, 0x4d9a);
    Scene_DrawNode(ctx->node);
#endif
#ifdef SDK_BUILD_LINUX
    for (unsigned i = 0; i <= 2; i += 2) {
        NNSG3dAnmObj *animation = model->anim[i];
        if (animation != NULL && animation->frame + FX32_ONE < NNS_G3dAnmObjGetNumFrame(animation)) {
            SetTitleFrame(animation, animation->frame + FX32_ONE);
        }
    }
    if (ctx->counter > 0x5c && (model->anim[0] == NULL ||
        model->anim[0]->frame + FX32_ONE >= NNS_G3dAnmObjGetNumFrame(model->anim[0]))) {
#else
    Sequence_UpdateTracks(ctx->node, 0x1000);
    if ((BuildSlotMask(ctx->node, 0x1000) & 1) != 0) {
#endif
        ctx->enterTick = OS_GetTick();
        return (StateFn)Ov000_TickMenuLoop;
    }
    ctx->counter = ctx->counter + 1;
    return 0;
}
