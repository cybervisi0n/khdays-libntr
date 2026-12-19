/* Walks the record list appending the records triggerable at value (flag clear, in range, unlock
 * flag set). */

/* Dispatch to Ov026_WalkRecordsAppendMatching with handler Ov026_CanTriggerActionInRange. */
#include "game/ov008_mission_list.h"
#include <stdint.h>

extern unsigned short Ov026_WalkRecordsAppendMatching(int context, unsigned short *list,
                                                        unsigned int value, MissionListRecordFilter filter);
extern int Ov026_CanTriggerActionInRange(const struct unk_struct_ov008_mission_list_record *record, unsigned int value);
int Ov026_AppendTriggerableInRange(int param_1, int param_2, int param_3) {
    return Ov026_WalkRecordsAppendMatching(param_1, (unsigned short *)(intptr_t)param_2, param_3, Ov026_CanTriggerActionInRange);
}
