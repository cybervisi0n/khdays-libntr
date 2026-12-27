/* Resets the 32-entry, 6-byte-stride table at +0xc of the block held by gMsgQueue:
 * every entry's halfword at +4 goes to 0xffff, the header word at +0xc to -1 and the
 * halfword at +0x744 to 0.
 *
 * Two spellings matter: the -1 is written as `i - 1` (the ROM derives it with `sub` from
 * the zeroed counter) while the 0xffff is an UNSIGNED SHORT literal -- as a plain -1 mwcc
 * notices the two constants agree in 16 bits and reuses the register, dropping the pool
 * entry and eight bytes.  And `i` must be declared before `p` to keep the ROM's r3/ip. */
#include "game/msg_queue.h"

void Table6_ResetAll(void) {
    int i;
    char *p;
    MsgQueueCtx *base;
    base = gMsgQueue;
    p = (char *)&base->pool;
    i = 0;
    ((MsgCtx *)p)->seq = (short)i;
    base->pool.freeMask = i - 1;
    do {
        i = i + 1;
        *(unsigned short *)(p + 4) = 0xffff;
        p = p + 6;
    } while (i < 0x20);
}
