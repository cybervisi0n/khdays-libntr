/* Tail-call the shared dispatcher Ov008_WalkRecordsAppendMatching, supplying Ov008_RecordFilter_InRange
 * as the per-variant handler (4th arg). */
#include "game/ov008_mission_list.h"
#include <stdint.h>

extern unsigned short Ov008_WalkRecordsAppendMatching(int context, unsigned short *list,
                                                        unsigned int value, MissionListRecordFilter filter);
extern int Ov008_RecordFilter_InRange(const struct unk_struct_ov008_mission_list_record *record, unsigned int value);

int Ov008_AppendRecordsInRange(int param_1, int param_2, int param_3) {
    return Ov008_WalkRecordsAppendMatching(param_1, (unsigned short *)(intptr_t)param_2, param_3, Ov008_RecordFilter_InRange);
}
