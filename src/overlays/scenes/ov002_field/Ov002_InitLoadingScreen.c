#include "game/ov002.h"
#include "game/sprite_set.h"
#include "nitro/gx/gx.h"
#include "nitro/memorymap.h"
/* Ov002_InitLoadingScreen: configure loading graphics and register the blink tick. */

#include "nitro/os/ARM9/cache.h"
#include "nitro/gx/gx_load.h"
#include "nitro/mi/memory.h"
#include "nitro/os/common/tick.h"


#include "nitro/types.h"


typedef int (*Ov002LoadingScreenNextState)(void);

extern char gOv002UiNldgNldgPath[],gOv002UiSgBgPath[],gOv002UinowldtaskfuncName[];
extern u8 data_0204c240;
extern Ov002BlinkState *NNSi_FndGetCurrentRootHeap(void);
extern int Ov002_HasAssignedPeerId(void);
extern void Ov002_HoldPanelScreen(int,int);
extern void Ov002_World_SetField4(int);
extern void Ov002_SaveOrRestoreLcdSwap(int);
extern void *Archive_LoadFile(char *,int);
#ifndef SDK_BUILD_LINUX
#define Res_LoadSpriteSetView Res_LoadSpriteSet
#endif
extern void Res_LoadSpriteSetView(SpriteResSet *,void *,int,int,int);


extern void NNSi_FndFreeFromDefaultHeap(void *);
extern u16 *G2_GetBG3ScrPtr(void);
extern void *G2_GetBG1ScrPtr(void);
extern void *G2_GetBG3CharPtr(void);
extern void MIi_CpuClearFast(u32,void *,u32);
extern void Ov002_DrawTileCursor2x2(int);
extern u8 *NNSi_FndAllocFromDefaultExpHeap(u32);

extern void RegisterNamedTask(int,char *,void (*)(void));
extern void Ov002_TickBlink(void);
extern void SetMasterBrightnessMain(int);
extern int Ov002_ConstReturn0(void);
Ov002LoadingScreenNextState Ov002_InitLoadingScreen(void)
{
    SpriteResSet resources;
    Ov002BlinkState *pState;
    void *pArchive;
    u16 *pMap;
    *(volatile u16 *)HW_BG_PLTT=0;
    *(volatile u16 *)HW_DB_BG_PLTT=0;
    pState=NNSi_FndGetCurrentRootHeap();
    data_ov002_0207fa18.state=pState;
    MI_CpuFill8(pState,0,sizeof(*pState));
    reg_GX_DISPCNT=(reg_GX_DISPCNT&~0x1f00)|0x800;
    reg_GXS_DB_DISPCNT&=~0x1f00;
    if(Ov002_HasAssignedPeerId()){
        pState->bHoldsPanel=1;
        Ov002_HoldPanelScreen(1,1);
        Ov002_World_SetField4(1);
    }
    reg_G2_BG3CNT=(reg_G2_BG3CNT&0x43)|0x1f00;
    Ov002_SaveOrRestoreLcdSwap(1);
    pArchive=Archive_LoadFile(gOv002UiNldgNldgPath,14);
    Res_LoadSpriteSetView(&resources,pArchive,0,0,0);
    DC_FlushRange(resources.pPalette->pData,0x200);
    GX_LoadBG3Char(resources.pChar->pCharData,0x13c0,0x40);
    GX_LoadBG3Char(resources.pChar->pCharData+0x40,0x17c0,0x40);
    GX_LoadBGPltt(resources.pPalette->pData,0,0x200);
    NNSi_FndFreeFromDefaultHeap(pArchive);
    pMap=G2_GetBG3ScrPtr();
    MIi_CpuClearFast(0,G2_GetBG1ScrPtr(),0x800);
    MIi_CpuClearFast(0,pMap,0x800);
    MIi_CpuClearFast(0,G2_GetBG3CharPtr(),0x20);
    Ov002_DrawTileCursor2x2(0);
    if((data_0204c240&12)==4){
        pMap[0]=0xe086;pMap[1]=0xe087;pMap[32]=0xe088;pMap[33]=0xe089;
        pArchive=Archive_LoadFile(gOv002UiSgBgPath,14);
        Res_LoadSpriteSetView(&resources,pArchive,0,0,0);
        pState->pTileData=NNSi_FndAllocFromDefaultExpHeap(resources.pChar->nCharSize);
        MIi_CpuCopyFast(resources.pChar->pCharData,pState->pTileData,resources.pChar->nCharSize);
        NNSi_FndFreeFromDefaultHeap(pArchive);
    }
    reg_G2_BG3OFS=0;
    pState->nLastTick=OS_GetTick();
    pState->nPhase=0;
    RegisterNamedTask(1,gOv002UinowldtaskfuncName,Ov002_TickBlink);
    SetMasterBrightnessMain(0);
    return Ov002_ConstReturn0;
}
