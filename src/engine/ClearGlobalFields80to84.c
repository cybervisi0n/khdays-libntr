/* Reset the recent sound request ring. */
#include "game/sound_context.h"

void ClearGlobalFields80to84(void) {
    SoundRequestRing *ring = &gSoundMgr->bankMap.requests.recentRequests;
    ring->from = 0;
    ring->count = 0;
    ring->tick = 0;
}
