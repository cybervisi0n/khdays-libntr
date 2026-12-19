/* Walks the record list appending the records whose kind byte (+0x23) is 0. Returns what
 * Ov302_ParseRecordListAppendMatches returns. */

#include "game/ov302.h"

int Ov302_AppendRecordsKindZero(struct unk_struct_ov302 *query, const u16 *list, unsigned int value)
{
    return Ov302_ParseRecordListAppendMatches(query, list, value, Ov302_RecordFilter_StoryRow);
}
