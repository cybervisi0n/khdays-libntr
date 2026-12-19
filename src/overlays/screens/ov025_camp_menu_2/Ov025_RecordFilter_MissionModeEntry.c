/* Record filter: true when the record kind (+0x23) is not 0. */

#include "game/ov008_mission_list.h"

int Ov025_RecordFilter_MissionModeEntry(const struct unk_struct_ov008_mission_list_record *record, unsigned int value)
{
    return record->nKind != 0;
}
