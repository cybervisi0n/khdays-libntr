/* When the context is not yet running, resends the peer's queued messages and flips the entry's
 * double buffer. */

#include "game/engine.h"

#include "game/msg_queue.h"

void InitContextEntryOnce(int param_1) {
    MsgQueueCtx *ctx = gMsgQueue;
    if (ctx->moviePlaying != 0) return;
    MsgQueue_ResendForPeer(param_1);
    Node_FlipDoubleBuffer(&ctx->entries[param_1]);
}
