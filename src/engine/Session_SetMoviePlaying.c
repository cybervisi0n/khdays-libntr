#include "game/session.h"

void Session_SetMoviePlaying(int playing) {
    PacketCtx *ctx = data_0204c22c;
    if (ctx != 0) ctx->moviePlaying = playing;
}
