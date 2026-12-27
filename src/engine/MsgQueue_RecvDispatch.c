/*
 * MsgQueue_RecvDispatch - handle one incoming message from a peer.
 *
 * The message starts with a header byte packed as {kind:2, channel:3, hi:3}.
 *   - kind 2 (ack): mark the matching outgoing slot received
 *     (MsgQueue_MarkSlotReceived, MsgQueue_MarkSlotReceived).
 *   - kind 1 (data): if the message sequence (halfword at +2) equals the channel's
 *     expected receive counter (ctx+0x60, stride 2), invoke the registered channel
 *     handler - a function pointer in the table at ctx+0xc indexed by the sub-id
 *     byte at +1 - as handler(payload = msg+4, size - 4), stash the message pointer
 *     at ctx+0x70 for the handler, then bump the counter (wrapping at 0xffff). If
 *     our counter has caught up to (>=) the sender's sequence, send an ack back
 *     through MsgQueue_SendGate (MsgQueue_SendGate, type 0xb).
 *
 * ctx = data_0204c22c (the pool word holds the ctx pointer; used directly).
 */

#include "game/engine.h"

#include "game/session.h"

typedef struct {
    unsigned char kind:2, ch:3, hi:3;
} RxHdr;

typedef struct {
    unsigned char kind:2, mid:3, hi:3;
    unsigned char type;
    unsigned short seq;
} AckMsg;

void MsgQueue_RecvDispatch(unsigned char *param_1, int param_2)
{
    PacketCtx *ctx = data_0204c22c;
    RxHdr *m = (RxHdr *)param_1;
    unsigned int ch;
    AckMsg msg;

    switch (m->kind) {
    case 1:
        ch = m->ch;
        if (ctx->sequence[ch] == *(unsigned short *)(param_1 + 2)) {
            if (ctx->handlers[param_1[1]] != 0) {
                ctx->message = param_1;
                ctx->handlers[param_1[1]](param_1 + 4, (param_2 - 4) & 0xff);
            }
            ch = m->ch;
            ctx->sequence[ch] = ctx->sequence[ch] + 1;
            ch = m->ch;
            if (ctx->sequence[ch] == 0xffff) {
                ctx->sequence[ch] = 0;
            }
        }
        ch = m->ch;
        if (*(unsigned short *)(param_1 + 2) <= ctx->sequence[ch]) {
            msg.kind = 2;
            msg.hi = Session_GetLocalPlayerIndex();
            msg.mid = m->ch;
            msg.type = 0xb;
            msg.seq = *(unsigned short *)(param_1 + 2);
            MsgQueue_SendGate(0xb, (unsigned short *)&msg, 4);
        }
        break;
    case 2:
        MsgQueue_MarkSlotReceived(*(unsigned short *)(param_1 + 2), m->ch, m->hi);
        break;
    }
}
