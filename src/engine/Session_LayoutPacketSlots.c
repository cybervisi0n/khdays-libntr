#pragma thumb on
/* Session_LayoutPacketSlots -- lay out the packet slots of the session context (data_0204c22c), MAIN. Modes 1/2
 * use five slots, mode 3 two; the slot table sits at the DTCM area data_027e07fc, followed by the
 * slot buffers. The slot sizes follow the link mode (Session_GetLinkMode): modes 1/2 give the first two slots 0x3d8 bytes and the rest 0xc0, mode 3 gives every
 * slot 0x3c0. Each slot then gets its word-aligned buffer, a zero length and a zero state, and a
 * 0x3c0-byte scratch block is allocated from the default heap (+0x5c). */

#include "nitro/types.h"
#include "game/heap.h"

#include "game/session.h"
extern GameHeap *gMainHeap;
extern int Session_GetLinkMode(void);

void Session_LayoutPacketSlots(int mode)
{
    PacketCtx *ctx = data_0204c22c;
    u8 *buf = data_027e07fc;
    int i;

    switch (mode) {
    case 1:
    case 2:
        ctx->slotCount = 5;
        break;
    case 3:
        ctx->slotCount = 2;
        break;
    }
    ctx->slot = (PacketSlot *)buf;
    buf += (ctx->slotCount * sizeof(PacketSlot) + 3) & ~3;
    switch (Session_GetLinkMode()) {
    case 1:
    case 2:
        for (i = 0; i < 2; i++) {
            ctx->slot[i].size = 0x3d8;
        }
        for (i = 2; i < ctx->slotCount; i++) {
            ctx->slot[i].size = 0xc0;
        }
        break;
    case 3:
        for (i = 0; i < ctx->slotCount; i++) {
            ctx->slot[i].size = 0x3c0;
        }
        break;
    }
    for (i = 0; i < ctx->slotCount; i++) {
        ctx->slot[i].data = buf;
        buf += (ctx->slot[i].size + 3) / 4 * 4;
        ctx->slot[i].len = 0;
        ctx->slot[i].busy = 0;
    }
    ctx->scratch = AllocFromExpHeapWrapper(0x3c0, gMainHeap);
}
