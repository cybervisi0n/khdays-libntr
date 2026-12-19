#pragma thumb on

#include "nitro/types.h"
#include "game/engine.h"
#include "nitro/mi/memory.h"
#include "nnsys/snd/main.h"
#include "nnsys/snd/heap.h"
#include "nnsys/snd/sndarc.h"
#include "nnsys/snd/sndarc_loader.h"
#include "nnsys/snd/sndarc_stream.h"
#include "nnsys/snd/sndarc_player.h"
#include "nnsys/snd/player.h"


#include "game/sound_context.h"

extern const char gSndSoundDataPath[];      /* default sound archive path */


extern void Word_Clear(NNSSndHandle *handle);           /* NNS_SndHandleInit */

   /* NNS_SndArcStrmInit */
extern void Word_ClearB(NNSSndStrmHandle *handle);       /* NNS_SndStrmHandleInit */


/* SoundSys_Start -- start the sound system on a sound archive, MAIN. `path` (default
 * gSndSoundDataPath) is opened into the context's archive with the main heap; the player priority,
 * the main heap's groups and the SE/BGM handles are set up; the 16 sound nodes are cleared,
 * chained into a doubly linked free list (ids 6..21, each with its own handle); streaming starts
 * on the effect heap (priority 10) with its two stream handles; the BGM slots are emptied, wave
 * archive 0x25 is loaded and the main heap's current level is recorded twice with the wave state
 * reset to -1. */
void SoundSys_Start(const char *path)
{
    SoundCtx *ctx = gSoundMgr;
    int i;

    if (path == 0) {
        path = gSndSoundDataPath;
    }
    SoundMgr_WaitLoaderIfState1();
    NNS_SndPlayerStopSeqAll(0);
    NNS_SndInit();
    NNS_SndArcInit(&ctx->arc, path, ctx->mainHeap, 0);
    NNS_SndArcSetLoadBlockSize(0x400);
    NNS_SndArcPlayerSetup(ctx->mainHeap);
    Word_Clear(&ctx->seHandle);
    Word_Clear(&ctx->bgmHandle);
    MI_CpuFill8(ctx->node, 0, sizeof(ctx->node));
    for (i = 0; i < 16; i++) {
        ctx->node[i].next = (i < 15) ? &ctx->node[i + 1] : 0;
        ctx->node[i].prev = (i > 0) ? &ctx->node[i - 1] : 0;
        ctx->node[i].id = i + 6;
        Word_Clear(&ctx->node[i].handle);
    }
    ctx->freeNode = &ctx->node[0];
    NNS_SndArcStrmInit(10, ctx->effectHeap);
    Word_ClearB(&ctx->strm[0]);
    Word_ClearB(&ctx->strm[1]);
    ctx->curBgm = -1;
    ctx->nextBgm = -1;
    ctx->bgmFlags = 0;
    NNS_SndArcLoadBank(0x25, ctx->mainHeap);
    ctx->prevWaveLevel = NNS_SndHeapSaveState(gSoundMgr->mainHeap);
    ctx->waveLevel = ctx->prevWaveLevel;
    ctx->waveState = -1;
}
