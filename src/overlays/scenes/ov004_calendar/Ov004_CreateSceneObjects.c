#ifdef SDK_BUILD_LINUX
#include "calendar.h"
#include "game/object_system.h"
#include "nitro/os/common/tick.h"

extern void *data_ov004_02051300[10];
extern int Ov004_StepSceneFrame(void);
extern void Ov004_LayoutRollingDigits(int value);

void *Ov004_CreateSceneObjects(const int *days)
{
    Ov004Context *ctx = Obj_GetCurrent()->aux;
    data_ov004_02051384 = ctx;
    ctx->startValueFx12 = (days[0] == 0x190 ? 255 : days[0]) << 12;
    ctx->targetValueFx12 = (days[0] == 0x190 ? 255 : days[1]) << 12;
    ctx->currentValueFx12 = ctx->startValueFx12;
    ctx->valueDeltaFx12 = ctx->targetValueFx12 - ctx->startValueFx12;
    for (int i = 0; i < 10; ++i)
        RegisterSeqAndInit(&ctx->digitGlyphs[i], data_ov004_02051300[i], 0, 14);
    Ov004_LayoutRollingDigits(ctx->currentValueFx12);
    ctx->lastTick = OS_GetTick();
    return Ov004_StepSceneFrame;
}
#else
/* Creates the calendar's objects: records the start and target day (as rolling values), loads its
 * text and graphics, and starts the first state. */

#include "nitro/mi/memory.h"
#include "nitro/os/common/tick.h"


#include "nitro/types.h"

extern char *data_ov004_02051384;
extern char gOv004UiCalTtlPath[];

extern char *NNSi_FndGetCurrentRootHeap(void);
extern void Ov004_InitResourceRecord(void *object, void *resource);
extern void Ov004_LoadSceneGraphics(void);

extern void *Ov004_StepSceneFrame(void);

void *Ov004_CreateSceneObjects(void *args) {
    char *context;
    int currentFx;

    context = NNSi_FndGetCurrentRootHeap();
    data_ov004_02051384 = context;
    MI_CpuFill8(context, 0, 0x5618);
    MI_CpuCopy8(args, context + 0x5558, 8);

    *(int *)(context + 0x5598) = *(int *)(context + 0x555c);
    if (*(int *)(context + 0x5558) == 0x190) {
        *(int *)(context + 0x555c) = 0xff;
        *(int *)(context + 0x5558) = 0xff;
    }

    currentFx = *(int *)(context + 0x5558) << 12;
    *(int *)(context + 0x5568) = currentFx;
    *(int *)(context + 0x5560) = currentFx;
    *(int *)(context + 0x556c) = *(int *)(context + 0x555c) << 12;
    *(int *)(context + 0x5564) =
        *(int *)(context + 0x556c) - *(int *)(context + 0x5560);

    Ov004_InitResourceRecord(context + 0x558c, gOv004UiCalTtlPath);
    Ov004_LoadSceneGraphics();

    *(int *)(context + 0xb08) = 0;
    *(int *)(context + 0xaf8) = 0;
    *(s64 *)(context + 0xb00) = OS_GetTick();

    return (void *)Ov004_StepSceneFrame;
}


#endif
