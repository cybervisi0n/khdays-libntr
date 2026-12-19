/* Runs the encounter query the selector names (range, spawn, limits, eligibility, trigger, kinds)
 * and stores the resulting count. */


#include "game/ov302.h"

void Ov302_QueryFieldBySelector(struct unk_struct_ov302 *query, unsigned int mode, unsigned int value) {
    switch (mode) {
        case 0:
            query->count = Ov302_AppendRecordsInRange(query, query->records, value);
            break;
        case 1:
            query->count = Ov302_SelectAndSpawnEncounter(query, query->records, value);
            break;
        case 2:
            query->count = Ov302_AppendRecordsBelowMax(query, query->records, value);
            break;
        case 3:
            query->count = Ov302_AppendEligibleRecords(query, query->records, value);
            break;
        case 4:
            query->count = Ov302_AppendTriggerableInRange(query, query->records, value);
            break;
        case 5:
            query->count = Ov302_AppendRecordsKindZero(query, query->records, value);
            break;
        case 6:
            query->count = Ov302_AppendRecordsKindNonZero(query, query->records, value);
            break;
        case 7:
            query->count = Ov302_AppendRecordsKind4Id10(query, query->records, value);
            break;
    }
}
