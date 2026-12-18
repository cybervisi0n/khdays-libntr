/* Returns the next list entry after the start whose count (+0x10) is zero, or NULL. */


#include "nnsys/fnd/list.h"

void *Ov008_FindNextMissionEntry(void *object, void *start)
{
    void *entry = NNS_FndGetNextListObject((NNSFndList *)(object + 0x18), start);

    while (entry != 0) {
        if (*(int *)((char *)entry + 0x10) == 0) {
            break;
        }

        entry = NNS_FndGetNextListObject((NNSFndList *)(object + 0x18), entry);
    }

    return entry;
}
