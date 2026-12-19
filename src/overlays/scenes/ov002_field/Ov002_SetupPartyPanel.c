#include "game/object_system.h"
#include "stdint.h"
#include "nitro/mi/memory.h"
#include "nnsys/g2d/load/g2d_NCL_load.h"
typedef struct { int w[10]; } PanelCfg;

extern char *NNSi_FndGetCurrentRootHeap(void);
extern int Archive_LoadFile(void *name, int slot);

extern int Ov002_Hud_GetBlock30(void);
extern void TileSurface_Init8bpp(char *p, PanelCfg *cfg);
extern void Ov002_InitResourceRecord(char *p, void *tbl);
extern int Msg_OpenContainerAndReadHeader(void *name, int slot);
extern void Ov002_PanelIdleState(void);
extern PanelCfg data_ov002_0207de90;
extern char *data_ov002_0207f624;
extern int gOv002UiBtlStUpBg002Path;
extern int gOv002UiBtlCharaTextPath;
extern int gOv002UiBtlFacePath;

/* Sets the party panel up from the template config: clears the 0x7e8-byte block, opens the
 * roster (or marks it preloaded), builds the row renderer and loads the icon set. */


void *Ov002_SetupPartyPanel(int preloaded) {
    PanelCfg cfg = data_ov002_0207de90;
    char *self = NNSi_FndGetCurrentRootHeap();
    data_ov002_0207f624 = self;
    MI_CpuFill8(self, 0, 0x7e8);
    *(int *)(self + 0x6a4) = (int)(intptr_t)Obj_GetCurrent();
    if (preloaded == 0) {
        *(int *)(self + 4) = Archive_LoadFile(&gOv002UiBtlStUpBg002Path, 0xe);
        NNS_G2dGetUnpackedPaletteData((void *)(intptr_t)(*(int *)(self + 4)), (NNSG2dPaletteData **)(self + 8));
    } else {
        *(int *)(self + 0x664) = 1;
        cfg.w[8] = Ov002_Hud_GetBlock30();
        TileSurface_Init8bpp(self + (0x77 << 4), &cfg);
        Ov002_InitResourceRecord(self + 0x7ac, &gOv002UiBtlCharaTextPath);
    }
    *(int *)(self + 0x7e4) = Msg_OpenContainerAndReadHeader(&gOv002UiBtlFacePath, 0xe);
    return (void *)&Ov002_PanelIdleState;
}
