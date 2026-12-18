/* Per-frame tick over the entry pool. Nothing runs while the panel field is
 * busy. Each entry is dispatched on its kind; the next link is taken before the
 * body runs, so an entry may release itself.
 *
 * Kinds 1 and 2 arm a sampler: the first time the input gate opens they latch
 * the sampler's reading into both the current and previous slots and stamp the
 * tick, and they disarm again once the gate closes.
 */

#include "nitro/os/common/tick.h"
#include "nnsys/fnd/list.h"


#include "nitro/types.h"

typedef struct {
    int x;
    int y;
} Ov002EntryPos;

typedef struct {
    u8 pad0000[4];
    int nKind;                          /* +0x04 */
    u8 pad0008[0x2c];
    long long qwSample;                 /* +0x34 */
    long long qwLatched;                /* +0x3c */
    unsigned long long qwSampledAt;     /* +0x44 */
    long long (*pfnSample)(void);       /* +0x4c */
    int bSampling;                      /* +0x50 */
} Ov002PoolEntry;

typedef struct {
    u8 pad0000[0x10];
    u8 listEntries[8];                  /* +0x10 */
} Ov002EntryPool;

extern Ov002EntryPool *data_ov002_0207f61c;

extern Ov002PoolEntry *NNS_FndGetNextListObject(void *pList,
                                                Ov002PoolEntry *pPrev);
extern int Ov002_GetPanelField01b0(void);
extern int Ov002_Link_IsFlag2(void);
extern int Ov002_Link_IsFlag8(void);
extern void Ov002_AccumulateEntrySample(Ov002PoolEntry *pEntry, int nFlag);
extern void Ov002_RepaintStopwatchEntry(Ov002PoolEntry *pEntry);
extern void Ov002_ExpireIfDeadlinePassed(Ov002PoolEntry *pEntry);


int Ov002_TickEntryPool(void) {
    Ov002EntryPool *pPool = data_ov002_0207f61c;
    Ov002PoolEntry *pEntry;
    Ov002PoolEntry *pNext;

    pEntry = NNS_FndGetNextListObject(pPool->listEntries, 0);

    if (Ov002_GetPanelField01b0() == 0) {
        while (pEntry != 0) {
            pNext = NNS_FndGetNextListObject(pPool->listEntries, pEntry);

            switch (pEntry->nKind) {
            case 1:
            case 2:
                if (pEntry->bSampling == 0 &&
                    Ov002_Link_IsFlag2() != 0 &&
                    Ov002_Link_IsFlag8() == 0) {
                    pEntry->bSampling = 1;
                    pEntry->qwSample = pEntry->pfnSample();
                    pEntry->qwLatched = pEntry->qwSample;
                    pEntry->qwSampledAt = OS_GetTick();
                }
                Ov002_AccumulateEntrySample(pEntry, 1);
                if (pEntry->bSampling != 0 && Ov002_Link_IsFlag8() != 0) {
                    pEntry->bSampling = 0;
                }
                break;

            case 3:
                if (pEntry->bSampling != 0) {
                    Ov002_RepaintStopwatchEntry(pEntry);
                }
                break;

            case 0:
                Ov002_ExpireIfDeadlinePassed(pEntry);
                break;
            }

            pEntry = pNext;
        }
    }
    return 0;
}
