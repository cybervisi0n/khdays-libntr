/* Walks the record list appending the records whose kind byte (+0x23) is nonzero. Returns what
 * Ov302_ParseRecordListAppendMatches returns. */

#include "game/ov302.h"

int Ov302_AppendRecordsKindNonZero(struct unk_struct_ov302 *query, const u16 *list, unsigned int value)
{
    return Ov302_ParseRecordListAppendMatches(query, list, value, Ov302_RecordFilter_MissionModeEntry);
}
