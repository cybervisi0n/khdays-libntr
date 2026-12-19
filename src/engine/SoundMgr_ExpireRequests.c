/* Advances the request ring's tick and drops the requests older than 8 ticks. */

#include "game/sound_context.h"

void SoundMgr_ExpireRequests(void) {
    SoundRequestRing *q = &gSoundMgr->bankMap.requests.recentRequests;
    unsigned short i = 0;
    unsigned char tick;
    unsigned short count;
    unsigned short remaining;

    q->tick = q->tick + 1;
    tick = q->tick;
    count = q->count;
    remaining = count;

    for (; i < count; i++) {
        unsigned short idx = (q->from + i) & 0x1f;
        unsigned char stamp = q->slots[idx].stamp;
        unsigned char diff = (stamp > tick) ? (unsigned char)(tick + 0x100 - stamp) : (unsigned char)(tick - stamp);
        if (diff < 8) break;
        remaining--;
    }

    if (count != remaining) {
        q->from = (q->from + count - remaining) & 0x1f;
        q->count = remaining;
    }
}
