/* Installed in the +0x1dc slot by Ov287_Actor_InitClassAndSpawnParts, shared by ov287, ov288 and
 * ov289. Does nothing unless the actor is in mode 1. Builds the 14-byte event packet the +0x1c
 * handler's sub-opcode 4 branch expects -- kind 5, sub 4, the index biased by four times the
 * actor's +0x38c and folded into seven bits with the on flag in bit 7 -- sends it on channel 4,
 * then applies the same change locally: the raw index on channel 0 of the first subitem, the biased
 * index on channel 2, and a refresh. */

/*
 * Ov287_Actor_SetSubStateAndNotify -- Ov287_Actor_SetSubStateAndNotify.
 *
 * Installed in the +0x1dc slot by Ov287_Actor_InitClassAndSpawnParts, shared with ov288 and ov289. Does
 * nothing unless the actor is in mode 1. Builds the fourteen-byte event packet that the +0x1c
 * handler's sub-opcode 4 branch expects -- kind 5, sub 4, the index biased by four times the
 * actor's +0x38c and folded into seven bits with the on flag in bit 7 -- sends it on channel 4,
 * then applies the same change locally: the raw index on channel 0 of the first subitem, the
 * biased index on channel 2, and a refresh.
 *
 * Ghidra: Ov287_Actor_SetSubStateAndNotify(Ov287Actor *pActor, int nIndex, int nOn), type
 * /khdays/ActorEventPacket, which /khdays/ActorEventMsg now embeds at offset 0.
 *
 * Byte-exact codegen notes (mwccarm 3.0/139):
 *  - The packet is cleared through a pointer and the id, sub and kind are written through that
 *    same pointer, which is why the original keeps one base register for all of them. Only the
 *    arg byte is written as a struct member and comes out sp-relative, exactly as here.
 *  - The on flag is folded in as `(u32)(on << 31) >> 24` with NO cast around it. Casting that
 *    term to u8 costs an extra `and r3, r3, #0xff`; left uncast, mwcc folds the shift into the
 *    `orr` operand as the original does.
 */

#include "nitro/types.h"

struct ActorEventPacket {
    u16 senderId;
    u8 kind;
    u8 sub;
    u8 arg;
    u8 payload[9];
};

struct Actor {
    char pad000[2];
    u16 id002;
    char pad004[0x4c];
    int mode050;
    char pad054[0x330];
    void *pSubitem384;
    char pad388[4];
    int bias38c;
};

extern void MsgQueue_Post(int channel, void *packet, int len);
extern void SetSubitemState(void *subitem, int channel, int value, int on);
extern void RefreshObjectCallbacks(void *subitem, int channel);

void Ov287_Actor_SetSubStateAndNotify(struct Actor *actor, int index, int on)
{
    struct ActorEventPacket packet;
    u16 *p;
    int biased;

    if (actor->mode050 != 1) {
        return;
    }
    p = (u16 *)&packet;
    p[0] = 0;
    p[1] = 0;
    p[2] = 0;
    p[3] = 0;
    p[4] = 0;
    p[5] = 0;
    p[6] = 0;
    p[0] = actor->id002;
    ((u8 *)p)[3] = 4;
    ((u8 *)p)[2] = 5;
    packet.arg = (u8)((u8)(index + actor->bias38c * 4) & 0x7f | (u32)(on << 31) >> 24);
    MsgQueue_Post((int)4, &packet, 0xe);
    SetSubitemState(actor->pSubitem384, 0, (short)index, on);
    biased = (short)(index + actor->bias38c * 4);
    SetSubitemState(actor->pSubitem384, 2, biased, on);
    RefreshObjectCallbacks(actor->pSubitem384, 0);
}
