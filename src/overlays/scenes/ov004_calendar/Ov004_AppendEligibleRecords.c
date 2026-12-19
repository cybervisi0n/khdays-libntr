/* Walks the record list appending the records passing the eligibility gate (kind, id < 900, group,
 * progress flags). */

/* Dispatch to Ov004_WalkRecordsAppendMatching with handler Ov004_IsMissionModeRowListed. */
#include "game/ov008_mission_list.h"
#include <stdint.h>

extern unsigned short Ov004_WalkRecordsAppendMatching(int context, unsigned short *list,
                                                        unsigned int value, MissionListRecordFilter filter);
extern int Ov004_IsMissionModeRowListed(const struct unk_struct_ov008_mission_list_record *record, unsigned int value);
int Ov004_AppendEligibleRecords(int param_1, int param_2, int param_3) {
    return Ov004_WalkRecordsAppendMatching(param_1, (unsigned short *)(intptr_t)param_2, param_3, Ov004_IsMissionModeRowListed);
}
