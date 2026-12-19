/* Tail-call the shared dispatcher Ov025_WalkRecordsAppendMatching, supplying
 * Ov025_RecordFilter_InRange as the per-variant handler (4th arg). */

#include "game/ov008_mission_list.h"
#include <stdint.h>

extern unsigned short Ov025_WalkRecordsAppendMatching(int context, unsigned short *list,
                                                        unsigned int value, MissionListRecordFilter filter);
extern int Ov025_RecordFilter_InRange(const struct unk_struct_ov008_mission_list_record *record, unsigned int value);

int Ov025_AppendRecordsInRange(int arg0, int arg1, int arg2) {
    return Ov025_WalkRecordsAppendMatching(arg0, (unsigned short *)(intptr_t)arg1, arg2, Ov025_RecordFilter_InRange);
}
