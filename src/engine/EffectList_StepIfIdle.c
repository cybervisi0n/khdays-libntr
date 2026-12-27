#include "game/session.h"
/* Steps the effect list when the root heap owner is idle; returns 0. */

#include "game/engine.h"

extern void *NNSi_FndGetCurrentRootHeap(void);

int EffectList_StepIfIdle(void) {
    PacketCtx *h = NNSi_FndGetCurrentRootHeap();
    if (h->moviePlaying == 0) {
        EffectList_Step();
    }
    return 0;
}
