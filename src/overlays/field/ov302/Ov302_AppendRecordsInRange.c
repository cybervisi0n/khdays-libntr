/* Tail-call the shared dispatcher Ov302_ParseRecordListAppendMatches, supplying
 * Ov302_RecordFilter_InRange as the per-variant handler (4th arg). Returns what
 * Ov302_ParseRecordListAppendMatches returns. */

#include "game/ov302.h"

int Ov302_AppendRecordsInRange(struct unk_struct_ov302 *query, const u16 *list, unsigned int value)
{
    return Ov302_ParseRecordListAppendMatches(query, list, value, Ov302_RecordFilter_InRange);
}
