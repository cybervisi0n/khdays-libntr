#pragma thumb on
/* SoundCtx_Init -- create the sound context (gSoundMgr), MAIN. Once only: allocates and clears
 * the 0xb47b8-byte context, starts the sound system (NNS_SndInit) and carves its sound heaps
 * (NNS_SndHeapCreate): the main 0x5e400-byte heap, the four 0x1c00-byte data banks (each marked
 * free, unreferenced and unmapped), a 0x4b000-byte stream heap and a 0x4000-byte effect heap. Then
 * ClearGlobalFields80to84 runs and the playback defaults are set (volumes 0xa000 / 0x32000, levels 0x7f,
 * scale 1.0). Returns TRUE. */

#include "nitro/types.h"
#include "nitro/mi/memory.h"
#include "nnsys/snd/main.h"
#include "nnsys/snd/heap.h"
#include "game/heap.h"

#include "game/sound_context.h"

extern GameHeap *gMainHeap;
extern void ClearGlobalFields80to84(void);

BOOL SoundCtx_Init(void)
{
    SoundCtx *ctx;
    int i;

    if (gSoundMgr != 0) {
        return 1;
    }
    ctx = AllocFromExpHeapWrapper(sizeof(SoundCtx), gMainHeap);
    gSoundMgr = ctx;
    MI_CpuFill8(ctx, 0, sizeof(SoundCtx));
    NNS_SndInit();
    ctx->mainHeap = NNS_SndHeapCreate(ctx->mainArea, sizeof(ctx->mainArea));
    for (i = 0; i < SND_BANK_NUM; i++) {
        ctx->bankHeap[i] = NNS_SndHeapCreate(ctx->bankArea[i], SND_BANK_SIZE);
        ctx->bankState[i] = 0;
        ctx->bankRefs[i] = 0;
        ctx->bankId[i] = -1;
        ctx->bankMap.idBank[i] = -1;
    }
    ctx->busy = 0;
    ctx->streamHeap = NNS_SndHeapCreate(ctx->streamArea, sizeof(ctx->streamArea));
    ctx->effectHeap = NNS_SndHeapCreate(ctx->effectArea, sizeof(ctx->effectArea));
    ClearGlobalFields80to84();
    ctx->listener.x = 0;
    ctx->listener.y = 0;
    ctx->listener.z = 0;
    ctx->listenerRight.x = 0x1000;
    ctx->listenerRight.y = 0;
    ctx->listenerRight.z = 0;
    ctx->command.type = 0;
    ctx->queueCount = 0;
    ctx->queueHead = 0;
    ctx->bgmState = 0;
    ctx->masterLevel = 0x7f;
    ctx->command.type = 0;
    ctx->volumeA = 0xa000;
    ctx->volumeB = 0x32000;
    ctx->level = 0x7f;
    ctx->flagC = 0;
    ctx->enabled = 1;
    return 1;
}
