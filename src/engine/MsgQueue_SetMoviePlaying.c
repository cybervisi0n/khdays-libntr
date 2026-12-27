#include "game/msg_queue.h"

void MsgQueue_SetMoviePlaying(int playing) {
    MsgQueueCtx *ctx = gMsgQueue;
    if (ctx != 0) ctx->moviePlaying = playing;
}
