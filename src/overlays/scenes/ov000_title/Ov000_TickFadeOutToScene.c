/* Fade-out tick: run the darken, then on the last frame reprogram engine-B BG registers, kick the
 * manager, load the next resource, and hand off to Ov000_WaitSubMenuResult.
 *
 * While nStateFrame <= 16 it just drives SetMasterBrightnessSub(-frame). On the frame it passes 16
 * it rewrites the engine-B display registers (0x0400100a/0e = BG1/BG3CNT, 0x04001000 = DISPCNT:
 * BG mode field -> 0x1a), sets brightness to full-dark, runs the four manager ticks, creates the
 * next scene resource, and returns the next scene callback. Same 0xd18c Ov000SceneContext; +0 read
 * as the 32-bit frame counter.
 */

#include "nitro/types.h"
#ifdef SDK_BUILD_LINUX
#include "logo_linux.h"
#include "game/object_system.h"
extern GameClassDescriptor data_ov000_0205ab0c;
#endif

typedef void (*OverlayCallback)(void);

typedef struct {
    int nStateFrame;        /* +0x00 */
    u8 pad_0004[8];
    u8 renderNode[0x1a4];   /* +0x0c */
    u8 manager[0x4ebc];     /* +0x1b0 */
    int nResourceState;     /* +0x506c */
    void *pResource;        /* +0x5070 */
} Ov000SceneContext;

extern Ov000SceneContext *NNSi_FndGetCurrentRootHeap(void);
extern void Scene_DrawNode(void *object);
extern void SetMasterBrightnessSub(int value);
#ifndef SDK_BUILD_LINUX
extern u8 data_ov000_0205ab0c[];
extern void Slot_UnlinkAll(void *manager);
extern void DispObjList_UpdateQueued(void *manager);
extern void Obj_CommitAllSlots(void *manager);
extern void Obj_Release(void *manager);
extern void *InstantiateClass(const void *descriptor, int argument);
#endif
extern void Ov000_WaitSubMenuResult(void);

OverlayCallback Ov000_TickFadeOutToScene(void) {
    Ov000SceneContext *context = NNSi_FndGetCurrentRootHeap();

#ifdef SDK_BUILD_LINUX
    Ov000LogoState *logo = (void *)context;
    Ov000_DrawTitleModel(logo);
#else
    Scene_DrawNode(context->renderNode);
#endif
    if (context->nStateFrame <= 16) {
        SetMasterBrightnessSub(-context->nStateFrame);
    } else {
#ifdef SDK_BUILD_LINUX
        reg_G2S_DB_BG1CNT = (reg_G2S_DB_BG1CNT & 0x40) | 0x400b;
        reg_G2S_DB_BG3CNT = (reg_G2S_DB_BG3CNT & 0x40) | 0x210;
        reg_GXS_DB_DISPCNT = (reg_GXS_DB_DISPCNT & ~0x1f00) | 0x1a00;
        for (unsigned i = 0; i < sizeof(logo->oam) / sizeof(*logo->oam); ++i) {
            logo->oam[i].attr01 = 0x200;
        }
        GXS_LoadOAM(logo->oam, 0, sizeof(logo->oam));
        SetMasterBrightnessSub(-16);
        logo->subMenu = InstantiateClass(&data_ov000_0205ab0c, 0);
#else
        *(volatile u16 *)0x0400100a =
            (*(volatile u16 *)0x0400100a & 0x43) | 0x4008;
        *(volatile u16 *)0x0400100e =
            (*(volatile u16 *)0x0400100e & 0x43) | 0x210;
        *(volatile u32 *)0x04001000 =
            (*(volatile u32 *)0x04001000 & ~0x1f00) | 0x1a00;
        *(volatile u16 *)0x0400100a =
            (*(volatile u16 *)0x0400100a & ~3) | 3;
        *(volatile u16 *)0x0400100e &= ~3;

        Slot_UnlinkAll(context->manager);
        DispObjList_UpdateQueued(context->manager);
        Obj_CommitAllSlots(context->manager);
        Obj_Release(context->manager);
        SetMasterBrightnessSub(-16);

        context->pResource = InstantiateClass(data_ov000_0205ab0c, 0);
#endif
        context->nResourceState = 0;
        context->nStateFrame = 0;
        return Ov000_WaitSubMenuResult;
    }

    context->nStateFrame++;
    return 0;
}
