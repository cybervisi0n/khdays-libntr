/* Record filter: true for an enabled record whose maximum is below the value. */

#include "game/ov008_mission_list.h"


int Ov009_RecordFilter_BelowMax(const struct unk_struct_ov008_mission_list_record *record, unsigned int value) {
    if (record->nKind != 0) {
        return 0;
    }
    return record->nLastDay < value;
}
