/* Dispatch to Ov005_WalkRecordsAppendMatching with handler Ov005_RecordFilter_MissionModeEntry. */
#include "game/ov008_mission_list.h"
#include <stdint.h>

extern unsigned short Ov005_WalkRecordsAppendMatching(int context, unsigned short *list,
                                                        unsigned int value, MissionListRecordFilter filter);
extern int Ov005_RecordFilter_MissionModeEntry(const struct unk_struct_ov008_mission_list_record *record, unsigned int value);
int Ov005_AppendRecordsKindNonZero(int param_1, int param_2, int param_3) {
    return Ov005_WalkRecordsAppendMatching(param_1, (unsigned short *)(intptr_t)param_2, param_3, Ov005_RecordFilter_MissionModeEntry);
}
