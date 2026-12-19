/* Walks the record list appending the records triggerable at value (flag clear, in range, unlock
 * flag set). Returns what Ov302_ParseRecordListAppendMatches returns. */

#include "game/ov302.h"

int Ov302_AppendTriggerableInRange(struct unk_struct_ov302 *query, const u16 *list, unsigned int value)
{
    return Ov302_ParseRecordListAppendMatches(query, list, value, Ov302_CanTriggerActionInRange);
}
