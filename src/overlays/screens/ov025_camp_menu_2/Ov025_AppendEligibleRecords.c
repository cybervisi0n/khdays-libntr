/* Walks the record list appending the records passing the eligibility gate (kind, id < 900, group,
 * progress flags). */

#include "game/ov008_mission_list.h"
#include <stdint.h>

extern unsigned short Ov025_WalkRecordsAppendMatching(int context, unsigned short *list,
                                                        unsigned int value, MissionListRecordFilter filter);
extern int Ov025_IsMissionModeRowListed(const struct unk_struct_ov008_mission_list_record *record, unsigned int value);

int Ov025_AppendEligibleRecords(int arg0, int arg1, int arg2) {
    return Ov025_WalkRecordsAppendMatching(arg0, (unsigned short *)(intptr_t)arg1, arg2, Ov025_IsMissionModeRowListed);
}
