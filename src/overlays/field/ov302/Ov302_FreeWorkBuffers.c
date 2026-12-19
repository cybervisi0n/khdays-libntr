/* Frees and clears the four buffers at +0x3c..+0x48. */

#include "game/ov302.h"

extern void NNSi_FndFreeFromDefaultHeap(void *block);

void Ov302_FreeWorkBuffers(struct unk_struct_ov008_mission_list_entry *p)
{
    if (p->pName) {
        NNSi_FndFreeFromDefaultHeap(p->pName);
        p->pName = 0;
    }
    if (p->pBriefing) {
        NNSi_FndFreeFromDefaultHeap(p->pBriefing);
        p->pBriefing = 0;
    }
    if (p->pObjective) {
        NNSi_FndFreeFromDefaultHeap(p->pObjective);
        p->pObjective = 0;
    }
    if (p->pDescFormat) {
        NNSi_FndFreeFromDefaultHeap(p->pDescFormat);
        p->pDescFormat = 0;
    }
}
