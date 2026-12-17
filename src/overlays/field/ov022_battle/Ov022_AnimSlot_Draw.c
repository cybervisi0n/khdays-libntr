/* Draws an animation slot: its model (with polygon id) or its command block at its transform. */

#include "nitro/fx/fx_mtx33.h"
#include "nnsys/g3d/model.h"
#include "nnsys/g3d/sbc.h"


#include "nitro/types.h"
#include "nitro/fx/fx.h"
#include "stubs.h"

typedef struct Ov022AnimationSlot {
    s8 active00;
    u8 padding001[3];
    u16 resource04;
    u8 padding006[0x76];
    void *config7c;
    u16 angle80;
    u8 padding082[0x26];
    VecFx32 translationA8;
    VecFx32 scaleB4;
    u8 padding0c0[0x4c];
    void *commandBlock10c;
    s8 kind110;
    s8 subkind111;
    u8 padding112[2];
} Ov022AnimationSlot;

extern void *NNSi_FndGetCurrentRootHeap(void);
extern void Scene_DrawNode(void *renderNode);

extern struct {
    u8 padding000[0xd4];
    u32 flagsD4;
} NNS_G3dGlb;
extern void NNS_G3dGlbFlush(void);
extern VecFx32 data_02047458;
extern s16 data_0203d210[];
extern MtxFx33 data_02047428;
extern VecFx32 data_0204744c;

void Ov022_AnimSlot_Draw(Ov022AnimationSlot *entry,
                          Ov022AnimationSlot *base)
{
    int angle;

    NNSi_FndGetCurrentRootHeap();
    if (entry->kind110 != -1 && entry->subkind111 != -1) {
        NNS_G3dMdlSetMdlPolygonID((NNSG3dResMdl *)entry->config7c, entry->kind110,
                      entry->subkind111);
    }

    if (entry->commandBlock10c == 0) {
        Scene_DrawNode((char *)entry + 4);
        return;
    }

    data_02047458 = entry->scaleB4;
    angle = entry->angle80 >> 4;
    MTX_RotY33_(&data_02047428, data_0203d210[angle * 2],
                data_0203d210[angle * 2 + 1]);
    data_0204744c = entry->translationA8;
    NNS_G3dGlb.flagsD4 &= ~0xa4;
    NNS_G3dGlbFlush();
    GX_SendFifoWords(0x17, entry->commandBlock10c, 0xc);
    NNS_G3dDraw((NNSG3dRenderObj *)((char *)entry + 0x24));
}
