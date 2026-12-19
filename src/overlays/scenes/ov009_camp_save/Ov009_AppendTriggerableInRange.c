/* Walks the record list appending the records triggerable at value (flag clear, in range, unlock
 * flag set). */

/* Dispatch to Ov009_WalkRecordsAppendMatching with handler Ov009_CanTriggerActionInRange. */
#include "game/ov008_mission_list.h"
#include <stdint.h>

extern unsigned short Ov009_WalkRecordsAppendMatching(int context, unsigned short *list,
                                                        unsigned int value, MissionListRecordFilter filter);
extern int Ov009_CanTriggerActionInRange(const struct unk_struct_ov008_mission_list_record *record, unsigned int value);
int Ov009_AppendTriggerableInRange(int param_1, int param_2, int param_3) {
    return Ov009_WalkRecordsAppendMatching(param_1, (unsigned short *)(intptr_t)param_2, param_3, Ov009_CanTriggerActionInRange);
}
