/* Walks the record list appending the records passing the eligibility gate (kind, id < 900, group,
 * progress flags). Returns what Ov302_ParseRecordListAppendMatches returns. */

#include "game/ov302.h"

int Ov302_AppendEligibleRecords(struct unk_struct_ov302 *query, const u16 *list, unsigned int value)
{
    return Ov302_ParseRecordListAppendMatches(query, list, value, Ov302_IsMissionModeRowListed);
}
