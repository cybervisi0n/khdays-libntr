/* Walks the record list appending the records of kind 4 with id (+2) 10. Returns what
 * Ov302_ParseRecordListAppendMatches returns. */

#include "game/ov302.h"

int Ov302_AppendRecordsKind4Id10(struct unk_struct_ov302 *query, const u16 *list, unsigned int value)
{
    return Ov302_ParseRecordListAppendMatches(query, list, value, Ov302_RecordFilter_TutorialRow);
}
