#include "game/ov302.h"
#include "nitro/mi/memory.h"

extern void *NNSi_FndAllocFromDefaultExpHeap(u32 size);

struct unk_struct_ov008_mission_list_entry *Ov302_CreateEncounterRecord(const struct unk_struct_ov008_mission_list_record *pRecord, const u16 *text)
{
    struct unk_struct_ov008_mission_list_entry *n = NNSi_FndAllocFromDefaultExpHeap(sizeof(*n));
    const u16 *next;

    MI_CpuFill8(n, 0, sizeof(*n));
    n->nFileNumber = pRecord->nFileNumber;
    n->missionId = pRecord->nMissionNumber;
    n->nCategory = pRecord->nCategory;
    n->nShownNumber = pRecord->nShownNumber;
    n->nTier = pRecord->nTier;
    n->nBackPayload = pRecord->nBackPayload;
    n->bSpecial = pRecord->bSpecial;
    n->bHidden = (pRecord->nHidden == 1);
    n->nFlags = pRecord->nFlags;
    n->b0d = pRecord->b15;
    n->completionWeight = pRecord->nCompletionWeight;
    n->nFirstDay = pRecord->nFirstDay;
    n->nKind = pRecord->nKind;
    n->nTimeLimit = pRecord->nTimeLimit;
    n->nEnemies = pRecord->nEnemies;
    n->nInfoFlags = pRecord->nInfoFlags;
    n->nStatA = (u8)pRecord->nStatA;
    n->nStatB = (u8)pRecord->nStatB;
    n->nStatC = pRecord->nStatC;
    n->nStatD = pRecord->nStatD;
    n->nStatE = pRecord->nStatE;
    n->nRewardKind = pRecord->nRewardKind;
    n->n30 = pRecord->w2a;
    n->n34 = pRecord->w2c;
    n->n38 = pRecord->w2e;
    n->pName = (short *)Ov302_DupWideString(&next, text);
    n->pBriefing = (short *)Ov302_DupWideString(&next, next);
    n->pObjective = (short *)Ov302_DupWideString(&next, next);
    n->pDescFormat = (short *)Ov302_DupWideString(0, next);
    return n;
}
