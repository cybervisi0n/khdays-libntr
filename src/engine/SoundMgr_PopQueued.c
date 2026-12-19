/* Pops the head record from a 4-slot ring buffer of 2-halfword records at
 * base+0xb47a2, copying it into the "current" output field at base+0xb479e.
 * If the queue is already empty (count byte at +0xb47b3 == 0), only the low
 * byte of the output field is cleared and the head/count are left alone. */
#include "game/sound_context.h"

void SoundMgr_PopQueued(void) {
    SoundCtx *ctx = gSoundMgr;

    if (ctx->queueCount == 0) {
        ctx->command.type = 0;
        return;
    }

    ctx->command = ctx->queuedCommands[ctx->queueHead];
    ctx->queueHead = (ctx->queueHead + 1) % 4;
    ctx->queueCount = ctx->queueCount - 1;
}
