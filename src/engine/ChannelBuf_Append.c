/* Appends data to the channel's buffer (optionally restarting it) and marks the buffers dirty. */

#include "nitro/mi/memory.h"
#include "game/session.h"

void ChannelBuf_Append(const void *src, unsigned int size, int channel, int reset_flag) {
    PacketCtx *st = data_0204c22c;
    PacketSlot *slot = &st->slot[channel];
    u8 *dst;
    unsigned int off;

    if (slot->busy == 1) return;
    if (reset_flag != 0) slot->len = 0;
    dst = slot->data;
    off = slot->len;
    slot->len = (u16)(off + size);
    MIi_CpuCopy16(src, dst + off, size);
    st->state = 1;
    st->request = 1;
}
