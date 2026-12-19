/* Record filter: true for kind 4 records with id 10. */

#include "game/ov008_mission_list.h"

int Ov009_RecordFilter_TutorialRow(const struct unk_struct_ov008_mission_list_record *record, unsigned int value) {
    if (record->nKind != 4) {
        return 0;
    }
    return record->nFileNumber == 0xa;
}
