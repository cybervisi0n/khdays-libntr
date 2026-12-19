/* ScriptPool_AllocSlot -- ScriptPool_AllocSlot: takes a script slot from the pool's free list
 * (+0xb46e4) and pushes it on the active list (+0xb46e8); the slot starts in state 5 when the
 * pool's +0xb47b4 resident flag is set (else 1) and gets the next 24-bit serial (data_020429e8).
 * Returns 0 when no slot is free. Counterpart of ScriptPool_FreeSlot (ScriptPool_FreeSlot). */
#include "game/sound_context.h"

extern unsigned int data_020429e8;

SoundNode *ScriptPool_AllocSlot(void)
{
    SoundCtx *pool = gSoundMgr;
    SoundNode *slot = pool->freeNode;

    if (slot == 0) {
        return 0;
    }
    pool->freeNode = slot->next;
    if (slot->next != 0) {
        slot->next->prev = 0;
    }
    slot->next = pool->activeNode;
    slot->prev = 0;
    if (pool->activeNode != 0) {
        pool->activeNode->prev = slot;
    }
    pool->activeNode = slot;
    slot->flags = pool->flagC != 0 ? 5 : 1;
    {
        /* the serial is stored twice (the first store is dead); with a single store the
         * increment and the mask are scheduled in the other order */
        unsigned int serial = slot->serial = data_020429e8++ & 0xffffff;
        slot->serial = serial;
    }
    return slot;
}
