/* Record filter: true for an enabled record whose range contains the value. */

#include "game/ov008_mission_list.h"


int Ov009_RecordFilter_InRange(const struct unk_struct_ov008_mission_list_record *record, unsigned int value) {
    if (record->nKind) {
        return 0;
    }
    if (record->nFirstDay <= value && value <= record->nLastDay) {
        return 1;
    }
    return 0;
}
