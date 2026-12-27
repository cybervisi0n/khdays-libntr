/* MsgQueue_MarkSlotReceived = MsgQueue_MarkSlotReceived (ARM). For the incoming message whose
 * handle == param1 destined for local player param2, record that remote player
 * `bit` has acknowledged it (slot->flags |= 1 << bit). When every expected player
 * has acked -- all bits set (== the expected mask from GetGlobalU16At6) while the
 * session is ready, or just bit0 when not ready -- mark the slot complete in the
 * queue's free/done mask at ctx+0xc. No-op if param2 is not the local player, the
 * handle is not present, or the slot is already marked complete.
 *
 * ctx (gMsgQueue): done-mask u32 @0xc, MsgSlot[32] @0x10 (stride 6). The scan
 * walks a pointer from ctx+0xc reading the handle at +4 (== slot[i].handle), while
 * the matched slot pointer is recomputed as ctx+0x10 + i*6. flags |= 1<<bit is
 * written without a (u8) cast so mwcc fuses `orr rD, rN, #1, lsl bit`. */

#include "game/engine.h"

#include "game/msg_queue.h"

void MsgQueue_MarkSlotReceived(unsigned int handle, unsigned int playerIndex, unsigned int bit)
{
    MsgQueueCtx *ctx = gMsgQueue;
    MsgSlot *found = 0;
    char *p;
    int i;
    int done = 0;

    if (playerIndex != Session_GetLocalPlayerIndex()) {
        return;
    }
    p = (char *)&ctx->pool;
    for (i = 0; i < 0x20; i++) {
        if (handle == *(unsigned short *)(p + 4)) {
            found = &ctx->pool.slots[i];
            break;
        }
        p += 6;
    }
    if (found == 0) {
        return;
    }
    if ((ctx->pool.freeMask & (0x80000000U >> i)) != 0) {
        return;
    }
    found->flags |= 1 << bit;
    if (Session_IsReady() != 0) {
        if (found->flags == GetGlobalU16At6()) {
            done = 1;
        }
    } else if ((found->flags & 1) > 0) {
        done = 1;
    }
    if (done != 0) {
        ctx->pool.freeMask |= (0x80000000U >> i);
    }
}
