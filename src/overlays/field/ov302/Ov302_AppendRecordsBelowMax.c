/* Walks the record list appending the records whose flag is clear and hi(+8) < value. Returns what
 * Ov302_ParseRecordListAppendMatches returns. */

#include "game/ov302.h"

int Ov302_AppendRecordsBelowMax(struct unk_struct_ov302 *query, const u16 *list, unsigned int value)
{
    return Ov302_ParseRecordListAppendMatches(query, list, value, Ov302_RecordFilter_BelowMax);
}
