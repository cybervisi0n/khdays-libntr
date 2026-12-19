/* Walks the record list appending the records triggerable at value (flag clear, in range, unlock
 * flag set). */

/* Dispatch to Ov004_WalkRecordsAppendMatching with handler Ov004_CanTriggerActionInRange. */
#include "game/ov008_mission_list.h"
#include <stdint.h>

extern unsigned short Ov004_WalkRecordsAppendMatching(int context, unsigned short *list,
                                                        unsigned int value, MissionListRecordFilter filter);
extern int Ov004_CanTriggerActionInRange(const struct unk_struct_ov008_mission_list_record *record, unsigned int value);
int Ov004_AppendTriggerableInRange(int param_1, int param_2, int param_3) {
    return Ov004_WalkRecordsAppendMatching(param_1, (unsigned short *)(intptr_t)param_2, param_3, Ov004_CanTriggerActionInRange);
}
